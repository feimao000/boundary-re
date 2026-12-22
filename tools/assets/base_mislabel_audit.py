#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""base_mislabel_audit.py -- PBGenerated.h vs sdk_schema.json 基类错标审计 (round 40).

1) 解析 ue/Source/ProjectBoundary/PBGenerated.h 的 `class X : public B` (760 类)
2) 与 RE/out/sdk_schema.json 的 `base` 比对 → 错标类 (wrong=PBGenerated 的基类, right=SDK base)
3) 受影响资产行数: bad_assets_triage.tsv 的 3,132 行里, structure JSON 的 exports[].class / imports[].class|name 引用该类的行数
   (另给 bp_chain_rows: BP 资产按 sdk 类继承链经过该类的行数, 仅参考)
输出: <work>/base_mislabel_audit.tsv, <work>/base_mislabel_audit.md
用法: python tools/assets/base_mislabel_audit.py
"""
import csv
import json
import os
import re
from collections import Counter, defaultdict

import _paths

REPO = _paths.REPO_ROOT
W = _paths.assets_work()
SDK = os.path.join(os.path.dirname(W), "sdk_schema.json")


def main():
    text = open(os.path.join(REPO, "ue", "Source", "ProjectBoundary", "PBGenerated.h"),
                encoding="utf-8", errors="replace").read()
    decls = re.findall(r"class\s+(\w+)\s*(?:final\s*)?:\s*public\s+(\w+)", text)
    pb = {}
    for n, b in decls:
        pb.setdefault(n, b)
    sdk = json.load(open(SDK, encoding="utf-8"))

    mis = {}
    for n, b in pb.items():
        e = sdk.get(n)
        if e and e.get("base") and e["base"] != b:
            mis[n] = (b, e["base"])

    rows = list(csv.DictReader(open(os.path.join(W, "bad_assets_triage.tsv"), encoding="utf-8"), delimiter="\t"))
    sdir = os.path.join(W, "export", "structure")

    # full-name ↔ structure-JSON short name (U/A prefix stripped)
    by_short = {}
    for n in mis:
        by_short.setdefault(n[1:] if n[:1] in "UA" else n, set()).add(n)

    aff = Counter()
    aff_cl = defaultdict(Counter)
    for r in rows:
        jp = os.path.join(sdir, r["asset"][6:] + ".json")
        if not os.path.exists(jp):
            continue
        d = json.load(open(jp, encoding="utf-8"))
        hit = set()
        for e in d.get("exports", []):
            c = e.get("class") or ""
            for cand in (c, "U" + c, "A" + c):
                hit |= by_short.get(cand, set()) if cand in by_short else set()
            if c in mis:
                hit.add(c)
        for im in d.get("imports", []):
            for k in ("class", "name"):
                c = im.get(k) or ""
                if c in mis:
                    hit.add(c)
                    continue
                for cand in (c, "U" + c, "A" + c):
                    if cand in by_short:
                        hit |= by_short[cand]
        for c in hit:
            aff[c] += 1
            aff_cl[c][r["cluster"]] += 1

    # bp chain: BP asset basename -> sdk class -> base chain
    def chain(c):
        out, seen = [], set()
        while c and c in sdk and c not in seen:
            seen.add(c)
            out.append(c)
            c = sdk[c].get("base")
        return out

    chain_rows = Counter()
    for r in rows:
        nm = r["asset"].rsplit("/", 1)[-1]
        found = None
        for c in ("A" + nm + "_C", "U" + nm + "_C", nm + "_C", "A" + nm, "U" + nm, nm):
            if c in sdk:
                found = c
                break
        if not found:
            continue
        for c in chain(found):
            if c in mis:
                chain_rows[c] += 1

    out = []
    for n, (wb, rb) in mis.items():
        out.append({
            "class": n, "wrong_base": wb, "right_base": rb,
            "affected_rows": aff.get(n, 0),
            "affected_clusters": ";".join("%s:%d" % kv for kv in aff_cl[n].most_common()) if n in aff_cl else "",
            "bp_chain_rows": chain_rows.get(n, 0),
        })
    out.sort(key=lambda x: (-x["affected_rows"], -x["bp_chain_rows"], x["class"]))

    dst = os.path.join(W, "base_mislabel_audit.tsv")
    with open(dst, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["class", "wrong_base", "right_base", "affected_rows",
                                          "affected_clusters", "bp_chain_rows"], delimiter="\t")
        w.writeheader()
        w.writerows(out)

    md = os.path.join(W, "base_mislabel_audit.md")
    with open(md, "w", encoding="utf-8") as f:
        f.write("# PBGenerated.h vs sdk_schema.json 基类错标审计（round 40）\n\n")
        f.write("- PBGenerated.h 类声明 %d；能在 sdk_schema 找到的 %d；**基类不一致 %d**（%.1f%%）。\n" % (
            len(pb), sum(1 for n in pb if n in sdk), len(mis), 100.0 * len(mis) / max(1, sum(1 for n in pb if n in sdk))))
        f.write("- 其中被 bad_assets_triage 的 structure JSON 引用的类：%d（affected_rows>0）。\n" % sum(1 for x in out if x["affected_rows"]))
        f.write("- `affected_rows` = 3,132 坏资产行中 structure exports[].class / imports[].class|name 引用该类的行数；"
                "`bp_chain_rows` = BP 资产按 sdk 继承链经过该类的行数（参考）。\n\n")
        f.write("| 类名 | 错标基类 | 正确基类 | 受影响资产行数 | bp_chain_rows | 受影响簇 |\n|---|---|---|---:|---:|---|\n")
        for x in out:
            f.write("| %s | %s | %s | %d | %d | %s |\n" % (
                x["class"], x["wrong_base"], x["right_base"], x["affected_rows"], x["bp_chain_rows"], x["affected_clusters"]))
    print("audit: %d classes, %d mismatches, %d referenced -> %s" % (
        len(pb), len(mis), sum(1 for x in out if x["affected_rows"]), dst))


if __name__ == "__main__":
    main()
