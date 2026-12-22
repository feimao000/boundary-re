#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_report_appendix.py -- fill RE/out/team/levels.md placeholder sections from coverage.tsv + results."""
import argparse, csv, json
from collections import Counter, defaultdict
from pathlib import Path


def count(row, key):
    value = row.get(key)
    return int(value) if value and value.isdecimal() else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work-dir", required=True)
    ap.add_argument("--report", required=True)
    args = ap.parse_args()
    wd = Path(args.work_dir)
    with (wd / "coverage.tsv").open(encoding="utf-8-sig", newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    summ = json.loads((wd / "coverage_summary.json").read_text(encoding="utf-8-sig"))
    rebuilt_rows = [r for r in rows if r["status"] == "rebuilt"]

    def total(*keys):
        values = [count(r, key) for r in rebuilt_rows for key in keys]
        return sum(values) if values and None not in values else "未知"

    st = Counter(r["status"] for r in rows)
    fid = Counter(r["fidelity"].partition(" ")[0] for r in rows)
    catst = defaultdict(Counter)
    for r in rows:
        catst[r["category"]][r["status"]] += 1
    lines = []
    lines.append("**覆盖汇总**（`coverage.tsv`，生成时间 %s）：" % summ.get("generated", ""))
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
    lines.append("重建侧合计（仅 `rebuilt`）：StaticMeshActor **%s**（原 cooked StaticMesh %s、引擎 BasicShapes %s、占位 Cube %s、glTF 回退 %s）；"
                 "灯光 **%s**；灯光属性 set %s / fail %s；材质槽 set **%s**（override %s + default %s），load_fail %s / overflow %s / set_fail %s；NavMeshBoundsVolume %s。" % (
                     total("rebuilt_sm"), total("rebuilt_sm_orig"), total("rebuilt_sm_engine"), total("rebuilt_sm_placeholder"), total("rebuilt_sm_remap"),
                     total("rebuilt_lights"), total("props_set"), total("props_fail"), total("mat_override", "mat_default"),
                     total("mat_override"), total("mat_default"), total("mat_load_fail"), total("mat_overflow"), total("mat_set_fail"), total("nav_bounds")))
    lines.append("")
    failed = [r["map"] for r in rows if r["status"] == "rebuild_failed"]
    only = [r["map"] for r in rows if r["status"] == "exported_only"]
    if failed:
        lines.append("**重建失败或产物未确认**（%d）：%s" % (len(failed), "、".join(failed)))
        lines.append("")
    if only:
        lines.append("**缺少有效重建记录**（%d）：%s" % (len(only), "、".join(only)))
        lines.append("")
    # per-map rebuilt sm match check
    mismatch, unknown = [], []
    for r in rebuilt_rows:
        for src, dst in (("static_mesh_buildable", "rebuilt_sm"), ("lights_src", "rebuilt_lights")):
            expected, actual = count(r, src), count(r, dst)
            if r.get("export_ok") != "1" or None in (expected, actual):
                unknown.append((r["map"], src, dst))
            elif expected != actual:
                mismatch.append((r["map"], src, expected, actual))
    if not rebuilt_rows:
        lines.append("**对账**：无可核对的 `rebuilt` 记录。")
    if unknown:
        lines.append("**缺少或无效的对账统计**：%s" % unknown[:40])
    if mismatch:
        lines.append("**源可建数 ≠ 重建数**：%s" % mismatch[:40])
    if rebuilt_rows and not unknown and not mismatch:
        lines.append("**对账**：%d 张 `rebuilt` 图的可建网格、灯光数量与重建记录逐图一致。" % len(rebuilt_rows))
    lines.append("")
    lines.append("说明：以上仅核对台账记录，不代表编辑器回读、材质效果或寻路验证。")
    summary_block = "\n".join(lines)

    # appendix
    ap_lines = []
    ap_lines.append("| # | map | 类别 | status / fidelity | exports | 可建 sm | 源灯 | 重建 sm（engine+orig+占位+remap） | 材质槽(ov+def) | 重建灯 | 重建地图字节 |")
    ap_lines.append("|---:|---|---|---|---:|---:|---:|---|---:|---:|---:|")
    for i, r in enumerate(rows, 1):
        def cell(key):
            return r.get(key) or "-"

        if r["status"] == "rebuilt":
            rebuilt = "%s（%s+%s+%s+%s）" % (cell("rebuilt_sm"), cell("rebuilt_sm_engine"), cell("rebuilt_sm_orig"), cell("rebuilt_sm_placeholder"), cell("rebuilt_sm_remap"))
        else:
            rebuilt = "-"
        mexp = ("%s+%s" % (cell("mat_override"), cell("mat_default"))) if (r.get("mat_override") or r.get("mat_default")) else "-"
        ap_lines.append("| %d | `%s` | %s | %s / %s | %s | %s | %s | %s | %s | %s | %s |" % (
            i, r["map"], r["category"], r["status"], r["fidelity"], cell("exports"), cell("static_mesh_buildable"), cell("lights_src"),
            rebuilt, mexp, cell("rebuilt_lights"), cell("umap_bytes_rebuilt")))
    ap_lines.append("")
    ap_lines.append("缺口（每图）：见 `coverage.tsv` 的 `gaps` 列；分类见 §8。")
    appendix = "\n".join(ap_lines)

    rep = Path(args.report).read_text(encoding="utf-8")
    # re-runnable: replace the section 6 body (between "## 6." and "## 7.") and the appendix (after "## 附录 A")
    i6 = rep.find("## 6. ")
    i7 = rep.find("## 7. ")
    if i6 >= 0 and i7 > i6:
        sec6 = f"## 6. 重建结果（{len(rows)} 张图）\n\n" + summary_block + "\n\n---\n\n"
        rep = rep[:i6] + sec6 + rep[i7:]
    ia = rep.find("## 附录 A")
    if ia >= 0:
        rep = rep[:ia] + f"## 附录 A：{len(rows)} 张图逐图清单（同 `coverage.tsv`）\n\n" + appendix + "\n"
    rep = rep.replace("__REBUILD_SUMMARY_PLACEHOLDER__", summary_block)
    rep = rep.replace("__APPENDIX_PLACEHOLDER__", appendix)
    Path(args.report).write_text(rep, encoding="utf-8")
    print("report updated:", args.report, "placeholders remaining:", rep.count("PLACEHOLDER"))


if __name__ == "__main__":
    main()
