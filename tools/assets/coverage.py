#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""coverage.py -- 汇总全量覆盖清单: 每个资产 → 开放格式导出状态 + UE 重建状态.

输入: <work>/inventory_repak.tsv + manifests/{mesh,skeletal,anim,texture,sound,material}.tsv + manifests/ue_resave.tsv
输出: <work>/manifests/coverage.tsv
列: game_path, cls, open_kind, open_status, open_bytes, open_files, ue_status, ue_note
"""
import csv
import os
import sys

WORK = sys.argv[1] if len(sys.argv) > 1 else r"C:\Users\33735\Desktop\Daily\RE\out\assets_work"
MAN = os.path.join(WORK, "manifests")

KIND_OF = {
    "StaticMesh": "mesh", "SkeletalMesh": "skeletal", "AnimSequence": "anim",
    "Texture2D": "texture", "LightMapTexture2D": "texture", "TextureCube": "texture",
    "VolumeTexture": "texture", "TextureRenderTarget2D": "texture",
    "SoundWave": "sound",
    "Material": "material", "MaterialInstanceConstant": "material",
    "MaterialFunction": "material", "MaterialParameterCollection": "material",
}


def load(name):
    p = os.path.join(MAN, name)
    if not os.path.exists(p):
        return {}
    return {r["game_path"]: r for r in csv.DictReader(open(p, encoding="utf-8"), delimiter="\t")}


def main():
    inv = list(csv.DictReader(open(os.path.join(WORK, "inventory_repak.tsv"), encoding="utf-8"), delimiter="\t"))
    kinds = {k: load(k + ".tsv") for k in ["mesh", "skeletal", "anim", "texture", "sound", "material"]}
    ue = load("ue_resave.tsv")
    struct = load("structure.tsv")
    out = []
    from collections import Counter
    stats = Counter()
    for r in inv:
        gp = "/Game/" + r["relpath"][:-7]
        cls = r["cls"]
        kind = KIND_OF.get(cls, "")
        m = kinds.get(kind, {}).get(gp) if kind else None
        if m:
            ost, ofiles, obytes = m.get("status", ""), m.get("files", ""), m.get("bytes", "")
        elif kind:
            ost, ofiles, obytes = "pending", "", ""
        else:
            ost, ofiles, obytes = "not_planned", "", ""
        u = ue.get(gp)
        us = u.get("status", "pending") if u else "pending"
        out.append({"game_path": gp, "cls": cls, "open_kind": kind, "open_status": ost,
                    "open_bytes": obytes, "open_files": ofiles,
                    "structure_status": (struct.get(gp) or {}).get("status", "pending"),
                    "structure_json": (struct.get(gp) or {}).get("json", ""),
                    "ue_status": us, "ue_note": u.get("note", "") if u else ""})
        stats["open:" + (ost or "?")] += 1
        stats["ue:" + us] += 1
    dst = os.path.join(MAN, "coverage.tsv")
    cols = ["game_path", "cls", "open_kind", "open_status", "open_bytes", "open_files",
            "structure_status", "structure_json", "ue_status", "ue_note"]
    with open(dst, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t", extrasaction="ignore")
        w.writeheader()
        w.writerows(out)
    print("coverage rows=%d -> %s" % (len(out), dst))
    for k in sorted(stats):
        print("  %-28s %d" % (k, stats[k]))


if __name__ == "__main__":
    main()
