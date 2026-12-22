#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""bad_assets_triage.py -- 对 resave 全量后的 3,132 个坏资产做分类判断 (round 39).

数据: manifests/ue_resave*.tsv (合并, 取 best status) + resave_list.tsv (cls) + inventory_repak.tsv
输出: <work>/bad_assets_triage.tsv
      列: asset, cls, reason, verdict, action, cluster, status, note
verdict: 可救 / 待定 / 放弃
用法: python tools/assets/bad_assets_triage.py [--work <assets_work>]
"""
import argparse
import csv
import glob
import os
from collections import Counter

import _paths

BP_FAMILY = {"Blueprint", "WidgetBlueprint", "AnimBlueprint", "Function", "ControlRigBlueprint"}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work", default="")
    args = ap.parse_args()
    W = os.path.abspath(args.work) if args.work else _paths.assets_work()
    MAN = os.path.join(W, "manifests")

    # ---- merge all resave manifests (best status wins; saved/cooked_restored > others) ----
    done = {}
    for f in sorted(glob.glob(os.path.join(MAN, "ue_resave*.tsv"))):
        for r in csv.DictReader(open(f, encoding="utf-8", errors="ignore"), delimiter="\t"):
            k = r.get("game_path")
            s = r.get("status")
            if not k or not s:
                continue
            prev = done.get(k)
            if prev is None or s in ("saved", "cooked_restored") or prev[0] not in ("saved", "cooked_restored"):
                done[k] = (s, r.get("note", ""), r.get("cls", ""))

    cls_of = {}
    for r in csv.DictReader(open(os.path.join(W, "resave_list.tsv"), encoding="utf-8"), delimiter="\t"):
        cls_of[r["game_path"]] = r.get("cls", "")
    inv = {}
    for r in csv.DictReader(open(os.path.join(W, "inventory_repak.tsv"), encoding="utf-8"), delimiter="\t"):
        inv["/Game/" + r["relpath"][:-7]] = r["cls"]

    def C(k):
        return cls_of.get(k) or inv.get(k) or "?"

    bad = {k: v for k, v in done.items() if v[0] not in ("saved", "cooked_restored")}
    print("merged=%d bad=%d" % (len(done), len(bad)))

    rows = []
    for k, (status, note, _c) in bad.items():
        cls = C(k)
        n = (note or "").strip()
        cluster = verdict = reason = action = ""
        if status == "load_none":
            if cls in BP_FAMILY:
                cluster = "bp_load_none"
                verdict = "放弃"
                reason = "load_none: load_asset->None (cooked BP/UMG 生成类在本工程不可 load)"
                action = "不重试; 保留 cooked 原包(游戏侧可加载)+structure JSON; 行为用 bp-a/bp-b C++ 重写; 不计入可编辑化"
            else:
                cluster = "misc_load_none"
                verdict = "待定"
                reason = "load_none: load_asset->None (非 BP 类; 疑缺依赖/自定义类)"
                action = "逐个单独 load 复核 import 依赖; 体量小(7) 不影响主体"
        elif status == "crash":
            if cls in BP_FAMILY:
                cluster = "bp_crash"
                verdict = "放弃"
                reason = "crash: died while load_asset (BP/UMG load 链; 前证 PBArmorComponent Serial size mismatch Got 2256 Expected 2260)"
                action = "同 bp_load_none: 不重试; 保留 cooked + structure JSON; 行为由 bp-a/bp-b C++ 重写"
            elif cls in ("AnimSequence", "AnimMontage"):
                cluster = "anim_assert"
                verdict = "放弃"
                reason = "crash: died while load_asset (AnimSequence/AnimMontage; 前证 Assertion failed AnimSequence.cpp:2560 RawAnimationData vs TrackToSkeletonMapTable/AnimationTrackNames - cook 剥离编辑期数据)"
                action = "不重存; 用 .psa 导出(708 AnimSequence)+anim_montage_refs.tsv; 要从 psa 重建可编辑动画需另立项"
            elif cls in ("SoundCue", "PBSoundNodeVoice"):
                cluster = "soundcue_pblayout"
                verdict = "可救"
                reason = "crash: died while load_asset (SoundCue 含 PBSoundNodeVoice; 前证 PBSoundNodeVoice Serial size mismatch: Got 57, Expected 59)"
                action = "候选修复: PBGenerated.h 的 UPBSoundNodeVoice 现为空 UObject; export(59B) 有 ChildNodes tag 而消费 57B -> 疑父类应为 USoundNode/缺字段; 改 PB 原生类+重编后重跑这 289 个; 未验证"
            elif cls == "NiagaraSystem" or cls.startswith("NiagaraDataInterface"):
                cluster = "niagara"
                verdict = "待定"
                reason = "crash: died while load_asset (NiagaraSystem/NiagaraDI; 前证 Niagara EXCEPTION_ACCESS_VIOLATION INiagaraParameterDefinitionsSubscriber::SynchronizeWithParameterDefinitions)"
                action = "在带 Niagara 的完整 Editor/游戏内验证; commandlet 环境崩; 暂不重存; structure JSON 已有"
            elif cls == "StaticMesh":
                cluster = "sm_oom"
                verdict = "可救"
                reason = "crash: crashed on load during resave under memory pressure (FreeMB ~400) - OOM 假 crash"
                action = "无需重存: cooked 原包 load 正常(mesh_slot_materials.tsv 1793 mesh 全 OK, 此 mesh 3 slots/4 LOD); 保持 cooked (SM resave 会 PostLoad 崩)"
            else:
                cluster = "misc_crash"
                verdict = "待定"
                reason = "crash: died while load_asset (cls=%s)" % cls
                action = "逐个单独 load 复核; 体量小"
        elif status == "crash_deterministic":
            # 用 note 原文细分类 (note 是 round33/34 复测后写的确定性原因)
            if "PBSoundNodeVoice" in n:
                cluster = "soundcue_pblayout"
                verdict = "可救"
                reason = "crash_deterministic: " + n
                action = "候选修复: 补 PB 原生类布局 (UPBSoundNodeVoice 空 UObject / 疑父类 USoundNode), 重编后重跑; 未验证"
            elif "AnimSequence.cpp:2560" in n or "AnimSequence.cpp" in n:
                cluster = "anim_assert"
                verdict = "放弃"
                reason = "crash_deterministic: " + n
                action = "不重存; 用 .psa + anim_montage_refs.tsv"
            elif "Niagara" in n:
                cluster = "niagara_datatable" if cls in ("DataTable", "CompositeDataTable", "PBDataTable") else "niagara"
                verdict = "待定"
                reason = "crash_deterministic: " + n
                action = "Niagara 模块问题: 在完整 Editor/游戏内验证; 暂不重存"
            elif "ParticleSystem" in n:
                cluster = "particle"
                verdict = "待定"
                reason = "crash_deterministic: " + n
                action = "ParticleSystem 类 load 崩(round31 复现); 暂不重存; structure JSON 已有; 需完整 Editor 验证"
            elif "AsyncLoading.cpp:7963" in n or "Seeked past end" in n:
                cluster = "vt_texture"
                verdict = "放弃"
                reason = "crash_deterministic: " + n
                action = "源 pak 即坏(uexp 截断/streamed-VT 类); PNG 已有(texture.tsv ok); 不重存"
            elif "PBDataTable" in n:
                cluster = "niagara_datatable"
                verdict = "待定"
                reason = "crash_deterministic: " + n
                action = "PBDataTable load 崩(LinkerLoad serial size mismatch, PB 原生布局); 在完整 Editor 验证; 暂不重存"
            else:
                cluster = "misc_cdet"
                verdict = "待定"
                reason = "crash_deterministic: " + n
                action = "逐个复核"
        elif status == "save_false":
            cluster = "map_build_data"
            verdict = "待定"
            reason = "save_false: save_loaded_asset + save_asset(path) 均 False (MapBuildDataRegistry 地图光照构建数据)"
            action = "非标准可编辑资产: 由地图重建重新生成(levels Pass O 已产新地图); 可试 save_packages/MapBuildData 重建; 非可编辑化目标"
        else:
            cluster = "other"
            verdict = "待定"
            reason = status + ": " + n
            action = "未分类"

        full_reason = reason
        if status == "crash_deterministic":
            pass  # note 原文即证据
        elif n:
            full_reason = reason + " | manifest note: " + n
        rows.append({"asset": k, "cls": cls, "reason": full_reason, "verdict": verdict, "action": action,
                     "cluster": cluster, "status": status, "note": n})

    rows.sort(key=lambda r: (r["cluster"], r["asset"]))
    dst = os.path.join(W, "bad_assets_triage.tsv")
    with open(dst, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["asset", "cls", "reason", "verdict", "action", "cluster", "status", "note"],
                           delimiter="\t", extrasaction="ignore")
        w.writeheader()
        w.writerows(rows)

    print("wrote", dst, len(rows))
    by_cluster = Counter(r["cluster"] for r in rows)
    print("\n%-20s %5s %-6s %s" % ("cluster", "n", "verdict", "classes"))
    for c, n in by_cluster.most_common():
        v = Counter(r["verdict"] for r in rows if r["cluster"] == c).most_common(1)[0][0]
        cc = Counter(r["cls"] for r in rows if r["cluster"] == c).most_common(5)
        print("%-20s %5d %-6s %s" % (c, n, v, cc))
    print("\nverdict:", Counter(r["verdict"] for r in rows).most_common())


if __name__ == "__main__":
    main()
