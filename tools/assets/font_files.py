#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""font_files.py -- 字体文件清单: 游戏 pak 里的原始字体文件 (.ttf/.otf/.ufont) 已随 repak 解包落盘.

输出 manifests/fonts.tsv: kind(ttf/otf/ufont/font_asset/fontface_asset), relpath, extracted(相对 assets_work), bytes, exists
(字体本体 = 解包树里的 .ttf/.ufont, 可直接编辑/替换; Font/FontFace 资产只是引用它们的 UE 资源, 结构 JSON 见 export/structure.)
"""
import csv
import os

import _paths

W = _paths.assets_work()
CONTENT = os.path.join(W, "repak_content", "ProjectBoundary", "Content")
FONT_EXT = (".ttf", ".otf", ".ufont")


def main():
    idx = list(csv.DictReader(open(os.path.join(W, "paks_index.tsv"), encoding="utf-8"), delimiter="\t"))
    inv = {r["relpath"]: r for r in csv.DictReader(open(os.path.join(W, "inventory_repak.tsv"), encoding="utf-8"), delimiter="\t")}
    rows = []
    for r in idx:
        p = r["path"]
        if not p.startswith("ProjectBoundary/Content/"):
            continue
        rel = p[len("ProjectBoundary/Content/"):]
        ext = os.path.splitext(rel)[1].lower()
        if ext in FONT_EXT:
            fp = os.path.join(CONTENT, rel.replace("/", os.sep))
            rows.append({"kind": ext[1:], "relpath": rel, "extracted": "repak_content/ProjectBoundary/Content/" + rel,
                         "bytes": os.path.getsize(fp) if os.path.exists(fp) else 0,
                         "exists": "1" if os.path.exists(fp) else "0"})
    for rel, r in inv.items():
        if r["cls"] in ("Font", "FontFace"):
            rows.append({"kind": "font_asset" if r["cls"] == "Font" else "fontface_asset",
                         "relpath": rel, "extracted": "", "bytes": r.get("uexp_bytes", ""), "exists": ""})
    from collections import Counter
    c = Counter(x["kind"] for x in rows)
    dst = os.path.join(W, "manifests", "fonts.tsv")
    cols = ["kind", "relpath", "extracted", "bytes", "exists"]
    with open(dst, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t")
        w.writeheader()
        w.writerows(sorted(rows, key=lambda x: (x["kind"], x["relpath"])))
    print("fonts.tsv:", len(rows), dict(c), "->", dst)
    for x in rows:
        if x["kind"] in ("ttf", "otf"):
            print("  ", x["kind"], x["relpath"], x["bytes"])


if __name__ == "__main__":
    main()
