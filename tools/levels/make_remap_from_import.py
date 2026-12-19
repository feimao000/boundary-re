#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_remap_from_import.py -- build mesh_remap.tsv from import_meshes_in_ue.py result JSONs.

Each result: game_path (manifest key, e.g. /Game/Environments/Dusty/Mesh_X) + ok + asset (imported StaticMesh package path).
Our map export mesh refs are '/Game/.../Mesh_X.Mesh_X'; remap is written keyed by both the full ref and the base path.
"""
import argparse, glob, json, os


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work-dir", required=True)
    ap.add_argument("--import-subdir", default=os.path.join("import", "results"))
    ap.add_argument("--out", default="")
    ap.add_argument("--allow-partial", action="store_true", help="write remap even if not all imports are ok")
    args = ap.parse_args()
    wd = os.path.abspath(args.work_dir)
    rdir = os.path.join(wd, args.import_subdir)
    by_base = {}
    notok = []
    for f in glob.glob(os.path.join(rdir, "*.json")):
        r = json.load(open(f, encoding="utf-8"))
        if r.get("ok") and r.get("asset"):
            by_base[r["game_path"]] = r["asset"]
        else:
            notok.append((r.get("game_path"), r.get("error", "")[:120]))
    # our refs
    refs = []
    for line in open(os.path.join(wd, "meshes_referenced.tsv"), encoding="utf-8"):
        p = line.rstrip("\n").split("\t")
        if p and p[0] and p[0] != "mesh":
            refs.append(p[0])
    rows = []
    missing = []
    for ref in refs:
        if ref.startswith("/Engine/"):
            continue
        base = ref.split(".")[0]
        if base in by_base:
            rows.append((ref, by_base[base]))
            rows.append((base, by_base[base]))
        else:
            missing.append(ref)
    out = args.out or os.path.join(wd, "mesh_remap.tsv")
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("# orig_mesh_ref\tue_asset_path\n")
        for a, b in rows:
            f.write("%s\t%s\n" % (a, b))
    print("remap -> %s  entries=%d (refs mapped=%d / %d)  import ok=%d notok=%d" % (
        out, len(rows), len(rows) // 2, len(refs) - sum(1 for r in refs if r.startswith("/Engine/")), len(by_base), len(notok)))
    for m in missing[:12]:
        print("   missing:", m)
    for n in notok[:8]:
        print("   not ok:", n)


if __name__ == "__main__":
    main()
