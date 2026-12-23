#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""analyze_resave_verify.py -- round41 基类修复验证重跑的救回统计 + triage 回写.

输入:
  <work>/resave_list_verify_meta.tsv   (make_resave_list_verify.py 产物: before 状态 + 命中类)
  <work>/manifests/ue_resave_p6.tsv    (run_resave_par.ps1 -Partition 6 重跑结果)
输出:
  控制台统计 (总救回 / applied 池 / skip 对照池 / SoundCue / 逐类表)
  <work>/resave_verify_stats.tsv       (逐类: pool/saved/still_bad/各状态)
  triage 回写: new==saved 的行 -> verdict=已救回, status=saved, note=round41, action=已重存
               (--write 才落盘; 同时同步仓库副本 --repo-copy <path>)
"""
import argparse
import csv
import os
from collections import Counter, defaultdict

import _paths

WORK = _paths.assets_work()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true", help="把已救回行回写 triage TSV")
    ap.add_argument("--repo-copy", default="", help="仓库副本路径 (与工作副本同内容时一并更新)")
    ARGS = ap.parse_args()

    meta = list(csv.DictReader(open(os.path.join(WORK, "resave_list_verify_meta.tsv"),
                                    encoding="utf-8"), delimiter="\t"))
    p6 = os.path.join(WORK, "manifests", "ue_resave_p6.tsv")
    after = {}
    for line in open(p6, encoding="utf-8"):
        p = line.rstrip("\n").split("\t")
        if len(p) >= 3 and p[0] != "game_path":
            after[p[0]] = {"status": p[2], "class_loaded": p[3] if len(p) > 3 else "",
                           "note": p[5] if len(p) > 5 else ""}

    n_done = sum(1 for r in meta if r["game_path"] in after)
    print("verify rows=%d done=%d pending=%d" % (len(meta), n_done, len(meta) - n_done))

    per_cls = defaultdict(lambda: Counter())
    trans = Counter()
    pools = {"applied": Counter(), "skip_only": Counter(), "both": Counter()}
    cue = Counter()
    for r in meta:
        a = after.get(r["game_path"])
        new = a["status"] if a else "pending"
        trans["%s->%s" % (r["prev_status"], new)] += 1
        ap_n, sk_n = bool(r["hit_applied"]), bool(r["hit_skip"])
        pool = "both" if (ap_n and sk_n) else ("applied" if ap_n else "skip_only")
        pools[pool][new] += 1
        for c in (r["hit_applied"] + ";" + r["hit_skip"]).split(";"):
            if c:
                per_cls[c]["pool"] += 1
                per_cls[c][new] += 1
        if "UPBSoundNodeVoice" in r["hit_classes"]:
            cue[new] += 1

    print("\n== 状态转移 (prev->new) ==")
    for k, v in sorted(trans.items()):
        print("  %-28s %d" % (k, v))
    print("\n== 池汇总 ==")
    for name, c in pools.items():
        saved = c.get("saved", 0)
        pool_n = sum(c.values())
        done_n = pool_n - c.get("pending", 0)
        print("  %-9s pool=%-5d done=%-5d saved=%-5d (%.1f%% of done) %s" % (
            name, pool_n, done_n, saved, 100.0 * saved / max(1, done_n),
            dict((k, v) for k, v in c.items() if k != "saved")))
    print("\n== SoundCue (UPBSoundNodeVoice 直接受益) ==")
    cue_done = sum(v for k, v in cue.items() if k != "pending")
    print("  pool=%d done=%d saved=%d (%.1f%%) %s" % (
        sum(cue.values()), cue_done, cue.get("saved", 0),
        100.0 * cue.get("saved", 0) / max(1, cue_done),
        dict((k, v) for k, v in cue.items() if k != "saved")))

    print("\n== 逐类 (pool>=3) ==")
    rows = []
    for c, d in per_cls.items():
        rows.append((d["pool"], c, dict(d)))
    for pool_n, c, d in sorted(rows, reverse=True):
        if pool_n < 3:
            continue
        done_n = pool_n - d.get("pending", 0)
        print("  %-42s pool=%-4d done=%-4d saved=%-4d %s" % (
            c, pool_n, done_n, d.get("saved", 0),
            dict((k, v) for k, v in d.items() if k not in ("saved", "pool", "pending"))))

    stats = os.path.join(WORK, "resave_verify_stats.tsv")
    with open(stats, "w", encoding="utf-8", newline="") as f:
        f.write("class\tpool\tdone\tsaved\tload_none\tcrash\tsave_false\texc\tcrash_deterministic\tother\n")
        for pool_n, c, d in sorted(rows, reverse=True):
            done_n = pool_n - d.get("pending", 0)
            known = {"pool", "done", "saved", "pending", "load_none", "crash", "save_false",
                     "exc", "crash_deterministic"}
            other = sum(v for k, v in d.items() if k not in known)
            f.write("\t".join(str(x) for x in (
                c, pool_n, done_n, d.get("saved", 0), d.get("load_none", 0), d.get("crash", 0),
                d.get("save_false", 0), d.get("exc", 0), d.get("crash_deterministic", 0),
                other)) + "\n")
    print("stats -> %s" % stats)

    if ARGS.write:
        rescued = {r["game_path"] for r in meta
                   if after.get(r["game_path"], {}).get("status") == "saved"}
        targets = [os.path.join(WORK, "bad_assets_triage.tsv")]
        if ARGS.repo_copy:
            targets.append(ARGS.repo_copy)
        for path in targets:
            src = open(path, encoding="utf-8", newline="").read()
            lines = src.splitlines(True)
            rd = csv.DictReader(open(path, encoding="utf-8"), delimiter="\t")
            cols = rd.fieldnames
            out = []
            n_hit = 0
            for r in rd:
                if r["asset"] in rescued and r["verdict"] != "已救回":
                    prev = r["status"]
                    hits = next((m["hit_classes"] for m in meta if m["game_path"] == r["asset"]), "")
                    r["verdict"] = "已救回"
                    r["status"] = "saved"
                    r["action"] = "已重存（round41 基类修复后编辑器可编辑）"
                    r["note"] = "round41 基类修复验证重跑: prev=%s; hit=%s" % (prev, hits)
                    n_hit += 1
                out.append(r)
            tmp = path + ".tmp"
            with open(tmp, "w", encoding="utf-8", newline="") as f:
                w = csv.DictWriter(f, fieldnames=cols, delimiter="\t", lineterminator="\n")
                w.writeheader()
                w.writerows(out)
            os.replace(tmp, path)
            print("triage updated: %s (rescued rows marked: %d)" % (path, n_hit))


if __name__ == "__main__":
    main()
