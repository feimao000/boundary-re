#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""mesh_materials.py -- StaticMesh → 默认材质资产路径 (从 uasset import 表) + 与 levels 的 glTF 名映射对照.

给 levels 的取舍依据:
  - cooked StaticMesh 的 `static_materials` 是权威 slot→material (顺序/名字/路径); 本脚本先给「集合」
    (import 表里 class 属于 Material/MIC/MaterialFunction 的对象), 用于校验 glTF material-name → material.tsv 的映射是否漏/错.
  - glTF 的 material 顺序 != StaticMesh slot 顺序 (实测 Mesh_St_GACIIIHelmet: 名字集合相同, 顺序不同)
    → 默认材质应按 slot 顺序取 (见 ue_dump_mesh_slots.py 产出的 mesh_slot_materials.tsv), 不能用 glTF 顺序.
输出 manifests/mesh_materials_import.tsv: mesh_path, n, materials
用法: python tools/assets/mesh_materials.py
"""
import csv
import os
import sys
from collections import Counter

import _paths

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.abspath(os.path.join(HERE, "..")))
from uasset_parse import parse_summary, read_names, read_imports  # noqa: E402
from material_refs import resolve_import_path, norm_obj  # noqa: E402

W = _paths.assets_work()
CONTENT = os.path.join(W, "repak_content", "ProjectBoundary", "Content")
MAT_CLASSES = {"Material", "MaterialInstanceConstant", "MaterialFunction", "MaterialParameterCollection"}


def main():
    inv = list(csv.DictReader(open(os.path.join(W, "inventory_repak.tsv"), encoding="utf-8"), delimiter="\t"))
    rows = []
    for r in inv:
        if r["cls"] != "StaticMesh":
            continue
        gp = "/Game/" + r["relpath"][:-7]
        p = os.path.join(CONTENT, r["relpath"])
        try:
            d = open(p, "rb").read()
            o = parse_summary(d)
            names = read_names(d, o)
            imps = read_imports(d, o, names)
            mats = []
            for i, (cp, cn, oi, on) in enumerate(imps):
                if cn in MAT_CLASSES and not on.startswith("Default__") and on != cn:
                    pth = norm_obj(resolve_import_path(imps, i, names))
                    if pth.startswith(("/Game/", "/Engine/")):
                        mats.append(pth)
            mats = list(dict.fromkeys(mats))
            rows.append({"mesh_path": gp, "n": len(mats), "materials": ";".join(mats)})
        except Exception as e:  # noqa: BLE001
            rows.append({"mesh_path": gp, "n": 0, "materials": "", "err": str(e)[:80]})
    dst = os.path.join(W, "manifests", "mesh_materials_import.tsv")
    with open(dst, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["mesh_path", "n", "materials", "err"], delimiter="\t", extrasaction="ignore")
        w.writeheader()
        w.writerows(sorted(rows, key=lambda x: x["mesh_path"]))
    print("mesh_materials_import.tsv:", len(rows), "with mats:", sum(1 for x in rows if x["n"]),
          "total:", sum(x["n"] for x in rows))

    # 对照 levels 的 mesh_default_materials.json (glTF material names → material.tsv primary)
    lv = os.path.join(os.path.dirname(W), "levels_work", "mesh_default_materials.json")
    if os.path.exists(lv):
        import json
        d = json.load(open(lv, encoding="utf-8"))
        lvmap = {k.split(".")[0]: set(v) for k, v in d.items()}
        mine = {x["mesh_path"]: set(x["materials"].split(";")) - {""} for x in rows}
        common = [k for k in mine if k in lvmap]
        same = sum(1 for k in common if mine[k] == lvmap[k])
        only_mine = sum(1 for k in common if lvmap[k] < mine[k])
        only_lv = sum(1 for k in common if mine[k] < lvmap[k])
        diff = [(k, sorted(mine[k] - lvmap[k]), sorted(lvmap[k] - mine[k])) for k in common if mine[k] != lvmap[k]]
        print("vs levels mesh_default_materials: common=%d same_set=%d superset(mine)=%d subset=%d mismatch=%d" % (
            len(common), same, only_mine, only_lv, len(diff)))
        for k, a, b in diff[:8]:
            print("  ", k.split("/")[-1], "| import-only:", [x.split("/")[-1] for x in a][:4],
                  "| gltf-defaults-only:", [x.split("/")[-1] for x in b][:4])


if __name__ == "__main__":
    main()
