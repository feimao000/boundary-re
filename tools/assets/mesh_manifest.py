#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""mesh_manifest.py -- 生成给 levels 用的「StaticMesh 资产 → glTF」映射表.

输入: <work>/manifests/mesh.tsv (reconcile_manifest.py 产出) + <work>/export/mesh/*.gltf
输出: <work>/manifests/meshes.tsv
列: game_path(原 /Game/...), primary(网格导出名), gltf, bin (相对 <work>), bytes,
    materials(glTF 里的材质名, ';' 分隔), images, status
"""
import csv
import json
import os
import sys

WORK = sys.argv[1] if len(sys.argv) > 1 else r"C:\Users\33735\Desktop\Daily\RE\out\assets_work"


def main():
    rows = list(csv.DictReader(open(os.path.join(WORK, "manifests", "mesh.tsv"), encoding="utf-8"), delimiter="\t"))
    out = []
    for r in rows:
        gltf = binf = mats = imgs = ""
        if r["status"] == "ok":
            fs = r["files"].split(";")
            g = [x for x in fs if x.endswith(".gltf")]
            b = [x for x in fs if x.endswith(".bin")]
            gltf = g[0] if g else ""
            binf = b[0] if b else ""
            try:
                j = json.load(open(os.path.join(WORK, "export", "mesh", gltf), encoding="utf-8"))
                mats = ";".join(m.get("name", "") for m in j.get("materials", []))[:300]
                imgs = ";".join(os.path.basename(i.get("uri", "")) for i in j.get("images", []))[:300]
            except Exception as e:  # noqa: BLE001
                print("WARN bad gltf", gltf, e)
        out.append({
            "game_path": r["game_path"], "primary": r["primary"],
            "gltf": ("export/mesh/" + gltf) if gltf else "",
            "bin": ("export/mesh/" + binf) if binf else "",
            "bytes": r["bytes"], "materials": mats, "images": imgs, "status": r["status"],
        })
    out.sort(key=lambda x: x["game_path"])
    dst = os.path.join(WORK, "manifests", "meshes.tsv")
    cols = ["game_path", "primary", "gltf", "bin", "bytes", "materials", "images", "status"]
    with open(dst, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t")
        w.writeheader()
        w.writerows(out)
    ok = sum(1 for x in out if x["status"] == "ok")
    print("meshes.tsv rows=%d ok=%d fail=%d -> %s" % (len(out), ok, len(out) - ok, dst))


if __name__ == "__main__":
    main()
