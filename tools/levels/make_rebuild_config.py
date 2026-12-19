#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_rebuild_config.py -- build the config JSON consumed by rebuild_in_ue.py.

Usage:
  python tools/levels/make_rebuild_config.py --work-dir <RE/out/levels_work> \
      [--only Warehouse] [--exclude-category sequence] [--prefix /Game/Maps/LevelsRebuilt]
      [--remap <mesh_remap.tsv>] [--max-items N] [--no-nav] [--no-skip-existing] \
      [--out <work_dir>/rebuild_config.json]
"""
import argparse, glob, json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import export_levels as el


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work-dir", required=True)
    ap.add_argument("--only", default="", help="comma separated substrings of map path to include")
    ap.add_argument("--exclude", default="", help="comma separated substrings of map path to exclude")
    ap.add_argument("--exclude-category", default="", help="comma separated categories to exclude")
    ap.add_argument("--prefix", default="/Game/Maps/LevelsRebuilt")
    ap.add_argument("--remap", default="")
    ap.add_argument("--max-items", type=int, default=0)
    ap.add_argument("--no-nav", action="store_true")
    ap.add_argument("--apply-materials", action="store_true", help="assign OverrideMaterials / mesh default materials (needs assets in PB_UE_PROJECT Content)")
    ap.add_argument("--prefer-original-mesh", action="store_true", help="prefer original /Game StaticMesh asset (cooked, in project Content) over glTF remap")
    ap.add_argument("--mesh-defaults", default="", help="path to mesh_default_materials.json from make_material_deps.py")
    ap.add_argument("--no-skip-existing", action="store_true")
    ap.add_argument("--results-subdir", default="rebuild", help="subdir of work-dir for per-map result JSONs (default rebuild)")
    ap.add_argument("--log-name", default="rebuild_run.log")
    ap.add_argument("--range", default="", help="1-based inclusive job range A:B (optionally comma list) to limit jobs, e.g. 1:30 or 1:30,62:92")
    ap.add_argument("--jobs-out", default="", help="optional path to write a plain map-list of selected jobs")
    ap.add_argument("--out", default="")
    args = ap.parse_args()

    wd = os.path.abspath(args.work_dir)
    export_dir = os.path.join(wd, "export")
    results_dir = os.path.join(wd, args.results_subdir)
    os.makedirs(results_dir, exist_ok=True)
    map_files = {}
    for f in glob.glob(os.path.join(export_dir, "*.json")):
        try:
            j = json.load(open(f, encoding="utf-8"))
        except Exception:
            continue
        map_files[j["map"]] = (f, j.get("category", "other"))

    only = [s.strip() for s in args.only.split(",") if s.strip()]
    excl = [s.strip() for s in args.exclude.split(",") if s.strip()]
    excat = [s.strip() for s in args.exclude_category.split(",") if s.strip()]
    jobs = []
    for rel in sorted(map_files):
        f, cat = map_files[rel]
        if only and not any(s.lower() in rel.lower() for s in only):
            continue
        if excl and any(s.lower() in rel.lower() for s in excl):
            continue
        if excat and cat in excat:
            continue
        asset = args.prefix.rstrip("/") + "/" + rel
        jobs.append({"map": rel, "json": f.replace("\\", "/"), "asset": asset, "category": cat})

    remap = {}
    if args.remap and os.path.exists(args.remap):
        for line in open(args.remap, encoding="utf-8"):
            p = line.rstrip("\n").split("\t")
            if len(p) >= 2 and p[0] and not p[0].startswith("#"):
                remap[p[0]] = p[1]

    if args.range:
        keep = set()
        for part in args.range.split(","):
            part = part.strip()
            if ":" in part:
                a, b = part.split(":", 1)
                keep.update(range(int(a), int(b) + 1))
            elif part:
                keep.add(int(part))
        all_jobs = jobs
        jobs = [j for i, j in enumerate(all_jobs, 1) if i in keep]
        print("range %s -> %d jobs (of %d)" % (args.range, len(jobs), len(all_jobs)))
    if args.jobs_out:
        with open(args.jobs_out, "w", encoding="utf-8") as f:
            for i, j in enumerate(jobs, 1):
                f.write("%d\t%s\n" % (i, j["map"]))
    cfg = {
        "jobs": jobs,
        "results_dir": results_dir.replace("\\", "/"),
        "log": os.path.join(wd, args.log_name).replace("\\", "/"),
        "max_items": args.max_items,
        "skip_existing": not args.no_skip_existing,
        "remap": remap,
        "placeholder_mesh": "/Engine/BasicShapes/Cube",
        "nav": not args.no_nav,
        "apply_materials": bool(args.apply_materials),
        "prefer_original_mesh": bool(args.prefer_original_mesh),
        "mesh_defaults_file": os.path.abspath(args.mesh_defaults) if args.mesh_defaults else "",
        "verbose": True,
    }
    out = args.out or os.path.join(wd, "rebuild_config.json")
    with open(out, "w", encoding="utf-8") as f:
        json.dump(cfg, f, ensure_ascii=False, indent=1)
    print("config -> %s  jobs=%d  remap=%d" % (out, len(jobs), len(remap)))
    for j in jobs[:50]:
        print("  ", j["map"])
    if len(jobs) > 50:
        print("   ... (%d more)" % (len(jobs) - 50))


if __name__ == "__main__":
    main()
