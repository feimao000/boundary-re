#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_resave_list_verify.py -- 基类修复验证重跑清单 (round 41).

从 base_mislabel_audit.tsv 取 affected_rows>0 的类（round40 89 类），
按 audit 同款口径（structure JSON exports[].class / imports[].class|name 引用）
在 bad_assets_triage.tsv 里找出引用这些类的坏资产行，再对回 resave_list.tsv
→ resave_list_verify.tsv（game_path/cls/category，供 run_resave_par.ps1 -List 重跑）。

同时输出 resave_list_verify_meta.tsv（game_path, hit_classes, hit_applied, hit_skip,
prev_status）: prev_status = 旧 manifests（p5>p4>p3>p2>p1>ue_resave, 后跑覆盖先跑）
里该行的旧状态, 用于跑后对比「救回数」。

applied/skip 依据 native_work/base_mislabel_fix_report.tsv（round40 大修逐类状态）;
缺失时全部按 applied 处理并告警。
"""
import csv
import json
import os
from collections import Counter

import _paths

WORK = _paths.assets_work()


def load_prev_status():
    """合并旧 resave 结果; 分区文件后跑覆盖先跑, 分区优先于全量基线."""
    base = os.path.join(WORK, "manifests", "ue_resave.tsv")
    parts = [os.path.join(WORK, "manifests", "ue_resave_p%d.tsv" % i) for i in (1, 2, 3, 4, 5)]
    prev = {}
    for path in [base] + parts:
        if not os.path.exists(path):
            continue
        for line in open(path, encoding="utf-8"):
            p = line.rstrip("\n").split("\t")
            if len(p) >= 3 and p[0] != "game_path":
                prev[p[0]] = p[2]
    return prev


def main():
    fix_rep = os.path.join(WORK, "..", "native_work", "base_mislabel_fix_report.tsv")
    status_by_cls = {}
    if os.path.exists(fix_rep):
        for r in csv.DictReader(open(fix_rep, encoding="utf-8"), delimiter="\t"):
            status_by_cls[r["class"]] = r["status"]
    else:
        print("WARN: fix report missing -> treat all affected as applied: %s" % fix_rep)

    audit = list(csv.DictReader(open(os.path.join(WORK, "base_mislabel_audit.tsv"),
                                     encoding="utf-8"), delimiter="\t"))
    affected = {r["class"] for r in audit if int(r["affected_rows"] or 0) > 0}
    print("affected classes (affected_rows>0): %d (applied %d / skip %d)" % (
        len(affected),
        sum(1 for c in affected if status_by_cls.get(c, "applied") == "applied"),
        sum(1 for c in affected if status_by_cls.get(c) == "skip")))

    by_short = {}
    for n in affected:
        by_short.setdefault(n[1:] if n[:1] in "UA" else n, set()).add(n)

    sdir = os.path.join(WORK, "export", "structure")
    triage = list(csv.DictReader(open(os.path.join(WORK, "bad_assets_triage.tsv"),
                                      encoding="utf-8"), delimiter="\t"))
    hits = {}  # asset -> (applied_cls set, skip_cls set)
    for r in triage:
        jp = os.path.join(sdir, r["asset"][6:] + ".json")
        if not os.path.exists(jp):
            continue
        d = json.load(open(jp, encoding="utf-8"))
        hit = set()
        for e in d.get("exports", []):
            c = e.get("class") or ""
            if c in affected:
                hit.add(c)
            for cand in (c, "U" + c, "A" + c):
                if cand in by_short:
                    hit |= by_short[cand]
        for im in d.get("imports", []):
            for k in ("class", "name"):
                c = im.get(k) or ""
                if c in affected:
                    hit.add(c)
                    continue
                for cand in (c, "U" + c, "A" + c):
                    if cand in by_short:
                        hit |= by_short[cand]
        hit &= affected
        if hit:
            ap = {c for c in hit if status_by_cls.get(c, "applied") == "applied"}
            sk = hit - ap
            hits[r["asset"]] = (ap, sk)

    resave = {}
    for line in open(os.path.join(WORK, "resave_list.tsv"), encoding="utf-8"):
        p = line.rstrip("\n").split("\t")
        if len(p) >= 3 and p[0] != "game_path":
            resave[p[0]] = (p[1], p[2])
    prev = load_prev_status()

    rows = []
    missing = []
    for asset, (ap, sk) in hits.items():
        if asset not in resave:
            missing.append(asset)
            continue
        cls, cat = resave[asset]
        rows.append({"game_path": asset, "cls": cls, "category": cat,
                     "hit_classes": ";".join(sorted(ap | sk)),
                     "hit_applied": ";".join(sorted(ap)),
                     "hit_skip": ";".join(sorted(sk)),
                     "prev_status": prev.get(asset, "absent")})
    rows.sort(key=lambda r: r["game_path"])

    dst = os.path.join(WORK, "resave_list_verify.tsv")
    with open(dst, "w", encoding="utf-8", newline="") as f:
        f.write("game_path\tcls\tcategory\n")
        for r in rows:
            f.write("%s\t%s\t%s\n" % (r["game_path"], r["cls"], r["category"]))
    meta = os.path.join(WORK, "resave_list_verify_meta.tsv")
    with open(meta, "w", encoding="utf-8", newline="") as f:
        f.write("game_path\thit_classes\thit_applied\thit_skip\tprev_status\tcls\tcategory\n")
        for r in rows:
            f.write("\t".join(r[k] for k in ("game_path", "hit_classes", "hit_applied",
                                             "hit_skip", "prev_status", "cls", "category")) + "\n")

    c_stat = Counter(r["prev_status"] for r in rows)
    c_cat = Counter(r["category"] for r in rows)
    pool_ap = sum(1 for r in rows if r["hit_applied"])
    pool_sk = sum(1 for r in rows if r["hit_skip"] and not r["hit_applied"])
    cue = [r for r in rows if r["hit_classes"].find("UPBSoundNodeVoice") >= 0]
    print("verify rows=%d -> %s" % (len(rows), dst))
    print("  applied-pool=%d skip-only=%d prev=%s" % (pool_ap, pool_sk, dict(c_stat)))
    print("  category=%s" % dict(c_cat))
    print("  SoundCue(UPBSoundNodeVoice) rows=%d prev=%s" % (
        len(cue), dict(Counter(r["prev_status"] for r in cue))))
    if missing:
        print("  WARN %d affected assets not in resave_list.tsv (e.g. %s)" % (
            len(missing), "; ".join(missing[:3])))


if __name__ == "__main__":
    main()
