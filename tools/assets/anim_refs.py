#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""anim_refs.py -- AnimMontage 的依赖包表 (AnimMontage → 动画序列/骨架/Notify/音效…).

cooked AnimMontage 的 uasset 名字表里带它引用到的包路径 (/Game/... 或 /Engine/...)；按名字表提取
(排除自身包路径) → deps；再用 inventory 把 deps 分到 anim_sequences / skeletons / 其它。
输出 manifests/anim_montage_refs.tsv: montage_path, n_deps, anim_sequences, skeletons, deps
"""
import csv
import os
import sys

import _paths

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.abspath(os.path.join(HERE, "..")))
from uasset_parse import parse_summary, read_names  # noqa: E402

W = _paths.assets_work()
CONTENT = os.path.join(W, "repak_content", "ProjectBoundary", "Content")


def main():
    inv = list(csv.DictReader(open(os.path.join(W, "inventory_repak.tsv"), encoding="utf-8"), delimiter="\t"))
    cls_of = {"/Game/" + r["relpath"][:-7]: r["cls"] for r in inv}
    rows = []
    for r in inv:
        if r["cls"] != "AnimMontage":
            continue
        gp = "/Game/" + r["relpath"][:-7]
        p = os.path.join(CONTENT, r["relpath"])
        try:
            d = open(p, "rb").read()
            o = parse_summary(d)
            names = read_names(d, o)
            deps = []
            for n in names:
                if (n.startswith("/Game/") or n.startswith("/Engine/")) and n != gp:
                    deps.append(n)
            deps = list(dict.fromkeys(deps))
            seqs = [x for x in deps if cls_of.get(x) == "AnimSequence"]
            skels = [x for x in deps if cls_of.get(x) == "Skeleton"]
            rows.append({"montage_path": gp, "n_deps": len(deps), "anim_sequences": ";".join(seqs),
                         "skeletons": ";".join(skels), "deps": ";".join(deps)})
        except Exception as e:  # noqa: BLE001
            rows.append({"montage_path": gp, "n_deps": 0, "anim_sequences": "", "skeletons": "",
                         "deps": "", "err": str(e)[:80]})
    dst = os.path.join(W, "manifests", "anim_montage_refs.tsv")
    cols = ["montage_path", "n_deps", "anim_sequences", "skeletons", "deps", "err"]
    with open(dst, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t", extrasaction="ignore")
        w.writeheader()
        w.writerows(sorted(rows, key=lambda x: x["montage_path"]))
    n_seq = sum(len([x for x in r["anim_sequences"].split(";") if x]) for r in rows)
    print("anim_montage_refs.tsv: %d montages, deps=%d, seq_refs=%d, with_seq=%d -> %s" % (
        len(rows), sum(r["n_deps"] for r in rows), n_seq, sum(1 for r in rows if r["anim_sequences"]), dst))


if __name__ == "__main__":
    main()
