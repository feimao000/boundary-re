#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_import_config.py -- build import config + mesh_remap.tsv from assets manifest (glTF) and our mesh refs.

Usage:
  python tools/levels/make_import_config.py --work-dir <RE/out/levels_work> \
      --manifest <RE/out/assets_work/manifests/meshes.tsv> [--assets-root <RE/out/assets_work>] \
      [--only Warehouse] [--limit N] [--dest-prefix /Game/LevelsRebuilt/Meshes] [--out <cfg>] [--remap-out <tsv>]

manifest columns: game_path (e.g. /Game/Environments/Dusty/Mesh_X), primary, gltf (relative assets root), bin, ..., status
our mesh refs look like '/Game/Environments/Dusty/Mesh_X.Mesh_X'; manifest key = ref.split('.')[0].
"""
import argparse, csv, glob, json, os, sys


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work-dir", required=True)
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--assets-root", default="")
    ap.add_argument("--only", default="", help="comma substrings of game_path to include")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--dest-prefix", default="/Game/LevelsRebuilt/Meshes")
    ap.add_argument("--out", default="")
    ap.add_argument("--remap-out", default="")
    ap.add_argument("--skip-existing-remote", action="store_true", help="(unused; import script handles skip)")
    args = ap.parse_args()

    wd = os.path.abspath(args.work_dir)
    assets_root = os.path.abspath(args.assets_root) if args.assets_root else os.path.abspath(os.path.join(os.path.dirname(args.manifest), ".."))
    refs = []
    if os.path.exists(os.path.join(wd, "meshes_referenced.tsv")):
        for line in open(os.path.join(wd, "meshes_referenced.tsv"), encoding="utf-8"):
            p = line.rstrip("\n").split("\t")
            if p and p[0] != "mesh" and p[0]:
                refs.append(p[0])
    else:
        for f in glob.glob(os.path.join(wd, "export", "*.json")):
            j = json.load(open(f, encoding="utf-8"))
            refs.extend(j.get("mesh_histogram", {}).keys())
    refs = sorted(set(refs))

    man = {}
    for r in csv.DictReader(open(args.manifest, encoding="utf-8"), delimiter="\t"):
        man[r["game_path"]] = r

    only = [s.strip() for s in args.only.split(",") if s.strip()]
    jobs = []
    remap = []
    unmapped = []
    for ref in refs:
        if ref.startswith("/Engine/"):
            continue
        base = ref.split(".")[0]
        r = man.get(base)
        if only and not any(s.lower() in base.lower() for s in only):
            continue
        if not r or r.get("status") != "ok":
            unmapped.append((ref, (r or {}).get("status", "not-in-manifest")))
            continue
        rel = base[len("/Game/"):] if base.startswith("/Game/") else base
        parts = rel.rsplit("/", 1)
        dest_path = args.dest_prefix.rstrip("/") + ("/" + parts[0] if len(parts) > 1 else "")
        dest_name = parts[-1]
        gltf = r["gltf"]
        if not os.path.isabs(gltf):
            gltf = os.path.join(assets_root, gltf)
        gltf = os.path.abspath(gltf)
        asset = dest_path + "/" + dest_name
        jobs.append({"game_path": base, "ref": ref, "gltf": gltf.replace("\\", "/"), "dest_path": dest_path, "dest_name": dest_name})
        remap.append((ref, asset))
        if args.limit and len(jobs) >= args.limit:
            break
    cfg = {
        "jobs": jobs,
        "results_dir": os.path.join(wd, "import", "results").replace("\\", "/"),
        "log": os.path.join(wd, "import", "import_run.log").replace("\\", "/"),
        "skip_existing": True,
    }
    out = args.out or os.path.join(wd, "import_config.json")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w", encoding="utf-8") as f:
        json.dump(cfg, f, ensure_ascii=False, indent=1)
    rm = args.remap_out or os.path.join(wd, "mesh_remap.tsv")
    with open(rm, "w", encoding="utf-8", newline="\n") as f:
        f.write("# orig_mesh_ref\tue_asset_path (dest for import_meshes_in_ue.py)\n")
        for a, b in remap:
            f.write("%s\t%s\n" % (a, b))
    print("import config -> %s jobs=%d ; remap -> %s rows=%d ; unmapped=%d" % (out, len(jobs), rm, len(remap), len(unmapped)))
    for u in unmapped[:10]:
        print("   unmapped:", u)
    # check gltf existence
    miss = [j for j in jobs if not os.path.exists(j["gltf"])]
    print("gltf missing on disk: %d" % len(miss))
    for m in miss[:5]:
        print("   ", m["gltf"])


if __name__ == "__main__":
    main()
