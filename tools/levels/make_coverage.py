#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_coverage.py -- merge export_index.tsv + rebuild/<map>.json into RE/out/levels_work/coverage.tsv.

coverage.tsv is the single per-map ledger (92 rows):
  map / category / status / fidelity / export stats / rebuild stats / gaps / notes
"""
import argparse, glob, json, os, sys, time
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work-dir", required=True)
    ap.add_argument("--maps-root", default="")
    ap.add_argument("--ue-project", default="", help="UE project dir (default: $PB_UE_PROJECT or <repo>/../UEProjects/ProjectBoundary)")
    ap.add_argument("--rebuilt-dir", default="", help="rebuilt .umap dir (default: <ue-project>/Content/Maps/LevelsRebuilt)")
    ap.add_argument("--rebuild-subdir", default="", help="rebuild result subdir (default: rebuild_real if non-empty, else rebuild)")
    ap.add_argument("--out", default="", help="coverage output (default <work-dir>/coverage.tsv)")
    args = ap.parse_args()
    wd = os.path.abspath(args.work_dir)
    repo = os.path.abspath(os.path.join(HERE, "..", ".."))
    ue_project = args.ue_project or os.environ.get("PB_UE_PROJECT") or os.environ.get("UE_PROJECT") or ""
    if not ue_project:
        for cand in (os.path.join(repo, "..", "UEProjects", "ProjectBoundary"),
                     os.path.join(repo, "..", "..", "..", "..", "..", "UEProjects", "ProjectBoundary")):
            if os.path.isdir(cand):
                ue_project = cand
                break
        if not ue_project:
            ue_project = os.path.join(repo, "..", "UEProjects", "ProjectBoundary")
    rebuilt_root = os.path.abspath(args.rebuilt_dir or os.path.join(ue_project, "Content", "Maps", "LevelsRebuilt"))

    exp = {}
    for line in open(os.path.join(wd, "export_index.tsv"), encoding="utf-8"):
        p = line.rstrip("\n").split("\t")
        if p[0] == "map":
            cols = p; continue
        d = dict(zip(cols, p))
        exp[d["map"]] = d

    # extra per-map facts from export JSON
    extra = {}
    for f in glob.glob(os.path.join(wd, "export", "*.json")):
        try:
            j = json.load(open(f, encoding="utf-8"))
        except Exception:
            continue
        items = j["items"]
        sm = [i for i in items if i["kind"] == "static_mesh"]
        buildable = [i for i in sm if i.get("mesh")]
        skipped = [i for i in sm if not i.get("mesh")]
        other_cls = Counter(i["cls"] for i in items if i["kind"] == "other")
        vol_cls = Counter(i["cls"] for i in items if i["kind"] == "volume")
        light_cls = Counter(i["cls"] for i in items if i["kind"] == "light")
        extra[j["map"]] = {
            "buildable": len(buildable),
            "skipped_nomesh": len(skipped),
            "skipped_ism": sum(1 for i in skipped if i.get("source") == "ism"),
            "other_cls": other_cls, "vol_cls": vol_cls, "light_cls": light_cls,
            "meshes": j["mesh_histogram"], "bounds": j.get("bounds"),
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
            r = json.load(open(f, encoding="utf-8"))
            res[r["map"]] = r
        except Exception:
            pass
    print("rebuild results dir: %s (%d)" % (rsub, len(res)))

    rebuilt_files = {}
    if os.path.isdir(rebuilt_root):
        for root, dirs, files in os.walk(rebuilt_root):
            for fn in files:
                if fn.endswith(".umap"):
                    rebuilt_files[os.path.relpath(os.path.join(root, fn), rebuilt_root).replace("\\", "/")[:-5]] = os.path.join(root, fn)
    print("rebuilt dir: %s (%d .umap)" % (rebuilt_root, len(rebuilt_files)))

    cols = ["map", "category", "status", "fidelity", "export_ok", "exports", "actors_src", "static_mesh_buildable",
            "static_mesh_nonmesh_skipped", "ism_instances_src", "lights_src", "volumes_src", "others_src",
            "unique_meshes", "rebuilt_sm", "rebuilt_sm_engine", "rebuilt_sm_orig", "rebuilt_sm_placeholder", "rebuilt_sm_remap",
            "rebuilt_lights", "props_set", "props_fail", "mat_override", "mat_default", "mat_load_fail", "mat_overflow",
            "nav_bounds", "saved", "rebuild_s", "umap_bytes_rebuilt",
            "lights_by_class", "other_top", "gaps"]
    rows = []
    summary = Counter()
    for rel in sorted(exp):
        e = exp[rel]
        x = extra.get(rel, {})
        r = res.get(rel)
        b = x.get("buildable", 0)
        lights = int(e.get("lights") or 0)
        if r is None:
            status = "exported_only"
            fidelity = "F0 未重建（仅导出）"
        elif r.get("ok"):
            status = "rebuilt"
            orig = int(r.get("sm_orig", 0) or 0) + int(r.get("sm_remap", 0) or 0)
            mats_set = int(r.get("mat_from_override", 0) or 0) + int(r.get("mat_from_default", 0) or 0)
            if orig > 0:
                f = "F4 原 cooked 网格+材质槽重连" if mats_set > 0 else "F3 真实网格（未接材质）"
                if int(r.get("sm_placeholder", 0) or 0) > 0:
                    f += "（含占位 %d）" % int(r.get("sm_placeholder", 0) or 0)
                fidelity = f
            elif int(r.get("sm_engine", 0) or 0) > 0 or b > 0:
                fidelity = "F2 引擎/占位几何 + 原始灯光" + (" + 材质" if mats_set > 0 else "")
            elif lights > 0 or int(e.get("others") or 0) > 0:
                fidelity = "F1 实体骨架（无静态几何：灯光/玩法 actor 元数据）"
            else:
                fidelity = "F1 空图骨架（原图无几何/灯光）"
        else:
            status = "rebuild_failed"
            fidelity = "F0 重建失败"
        umap_path = rebuilt_files.get(rel)
        gaps = []
        if status != "rebuilt":
            gaps.append("尚未重建")
        else:
            mo = int(r.get("mat_from_override", 0) or 0); md = int(r.get("mat_from_default", 0) or 0)
            if r.get("sm_orig", 0) > 0:
                gaps.append("原 cooked StaticMesh %d 个（原 LOD/材质槽）" % r.get("sm_orig", 0))
            if r.get("sm_remap", 0) > 0:
                gaps.append("glTF 回退网格 %d 个" % r.get("sm_remap", 0))
            if r.get("sm_engine", 0) > 0:
                gaps.append("引擎 BasicShapes %d 个" % r.get("sm_engine", 0))
            if r.get("sm_placeholder", 0) > 0:
                gaps.append("%d 个 /Game mesh 原资产缺失→Cube 占位" % r.get("sm_placeholder", 0))
            if mo or md:
                gaps.append("材质槽 set %d（override %d + default %d；load_fail %d、overflow %d）" % (mo + md, mo, md, int(r.get("mat_load_fail", 0) or 0), int(r.get("mat_overflow", 0) or 0)))
            else:
                gaps.append("未接材质")
            if x.get("skipped_nomesh", 0) > 0:
                gaps.append("BP/ISM 实例 %d 个无本地 mesh 引用（模板继承，未展开）" % x.get("skipped_nomesh", 0))
            if x.get("other_cls"):
                top = ", ".join("%s×%d" % kv for kv in x["other_cls"].most_common(6))
                gaps.append("未重建 other actor: " + top)
            if int(e.get("volumes") or 0) > 0:
                gaps.append("volume 仅记录未重建（%s）" % ", ".join("%s×%d" % kv for kv in x["vol_cls"].most_common(4)))
            gaps.append("反射捕获/Decal/PostProcess/BlockingVolume/SkeletalMesh/Niagara 等未建；导航仅 NavMeshBoundsVolume（WH 已验证 RecastNavMesh 持久化，其余未 build）；无流送/子关卡合并；无玩法逻辑")
        rows.append({
            "map": rel, "category": e.get("category"), "status": status, "fidelity": fidelity,
            "export_ok": e.get("parse_ok"), "exports": e.get("actors"), "actors_src": e.get("actors"),
            "static_mesh_buildable": b, "static_mesh_nonmesh_skipped": x.get("skipped_nomesh", 0),
            "ism_instances_src": e.get("ism_instances"), "lights_src": lights, "volumes_src": e.get("volumes"),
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
            "nav_bounds": (r or {}).get("nav_bounds_spawned", ""),
            "saved": (r or {}).get("saved", ""),
            "rebuild_s": (r or {}).get("elapsed_s", ""),
            "umap_bytes_rebuilt": os.path.getsize(umap_path) if umap_path and os.path.exists(umap_path) else "",
            "lights_by_class": ", ".join("%s×%d" % kv for kv in x.get("light_cls", {}).most_common()) if x.get("light_cls") else "",
            "other_top": ", ".join("%s×%d" % kv for kv in x.get("other_cls", {}).most_common(5)) if x.get("other_cls") else "",
            "gaps": "；".join(gaps),
        })
        summary[status] += 1
        summary["fidelity:" + fidelity.split(" ")[0]] += 1

    out = args.out or os.path.join(wd, "coverage.tsv")
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("\t".join(cols) + "\n")
        for r in rows:
            f.write("\t".join(str(r.get(c, "")) for c in cols) + "\n")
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
