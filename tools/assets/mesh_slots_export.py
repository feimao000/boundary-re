#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""mesh_slots_export.py -- 把 ue_dump_mesh_slots.py 的 mesh_slot_materials.tsv 转成 levels 可直接用的
「mesh 默认材质（按 slot 顺序）」JSON, 并给对照统计.

输出 manifests/mesh_default_materials_slots.json:
  { "<orig mesh ref, 如 /Game/.../Mesh_St_X.Mesh_St_X>": [slot0 material, slot1 material, ...] }
  (与 levels 现有 mesh_default_materials.json 同 key 格式, 但顺序=StaticMesh 真实 slot 顺序, 来自 static_materials;
   slot 无 material 时为空串, 保持下标与 slot 对齐)
用法: python tools/assets/mesh_slots_export.py
"""
import csv
import json
import os
from collections import OrderedDict

import _paths

W = _paths.assets_work()
MAN = os.path.join(W, "manifests")


def main():
    p = os.path.join(MAN, "mesh_slot_materials.tsv")
    rows = list(csv.DictReader(open(p, encoding="utf-8"), delimiter="\t"))
    by = OrderedDict()
    for r in rows:
        if r["status"] != "ok":
            continue
        by.setdefault(r["game_path"], []).append((int(r["slot_index"]), r["material_path"]))
    out = OrderedDict()
    n_empty = 0
    for gp, slots in by.items():
        slots.sort()
        base = gp.rsplit("/", 1)[-1]
        key = gp + "." + base
        arr = []
        for i, mp in slots:
            if not mp:
                n_empty += 1
            arr.append(mp or "")
        out[key] = arr
    dst = os.path.join(MAN, "mesh_default_materials_slots.json")
    json.dump(out, open(dst, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print("mesh_default_materials_slots.json: meshes=%d slots=%d empty_slots=%d -> %s" % (
        len(out), sum(len(v) for v in out.values()), n_empty, dst))


if __name__ == "__main__":
    main()
