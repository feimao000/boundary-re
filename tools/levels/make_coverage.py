#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_coverage.py -- merge export_index.tsv + rebuild/<map>.json into RE/out/levels_work/coverage.tsv.

coverage.tsv is the single per-map ledger:
  map / category / status / fidelity / export stats / rebuild stats / gaps / notes
"""
import argparse, csv, glob, json, os, time
from collections import Counter
from pathlib import Path

HERE = os.path.dirname(os.path.abspath(__file__))


def project_dir(value):
    value = value or os.environ.get("PB_UE_PROJECT") or os.environ.get("UE_PROJECT")
    if value:
        path = Path(value).expanduser().resolve()
        return path.parent if path.suffix.lower() == ".uproject" else path
    repo = Path(HERE).parents[1]
    external = repo.parent / "UEProjects" / "ProjectBoundary"
    return external if external.is_dir() else repo / "ue"


def count(value):
    # 缺失或非法计数不等于实测的 0。
    return int(value) if str(value).isdecimal() else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work-dir", required=True)
    ap.add_argument("--maps-root", default="")
    ap.add_argument("--ue-project", default="", help="UE project directory or .uproject (PB_UE_PROJECT, UE_PROJECT, sibling UEProjects/ProjectBoundary, repo ue/)")
    ap.add_argument("--rebuilt-dir", default="", help="rebuilt .umap dir (default: <ue-project>/Content/Maps/LevelsRebuilt)")
    ap.add_argument("--rebuild-subdir", default="", help="rebuild results (default: rebuild_orig, rebuild_real, then rebuild)")
    ap.add_argument("--out", default="", help="coverage output (default <work-dir>/coverage.tsv)")
    args = ap.parse_args()
    wd = os.path.abspath(args.work_dir)
    rebuilt_root = os.path.abspath(args.rebuilt_dir or project_dir(args.ue_project) / "Content/Maps/LevelsRebuilt")

    with open(os.path.join(wd, "export_index.tsv"), encoding="utf-8-sig", newline="") as f:
        exp = {d["map"]: d for d in csv.DictReader(f, delimiter="\t")}

    # extra per-map facts from export JSON
    extra = {}
    for f in glob.glob(os.path.join(wd, "export", "*.json")):
        try:
            j = json.loads(Path(f).read_text(encoding="utf-8-sig"))
        except (OSError, ValueError):
            continue
        if not isinstance(j, dict) or not isinstance(j.get("map"), str) or not isinstance(j.get("items"), list):
            continue
        items = j["items"]
        if not all(isinstance(i, dict) and i.get("kind") for i in items):
            continue
        sm = [i for i in items if i["kind"] == "static_mesh"]
        buildable = [i for i in sm if i.get("mesh")]
        skipped = [i for i in sm if not i.get("mesh")]
        other_cls = Counter(i.get("cls", "?") for i in items if i["kind"] == "other")
        vol_cls = Counter(i.get("cls", "?") for i in items if i["kind"] == "volume")
        light_cls = Counter(i.get("cls", "?") for i in items if i["kind"] == "light")
        extra[j["map"]] = {
            "buildable": len(buildable),
            "skipped_nomesh": len(skipped),
            "skipped_ism": sum(1 for i in skipped if i.get("source") == "ism"),
            "other_cls": other_cls, "vol_cls": vol_cls, "light_cls": light_cls,
        }

    rsub = args.rebuild_subdir
    if not rsub:
        if glob.glob(os.path.join(wd, "rebuild_orig", "*.json")):
            rsub = "rebuild_orig"
        elif glob.glob(os.path.join(wd, "rebuild_real", "*.json")):
            rsub = "rebuild_real"
        else:
            rsub = "rebuild"
    res = {}
    for f in glob.glob(os.path.join(wd, rsub, "*.json")):
        try:
            r = json.loads(Path(f).read_text(encoding="utf-8-sig"))
            res[r["map"]] = r
        except (OSError, ValueError, KeyError, TypeError):
            pass
    print("rebuild results dir: %s (%d)" % (rsub, len(res)))

    rebuilt_files = {}
    if os.path.isdir(rebuilt_root):
        for root, dirs, files in os.walk(rebuilt_root):
            for fn in files:
                if fn.lower().endswith(".umap"):
                    rebuilt_files[os.path.relpath(os.path.join(root, fn), rebuilt_root).replace("\\", "/")[:-5]] = os.path.join(root, fn)
    print("rebuilt dir: %s (%d .umap)" % (rebuilt_root, len(rebuilt_files)))

    cols = ["map", "category", "status", "fidelity", "export_ok", "exports", "actors_src", "static_mesh_buildable",
            "static_mesh_nonmesh_skipped", "ism_instances_src", "lights_src", "volumes_src", "others_src",
            "unique_meshes", "rebuilt_sm", "rebuilt_sm_engine", "rebuilt_sm_orig", "rebuilt_sm_placeholder", "rebuilt_sm_remap",
            "rebuilt_lights", "props_set", "props_fail", "mat_override", "mat_default", "mat_load_fail", "mat_overflow", "mat_set_fail",
            "nav_bounds", "saved", "rebuild_s", "umap_bytes_rebuilt",
            "lights_by_class", "other_top", "gaps"]
    rows = []
    summary = Counter()
    for rel in sorted(exp):
        e = exp[rel]
        x = extra.get(rel, {})
        r = res.get(rel)
        b = x.get("buildable")
        lights = count(e.get("lights"))
        umap_path = rebuilt_files.get(rel)
        umap_size = os.path.getsize(umap_path) if umap_path and os.path.isfile(umap_path) else None
        gaps = []
        if r is None:
            status = "exported_only"
            fidelity = "F0 缺少有效重建记录"
            gaps.append("缺少有效重建记录")
        else:
            if r.get("ok") is not True:
                gaps.append("未确认重建成功（ok 非 true）")
            if r.get("saved") is not True:
                gaps.append("未确认保存（saved 非 true）")
            if umap_size is None:
                gaps.append("缺少对应 .umap")
            elif not umap_size:
                gaps.append(".umap 为空")
            status = "rebuild_failed" if gaps else "rebuilt"
            fidelity = "F0 重建失败或产物未确认"
        if status == "rebuilt":
            orig, remap, engine, placeholder = (count(r.get(k)) for k in ("sm_orig", "sm_remap", "sm_engine", "sm_placeholder"))
            mo, md = count(r.get("mat_from_override")), count(r.get("mat_from_default"))
            if orig or remap:
                fidelity = "F4 真实网格+材质槽记录" if mo or md else "F3 真实网格"
                if placeholder:
                    fidelity += "（含占位 %d）" % placeholder
            elif engine or placeholder or b:
                fidelity = "F2 引擎/占位几何" + (" + 材质" if mo or md else "")
            elif lights or count(e.get("others")):
                fidelity = "F1 实体骨架（无静态几何：灯光/玩法 actor 元数据）"
            else:
                fidelity = "F1 空图骨架" if b == lights == 0 else "F1 缺少源统计"
            if orig:
                gaps.append("原 cooked StaticMesh %d 个（原 LOD/材质槽）" % orig)
            if remap:
                gaps.append("glTF 回退网格 %d 个" % remap)
            if engine:
                gaps.append("引擎 BasicShapes %d 个" % engine)
            if placeholder:
                gaps.append("%d 个 /Game mesh 原资产缺失→Cube 占位" % placeholder)
            if mo is None or md is None:
                gaps.append("材质槽统计不全")
            elif mo or md:
                gaps.append("材质槽 set %d（override %d + default %d）" % (mo + md, mo, md))
            else:
                gaps.append("未接材质")
            for field in ("load_fail", "overflow", "set_fail"):
                failures = count(r.get("mat_" + field))
                if failures != 0:
                    gaps.append("材质槽 %s %s" % (field, failures if failures is not None else "未知"))
            if x.get("skipped_nomesh", 0) > 0:
                gaps.append("源数据 %d 个实例无本地 mesh 引用" % x["skipped_nomesh"])
            if x.get("other_cls"):
                top = ", ".join("%s×%d" % kv for kv in x["other_cls"].most_common(6))
                gaps.append("源 other actor: " + top)
            if count(e.get("volumes")):
                gaps.append("源 volume（%s）" % ", ".join("%s×%d" % kv for kv in x.get("vol_cls", Counter()).most_common(4)))
            gaps.append("本表不验证导航持久化、寻路、流送或玩法")
        rows.append({
            "map": rel, "category": e.get("category"), "status": status, "fidelity": fidelity,
            "export_ok": e.get("parse_ok"), "exports": e.get("actors"), "actors_src": e.get("actors"),
            "static_mesh_buildable": b if b is not None else "", "static_mesh_nonmesh_skipped": x.get("skipped_nomesh", ""),
            "ism_instances_src": e.get("ism_instances"), "lights_src": lights if lights is not None else "", "volumes_src": e.get("volumes"),
            "others_src": e.get("others"), "unique_meshes": e.get("unique_meshes"),
            "rebuilt_sm": (r or {}).get("sm_total_spawned", ""),
            "rebuilt_sm_engine": (r or {}).get("sm_engine", ""),
            "rebuilt_sm_orig": (r or {}).get("sm_orig", ""),
            "rebuilt_sm_placeholder": (r or {}).get("sm_placeholder", ""),
            "rebuilt_sm_remap": (r or {}).get("sm_remap", ""),
            "rebuilt_lights": (r or {}).get("light_spawned", ""),
            "props_set": (r or {}).get("prop_set", ""), "props_fail": (r or {}).get("prop_fail", ""),
            "mat_override": (r or {}).get("mat_from_override", ""), "mat_default": (r or {}).get("mat_from_default", ""),
            "mat_load_fail": (r or {}).get("mat_load_fail", ""), "mat_overflow": (r or {}).get("mat_overflow", ""),
            "mat_set_fail": (r or {}).get("mat_set_fail", ""),
            "nav_bounds": (r or {}).get("nav_bounds_spawned", ""),
            "saved": (r or {}).get("saved", ""),
            "rebuild_s": (r or {}).get("elapsed_s", ""),
            "umap_bytes_rebuilt": umap_size if umap_size is not None else "",
            "lights_by_class": ", ".join("%s×%d" % kv for kv in x.get("light_cls", {}).most_common()) if x.get("light_cls") else "",
            "other_top": ", ".join("%s×%d" % kv for kv in x.get("other_cls", {}).most_common(5)) if x.get("other_cls") else "",
            "gaps": "；".join(gaps),
        })
        summary[status] += 1
        summary["fidelity:" + fidelity.split(" ")[0]] += 1

    out = args.out or os.path.join(wd, "coverage.tsv")
    with open(out, "w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=cols, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    summ = {"generated": time.strftime("%Y-%m-%d %H:%M:%S"), "maps": len(rows), "status": {k: v for k, v in summary.items() if not k.startswith("fidelity:")},
            "fidelity": {k[9:]: v for k, v in summary.items() if k.startswith("fidelity:")}}
    summ["rebuild_results_dir"] = rsub
    with open(os.path.join(wd, "coverage_summary.json"), "w", encoding="utf-8") as f:
        json.dump(summ, f, ensure_ascii=False, indent=1)
    print("coverage -> %s rows=%d" % (out, len(rows)))
    print(json.dumps(summ, ensure_ascii=False))
    # category x status matrix
    mat = Counter((r["category"], r["status"]) for r in rows)
    for k, v in sorted(mat.items()):
        print("  %-12s %-16s %d" % (k[0], k[1], v))


if __name__ == "__main__":
    main()
