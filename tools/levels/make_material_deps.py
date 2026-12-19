#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_material_deps.py -- material/texture dependency closure + mesh default-material map for level rebuild.

Inputs:
  --work-dir      <RE/out/levels_work>  (uses export/*.json material_histogram & mesh_histogram)
  --repak-content <RE/out/assets_work/repak_content/ProjectBoundary/Content>
  --material-manifest <RE/out/assets_work/manifests/material.tsv>
  --mesh-manifest <RE/out/assets_work/manifests/meshes.tsv>
Optional:
  --only <substr[,substr]>   restrict to maps whose path contains one of these
  --copy-to <UE content dir>  copy closure .uasset/.uexp into a UE project's Content (same /Game paths)

Outputs (in --work-dir):
  material_closure.json   {seeds, closure:{path:{exists,deps}}, missing, kinds}
  mesh_default_materials.json  {mesh_ref: [material asset paths...]}  (mesh manifest `materials` col -> material.tsv primary)

Seeds = every material ref in OverrideMaterials of all exported static_mesh items
      + every resolved mesh-default material (so slots without an override still resolve).
Dependencies are read from each /Game material/texture package's import table (umap.Package).
"""
import argparse, collections, csv, glob, json, os, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import umap


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work-dir", required=True)
    ap.add_argument("--repak-content", required=True)
    ap.add_argument("--material-manifest", required=True)
    ap.add_argument("--mesh-manifest", required=True)
    ap.add_argument("--only", default="")
    ap.add_argument("--copy-to", default="")
    ap.add_argument("--closure-out", default="")
    ap.add_argument("--defaults-out", default="")
    ap.add_argument("--defaults-json", default="", help="authoritative mesh slot defaults (assets manifest mesh_default_materials_slots.json)")
    args = ap.parse_args()
    wd = os.path.abspath(args.work_dir)
    rc = os.path.abspath(args.repak_content)
    only = [s.strip().lower() for s in args.only.split(",") if s.strip()]

    def asset_file(game_path):
        if not game_path.startswith("/Game/"):
            return None
        p = os.path.join(rc, game_path[len("/Game/"):] + ".uasset")
        return p if os.path.exists(p) else None

    def deps_of(game_path):
        f = asset_file(game_path)
        if not f:
            return []
        try:
            pk = umap.Package(f[:-7])
        except Exception:
            return []
        out = set()
        for it in pk.imports:
            nm = pk.fname(it["oni"], it["onn"])
            if nm.startswith("/Game/"):
                out.add(nm.split(".")[0])
            if it["outer"] < 0:
                try:
                    it2 = pk.imports[-it["outer"] - 1]
                    if pk.fname(it2["cni"], it2["cnn"]) == "Package":
                        out.add(pk.fname(it2["oni"], it2["onn"]).split(".")[0])
                except Exception:
                    pass
        return sorted(x for x in out if x.startswith("/Game/") and x != game_path)

    # ---------- collect refs from exports ----------
    mats = collections.Counter()
    meshes = collections.Counter()
    map_files = sorted(glob.glob(os.path.join(wd, "export", "*.json")))
    used_maps = 0
    for f in map_files:
        j = json.load(open(f, encoding="utf-8"))
        if only and not any(s in j["map"].lower() for s in only):
            continue
        used_maps += 1
        for k, v in j.get("material_histogram", {}).items():
            mats[k] += v
        for k, v in j.get("mesh_histogram", {}).items():
            meshes[k] += v

    # ---------- mesh default materials (manifest names -> material asset paths) ----------
    mat_by_primary = {}
    for r in csv.DictReader(open(args.material_manifest, encoding="utf-8"), delimiter="\t"):
        mat_by_primary.setdefault(r["primary"], []).append(r["game_path"])
    man_mesh = {}
    for r in csv.DictReader(open(args.mesh_manifest, encoding="utf-8"), delimiter="\t"):
        man_mesh[r["game_path"]] = r
    defaults = {}
    unres_names = collections.Counter()
    for m in sorted(meshes):
        base = m.split(".")[0]
        row = man_mesh.get(base)
        names = [n for n in (row or {}).get("materials", "").split(";") if n]
        paths = []
        for n in names:
            cand = mat_by_primary.get(n)
            pick = None
            if cand:
                for c in cand:
                    if asset_file(c) and c.rsplit("/", 1)[-1] == n:
                        pick = c; break
                if pick is None:
                    for c in cand:
                        if asset_file(c):
                            pick = c; break
            if pick is not None:
                paths.append(pick)
            else:
                unres_names[n] += 1
        if paths:
            defaults[m] = paths
    # authoritative slot-ordered defaults from assets (cooked StaticMesh static_materials dump)
    if args.defaults_json and os.path.exists(args.defaults_json):
        auth = json.load(open(args.defaults_json, encoding="utf-8"))
        auth_by_base = {}
        for k, v in auth.items():
            auth_by_base.setdefault(k.split(".")[0], v)
        replaced = 0
        for m in sorted(meshes):
            base = m.split(".")[0]
            a = auth.get(m) or auth_by_base.get(base)
            if a:
                defaults[m] = [x if isinstance(x, str) else "" for x in a]
                replaced += 1
        print("authoritative defaults used for %d / %d meshes" % (replaced, len(meshes)))

    # ---------- seeds = override refs + default mats ----------
    seeds = []
    missing = []
    for m in sorted(mats):
        base = m.split(".")[0]
        if not base.startswith("/Game/"):
            continue
        if asset_file(base):
            seeds.append(base)
        else:
            missing.append(m)
    for m, ds in defaults.items():
        for d in ds:
            if asset_file(d) and d not in seeds:
                seeds.append(d)

    closure = {}
    queue = collections.deque(seeds)
    while queue:
        a = queue.popleft()
        if a in closure:
            continue
        f = asset_file(a)
        if not f:
            closure[a] = {"exists": False, "deps": []}
            continue
        d = deps_of(a)
        closure[a] = {"exists": True, "deps": d}
        for x in d:
            if x not in closure:
                queue.append(x)

    kinds = collections.Counter()
    for k, v in closure.items():
        if not v["exists"]:
            kinds["<absent>"] += 1
            continue
        try:
            pk = umap.Package(asset_file(k)[:-7])
            kinds[pk.class_name(pk.exports[0]) if pk.exports else "?"] += 1
        except Exception:
            kinds["ERR"] += 1
    ex = [k for k, v in closure.items() if v["exists"]]
    no = [k for k, v in closure.items() if not v["exists"]]
    print("maps=%d  material refs=%d  seeds existing=%d missing=%d  closure existing=%d absent=%d" % (
        used_maps, len(mats), len(seeds), len(missing), len(ex), len(no)))
    print("closure kinds:", kinds.most_common(12))
    print("missing seed refs:", missing[:8])
    print("mesh_default_materials: meshes with defaults=%d / %d ; unresolved names=%d %s" % (
        len(defaults), len(meshes), sum(unres_names.values()), unres_names.most_common(6)))

    closure_out = args.closure_out or os.path.join(wd, "material_closure.json")
    json.dump({"seeds": seeds, "closure": closure, "missing": missing, "kinds": dict(kinds)},
              open(closure_out, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    defaults_out = args.defaults_out or os.path.join(wd, "mesh_default_materials.json")
    json.dump(defaults, open(defaults_out, "w", encoding="utf-8"), ensure_ascii=False, indent=1)

    copied = 0
    copied_bytes = 0
    if args.copy_to:
        to = os.path.abspath(args.copy_to)
        for k in ex:
            rel = k[len("/Game/"):]
            src_base = os.path.join(rc, rel)
            dst_base = os.path.join(to, rel)
            for ext in (".uasset", ".uexp"):
                s = src_base + ext
                if os.path.exists(s):
                    d = dst_base + ext
                    os.makedirs(os.path.dirname(d), exist_ok=True)
                    shutil.copy2(s, d)
                    copied += 1
                    copied_bytes += os.path.getsize(d)
        print("copied %d files (%.1f MB) -> %s" % (copied, copied_bytes / 1e6, to))


if __name__ == "__main__":
    main()
