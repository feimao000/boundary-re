#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""export_levels.py -- batch-export actor/component/light/instance entities from all cooked UE4.27 .umap maps.

Usage:
  python tools/levels/export_levels.py \
      --maps-root <.../Content/Maps> \
      --out-dir  <RE/out/levels_work> \
      [--handoff <RE/_handoff/05-assets>] \
      [--only Warehouse]

Outputs:
  <out-dir>/export/<map>.json           per-map entity export (items, world settings, counts)
  <out-dir>/export_index.tsv            per-map summary (source of coverage.tsv)
  <out-dir>/meshes_referenced.tsv       every StaticMesh reference across all maps + handoff availability
  <out-dir>/export_summary.json         aggregate counters
"""
import argparse, json, os, sys, time, glob, re
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import umap

ENGINE_MESHES = {"/Engine/BasicShapes/Cube", "/Engine/BasicShapes/Sphere", "/Engine/BasicShapes/Cylinder",
                 "/Engine/BasicShapes/Cone", "/Engine/BasicShapes/Plane"}


def classify(rel):
    r = rel.replace("\\", "/")
    if "/SEQ/" in r or r.endswith("_Sequence") or r.endswith("_MatchStart") or r.endswith("Sequence"):
        return "sequence"
    if "_MODE_" in r or r.endswith("MatchStart"):
        return "battle_mode"
    if r.startswith("EA/Tutorial/"):
        return "tutorial"
    if r.startswith("ShowRoom/"):
        return "showroom"
    if r.startswith("CSTM/"):
        return "custom"
    if r.startswith("BM/"):
        return "benchmark"
    if r.startswith("GunFight_MAP/"):
        return "gunfight"
    if r.startswith("EA/"):
        return "battle_art"
    if r.startswith("UI_Map/"):
        return "ui"
    if r.startswith("Menu"):
        return "menu"
    if r.startswith("ServerStart"):
        return "server"
    return "other"


def mesh_asset_path(ref):
    """'/Game/A/B.C' -> 'A/B' (content-relative path without leading /Game/), '/Engine/...' -> None"""
    if not ref or not isinstance(ref, str):
        return None
    if ref.startswith("/Game/"):
        p = ref[len("/Game/"):].split(".")[0]
        return p
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--maps-root", required=True)
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--handoff", default="")
    ap.add_argument("--only", default="")
    args = ap.parse_args()

    out_dir = os.path.abspath(args.out_dir)
    export_dir = os.path.join(out_dir, "export")
    os.makedirs(export_dir, exist_ok=True)

    # handoff index: content-relative path (without extension) -> pakchunk dir
    handoff_set = set()
    if args.handoff and os.path.isdir(args.handoff):
        for root, dirs, files in os.walk(args.handoff):
            for f in files:
                if f.endswith(".uasset"):
                    full = os.path.join(root, f)
                    rel = os.path.relpath(full, args.handoff).replace("\\", "/")
                    parts = rel.split("/", 1)
                    if len(parts) == 2:
                        handoff_set.add(parts[1][:-7])
        print("[handoff] %d uasset paths indexed from %s" % (len(handoff_set), args.handoff))

    maps = sorted(glob.glob(os.path.join(args.maps_root, "**", "*.umap"), recursive=True))
    print("[maps] %d .umap under %s" % (len(maps), args.maps_root))
    mesh_counter = Counter()
    mesh_maps = defaultdict(set)
    rows = []
    agg = Counter()
    errors = []
    t0 = time.time()
    for i, m in enumerate(maps):
        rel = os.path.relpath(m, args.maps_root).replace("\\", "/")[:-5]
        if args.only and args.only.lower() not in rel.lower():
            continue
        cat = classify(rel)
        umap_bytes = os.path.getsize(m)
        uexp = m[:-5] + ".uexp"
        uexp_bytes = os.path.getsize(uexp) if os.path.exists(uexp) else 0
        row = dict(map=rel, category=cat, umap_bytes=umap_bytes, uexp_bytes=uexp_bytes)
        try:
            pk = umap.Package(m)
            ex = umap.extract_level(pk)
            items = ex["items"]
            kinds = Counter(it["kind"] for it in items)
            sm = [it for it in items if it["kind"] == "static_mesh"]
            ism_items = [it for it in sm if it.get("source") == "ism"]
            ism_actors = sorted(set(it["actor"] for it in ism_items))
            lights = [it for it in items if it["kind"] == "light"]
            volumes = [it for it in items if it["kind"] == "volume"]
            others = [it for it in items if it["kind"] == "other"]
            meshes = Counter(it["mesh"] for it in sm if it.get("mesh"))
            mats = Counter()
            for it in sm:
                for mm in it.get("materials") or []:
                    if isinstance(mm, str): mats[mm] += 1
            locs = [it["loc"] for it in sm]
            if locs:
                mn = [round(min(l[k] for l in locs), 1) for k in range(3)]
                mx = [round(max(l[k] for l in locs), 1) for k in range(3)]
                bounds = {"min": mn, "max": mx}
            else:
                bounds = None
            warn = Counter()
            for it in sm:
                if it.get("warning"): warn[it["warning"]] += 1
            actor_names = set()
            for it in items:
                actor_names.add(it.get("actor") or (it["name"] + "@" + it.get("cls", "")))
            counts = dict(
                actors=len(actor_names),
                static_mesh_actors=len(set(it["actor"] for it in sm if it.get("source") == "actor")),
                ism_components=len(set(it["component"] for it in ism_items if it.get("ism_count", 0) > 0)),
                ism_instances=len(ism_items),
                static_mesh_items=len(sm),
                lights=len(lights),
                volumes=len(volumes),
                others=len(others),
                unique_meshes=len(meshes),
                unique_materials=len(mats),
                bp_actors=len(ex.get("bp_actors", [])),
            )
            light_classes = dict(Counter(it["cls"] for it in lights))
            out = {
                "map": rel, "category": cat,
                "source": {"umap": m, "uexp": uexp, "umap_bytes": umap_bytes, "uexp_bytes": uexp_bytes},
                "header": {k: pk.o.get(k) for k in ("legacy", "ue4", "licensee", "total_header", "flags", "name_count", "exp_count", "imp_count")},
                "level": ex["level"],
                "world_settings": ex["world_settings"],
                "counts": counts,
                "light_classes": light_classes,
                "bounds": bounds,
                "mesh_histogram": dict(meshes.most_common()),
                "material_histogram": dict(mats.most_common(200)),
                "warnings": dict(warn),
                "items": items,
            }
            with open(os.path.join(export_dir, rel.replace("/", "__") + ".json"), "w", encoding="utf-8") as f:
                json.dump(out, f, ensure_ascii=False)
            row.update(counts)
            row["parse_ok"] = 1
            row["warnings"] = ";".join("%s=%d" % kv for kv in warn.items())
            for mref, c in meshes.items():
                mesh_counter[mref] += c
                mesh_maps[mref].add(rel)
            for k in ("actors", "static_mesh_items", "ism_instances", "lights", "volumes", "others", "unique_meshes"):
                agg[k] += counts[k]
            agg["maps"] += 1
            print("[%2d/%d] %-64s cat=%-11s ex=%-5d sm=%-4d ism=%-4d lights=%-3d vol=%-2d other=%-2d meshes=%-3d" % (
                i + 1, len(maps), rel, cat, pk.o["exp_count"], counts["static_mesh_items"], counts["ism_instances"],
                counts["lights"], counts["volumes"], counts["others"], counts["unique_meshes"]))
            sys.stdout.flush()
        except Exception as e:
            import traceback
            row["parse_ok"] = 0
            row["warnings"] = "EXC:" + repr(e)
            errors.append({"map": rel, "error": repr(e), "tb": traceback.format_exc()[-1500:]})
            print("[%2d/%d] %-64s ERROR %r" % (i + 1, len(maps), rel, e))
        rows.append(row)

    cols = ["map", "category", "parse_ok", "umap_bytes", "uexp_bytes", "actors", "static_mesh_actors", "static_mesh_items",
            "ism_components", "ism_instances", "lights", "volumes", "others", "bp_actors", "unique_meshes",
            "unique_materials", "warnings"]
    with open(os.path.join(out_dir, "export_index.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\t".join(cols) + "\n")
        for r in rows:
            f.write("\t".join(str(r.get(c, "")) for c in cols) + "\n")

    # mesh reference table
    with open(os.path.join(out_dir, "meshes_referenced.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("mesh\treferences\tmaps\tsource\tin_handoff\n")
        for mref, c in mesh_counter.most_common():
            ap_ = mesh_asset_path(mref)
            if mref.startswith("/Engine/") or mref in ENGINE_MESHES:
                src = "engine"; have = "-"
            elif ap_ and ap_ in handoff_set:
                src = "game"; have = 1
            elif ap_:
                src = "game"; have = 0
            else:
                src = "other"; have = 0
            f.write("%s\t%d\t%d\t%s\t%s\n" % (mref, c, len(mesh_maps[mref]), src, have))

    summary = {"maps": len(rows), "errors": len(errors), "aggregate": dict(agg), "elapsed_s": round(time.time() - t0, 1),
               "errors_detail": errors,
               "mesh_refs_total": len(mesh_counter),
               "mesh_refs_engine": sum(1 for m in mesh_counter if m.startswith("/Engine/") or m in ENGINE_MESHES),
               "mesh_refs_in_handoff": sum(1 for m in mesh_counter if mesh_asset_path(m) in handoff_set),
               "mesh_refs_missing": sum(1 for m in mesh_counter if not (m.startswith("/Engine/") or m in ENGINE_MESHES) and mesh_asset_path(m) not in handoff_set)}
    with open(os.path.join(out_dir, "export_summary.json"), "w", encoding="utf-8") as f:
        json.dump(summary, f, ensure_ascii=False, indent=1)
    print("[done] maps=%d errors=%d aggregate=%s elapsed=%.1fs" % (len(rows), len(errors), dict(agg), time.time() - t0))
    print("[meshes] total=%d engine=%d in_handoff=%d missing=%d" % (
        summary["mesh_refs_total"], summary["mesh_refs_engine"], summary["mesh_refs_in_handoff"], summary["mesh_refs_missing"]))
    if errors:
        print("[errors]")
        for e in errors:
            print("   ", e["map"], e["error"])


if __name__ == "__main__":
    main()
