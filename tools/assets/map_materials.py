#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""map_materials.py -- 对 levels 的某张地图导出 JSON, 核对它引用的材质/贴图是否都有参照表.

输入: levels 的 export/<map>.json (含 material_histogram / items[].materials)
      + manifests/materials.tsv, material_texture_refs.tsv, texture.tsv
输出: manifests/map_materials_<map-slug>.tsv
列: material_path, cls, in_table, parent, n_textures_all, textures_all, tex_ok, tex_missing, note

用法: python tools/assets/map_materials.py --map-json <path> [--out <tsv>]
"""
import argparse
import csv
import json
import os
import sys

import _paths

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--map-json", required=True)
    ap.add_argument("--work", default="")
    ap.add_argument("--out", default="")
    args = ap.parse_args()
    W = _paths.assets_work(args.work)
    md = os.path.join(W, "manifests")
    mats = {r["material_path"]: r for r in csv.DictReader(open(os.path.join(md, "materials.tsv"), encoding="utf-8"), delimiter="\t")}
    tex = {r["game_path"]: r for r in csv.DictReader(open(os.path.join(md, "texture.tsv"), encoding="utf-8"), delimiter="\t")}
    d = json.load(open(args.map_json, encoding="utf-8"))
    refs = set()
    for k in (d.get("material_histogram") or {}):
        if k and k != "None":
            refs.add(k.split(".")[0])
    for it in d.get("items", []):
        for m in (it.get("materials") or []):
            if m:
                refs.add(m.split(".")[0])
    refs = sorted(x for x in refs if x.startswith(("/Game/", "/Engine/")))
    rows = []
    n_ok = n_tex_ok = 0
    for mp in refs:
        t = mats.get(mp)
        if not t:
            rows.append({"material_path": mp, "cls": "", "in_table": "0", "parent": "", "n_textures_all": 0,
                         "textures_all": "", "tex_ok": 0, "tex_missing": "",
                         "note": "absent (engine/动态实例/缺失)" if mp.startswith("/Engine/") else "absent"})
            continue
        texs = [x for x in t["textures_all"].split(";") if x]
        ok = [x for x in texs if tex.get(x, {}).get("status") == "ok"]
        miss = [x for x in texs if tex.get(x, {}).get("status") != "ok"]
        n_ok += 1
        n_tex_ok += len(ok)
        rows.append({"material_path": mp, "cls": t["cls"], "in_table": "1", "parent": t["parent"],
                     "n_textures_all": len(texs), "textures_all": ";".join(texs), "tex_ok": len(ok),
                     "tex_missing": ";".join(miss), "note": ""})
    slug = os.path.splitext(os.path.basename(args.map_json))[0]
    out = args.out or os.path.join(md, "map_materials_%s.tsv" % slug)
    cols = ["material_path", "cls", "in_table", "parent", "n_textures_all", "textures_all", "tex_ok", "tex_missing", "note"]
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t", extrasaction="ignore")
        w.writeheader()
        w.writerows(rows)
    all_tex = set()
    for r in rows:
        for x in r["textures_all"].split(";"):
            if x:
                all_tex.add(x)
    all_ok = sum(1 for x in all_tex if tex.get(x, {}).get("status") == "ok")
    print("map=%s materials=%d in_table=%d with_textures=%d | unique_textures=%d tex_ok=%d -> %s" % (
        d.get("map", slug), len(rows), n_ok, sum(1 for r in rows if r["n_textures_all"]), len(all_tex), all_ok, out))
    for r in rows:
        if r["in_table"] == "0":
            print("  ABSENT:", r["material_path"])


if __name__ == "__main__":
    main()
