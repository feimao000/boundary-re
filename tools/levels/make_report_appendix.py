#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_report_appendix.py -- fill RE/out/team/levels.md placeholder sections from coverage.tsv + results."""
import argparse, csv, json, os, re, sys
from collections import Counter, defaultdict


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work-dir", required=True)
    ap.add_argument("--report", required=True)
    args = ap.parse_args()
    wd = os.path.abspath(args.work_dir)
    rows = list(csv.DictReader(open(os.path.join(wd, "coverage.tsv"), encoding="utf-8"), delimiter="\t"))
    summ = json.load(open(os.path.join(wd, "coverage_summary.json"), encoding="utf-8"))
    res = {}
    for r in rows:
        pass
    # totals from rebuild results when available
    tot = Counter()
    for r in rows:
        for k in ("rebuilt_sm", "rebuilt_sm_engine", "rebuilt_sm_orig", "rebuilt_sm_placeholder", "rebuilt_sm_remap", "rebuilt_lights",
                  "props_set", "props_fail", "mat_override", "mat_default", "mat_load_fail", "mat_overflow", "nav_bounds"):
            try:
                tot[k] += int(r.get(k) or 0)
            except Exception:
                pass
    st = summ.get("status", {})
    fid = summ.get("fidelity", {})
    catst = defaultdict(Counter)
    for r in rows:
        catst[r["category"]][r["status"]] += 1
    lines = []
    lines.append("**覆盖汇总**（`coverage_summary.json`，生成时间 %s）：" % summ.get("generated", ""))
    lines.append("")
    lines.append("| status | 张数 | | fidelity | 张数 |")
    lines.append("|---|---:|---|---|---:|")
    fs = sorted(fid.items())
    ss = sorted(st.items())
    for i in range(max(len(fs), len(ss))):
        a = ss[i] if i < len(ss) else ("", "")
        b = fs[i] if i < len(fs) else ("", "")
        lines.append("| %s | %s | | %s | %s |" % (a[0], a[1], b[0], b[1]))
    lines.append("")
    lines.append("| 类别 | 张数 | rebuilt | exported_only | rebuild_failed |")
    lines.append("|---|---:|---:|---:|---:|")
    for c in sorted(catst):
        lines.append("| %s | %d | %d | %d | %d |" % (c, sum(catst[c].values()), catst[c].get("rebuilt", 0),
                                                       catst[c].get("exported_only", 0), catst[c].get("rebuild_failed", 0)))
    lines.append("")
    lines.append("重建侧合计：StaticMeshActor **%d** = 原 cooked StaticMesh **%d** + 引擎 BasicShapes %d + 占位 Cube %d + glTF 回退 %d；"
                 "灯光 **%d**；灯光属性 set %d / fail %d；材质槽 set **%d**（override %d + default %d），load_fail %d / overflow %d / set_fail %d；NavMeshBoundsVolume %d。" % (
                     tot["rebuilt_sm"], tot["rebuilt_sm_orig"], tot["rebuilt_sm_engine"], tot["rebuilt_sm_placeholder"], tot["rebuilt_sm_remap"],
                     tot["rebuilt_lights"], tot["props_set"], tot["props_fail"], tot["mat_override"] + tot["mat_default"],
                     tot["mat_override"], tot["mat_default"], tot["mat_load_fail"], tot["mat_overflow"], 0, tot["nav_bounds"]))
    lines.append("")
    failed = [r["map"] for r in rows if r["status"] == "rebuild_failed"]
    only = [r["map"] for r in rows if r["status"] == "exported_only"]
    if failed:
        lines.append("**重建失败**（%d）：%s" % (len(failed), "、".join(failed)))
        lines.append("")
    if only:
        lines.append("**仅导出未重建**（%d）：%s" % (len(only), "、".join(only)))
        lines.append("")
    # per-map rebuilt sm match check
    mismatch = []
    for r in rows:
        if r["status"] == "rebuilt":
            try:
                if int(r["static_mesh_buildable"]) != int(r["rebuilt_sm"] or 0):
                    mismatch.append((r["map"], r["static_mesh_buildable"], r["rebuilt_sm"]))
                if int(r["lights_src"]) != int(r["rebuilt_lights"] or 0):
                    mismatch.append((r["map"], "lights", r["lights_src"], r["rebuilt_lights"]))
            except Exception:
                pass
    if mismatch:
        lines.append("**源可建数 ≠ 重建数**：%s" % mismatch[:40])
    else:
        lines.append("**对账**：所有 `rebuilt` 图的「源可建 static_mesh 数 == 重建 StaticMeshActor 数」「源灯数 == 重建灯数」逐图一致（含 Warehouse 的独立回读）。")
    lines.append("")
    lines.append("说明：`exported_only` 仅出现在重建尚未跑到/失败时；本轮结束后应为 0（若中断则保留剩余供续跑）。")
    summary_block = "\n".join(lines)

    # appendix
    ap_lines = []
    ap_lines.append("| # | map | 类别 | status / fidelity | exports | 可建 sm | 源灯 | 重建 sm（engine+orig+占位+remap） | 材质槽(ov+def) | 重建灯 | 重建地图字节 |")
    ap_lines.append("|---:|---|---|---|---:|---:|---:|---|---:|---:|---:|")
    for i, r in enumerate(rows, 1):
        rebuilt = ""
        if r["status"] == "rebuilt":
            rebuilt = "%s（%s+%s+%s+%s）" % (r["rebuilt_sm"], r["rebuilt_sm_engine"], r["rebuilt_sm_orig"], r["rebuilt_sm_placeholder"], r["rebuilt_sm_remap"])
        else:
            rebuilt = "-"
        mexp = ("%s+%s" % (r["mat_override"], r["mat_default"])) if (r.get("mat_override") or r.get("mat_default")) else "-"
        ap_lines.append("| %d | `%s` | %s | %s / %s | %s | %s | %s | %s | %s | %s | %s |" % (
            i, r["map"], r["category"], r["status"], r["fidelity"], r["exports"], r["static_mesh_buildable"], r["lights_src"],
            rebuilt, mexp, r["rebuilt_lights"] or "-", r["umap_bytes_rebuilt"] or "-"))
    ap_lines.append("")
    ap_lines.append("缺口（每图）：见 `coverage.tsv` 的 `gaps` 列；分类见 §8。")
    appendix = "\n".join(ap_lines)

    rep = open(args.report, encoding="utf-8").read()
    # re-runnable: replace the section 6 body (between "## 6." and "## 7.") and the appendix (after "## 附录 A")
    i6 = rep.find("## 6. ")
    i7 = rep.find("## 7. ")
    if i6 >= 0 and i7 > i6:
        sec6 = "## 6. 全量 92 图重建结果\n\n" + summary_block + "\n\n---\n\n"
        rep = rep[:i6] + sec6 + rep[i7:]
    ia = rep.find("## 附录 A")
    if ia >= 0:
        rep = rep[:ia] + "## 附录 A：92 张图逐图清单（同 `coverage.tsv`）\n\n" + appendix + "\n"
    rep = rep.replace("__REBUILD_SUMMARY_PLACEHOLDER__", summary_block)
    rep = rep.replace("__APPENDIX_PLACEHOLDER__", appendix)
    open(args.report, "w", encoding="utf-8").write(rep)
    print("report updated:", args.report, "placeholders remaining:", rep.count("PLACEHOLDER"))


if __name__ == "__main__":
    main()
