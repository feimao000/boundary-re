#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_resave_list.py -- 从 inventory_repak.tsv 生成 UE resave 清单 (resave_list.tsv).

列: game_path, cls, category
category: native(引擎原生类) / pb(自定义 PB 类) / bp(Blueprint/WidgetBlueprint 等) / other
顺序: native → other → pb → bp (先保证大部分可重存)。
"""
import csv
import os
import sys
import argparse

import _paths

ap = argparse.ArgumentParser()
ap.add_argument("work", nargs="?", default="")
ap.add_argument("--category", default="all", help="all | native | pb | bp | skip | other  (非 all 时输出 resave_list_<cat>.tsv)")
ARGS = ap.parse_args()
WORK = _paths.assets_work(ARGS.work)

NATIVE = set("""
Texture2D LightMapTexture2D TextureCube VolumeTexture TextureRenderTarget2D TextureRenderTargetCube MediaTexture TextureLightProfile
SkeletalMesh Skeleton PhysicsAsset SkeletalMeshSocket SkeletalMeshLODSettings
BlendSpace BlendSpace1D AnimBoneCompressionSettings AnimCurveCompressionCodec_CompressedRichCurve
Material MaterialInstanceConstant MaterialFunction MaterialParameterCollection
SoundWave SoundCue SoundClass SoundMix SoundAttenuation SoundSubmix SoundConcurrency SoundNodeWavePlayer
CurveFloat CurveVector CurveLinearColor CurveLinearColorAtlas
ParticleSystem DataTable CompositeDataTable StringTable Font FontFace
UserDefinedEnum UserDefinedStruct PhysicalMaterial SubsurfaceProfile
LevelSequence BehaviorTree BlackboardData NiagaraScript NiagaraEmitter VectorFieldStatic
PaperTerrainMaterial LandscapeLayerInfoObject CameraAnim ForceFeedbackEffect
VectorFieldStatic Actor CineCameraActor CameraActor LevelSequenceActor
""".split())
BP = {"Blueprint", "WidgetBlueprint", "AnimBlueprint", "ControlRigBlueprint"}
# AnimSequence / AnimMontage: 编辑器 load 会触发 AnimSequence.cpp:2560 断言; ParticleSystem(部分) load 崩 (实测 4 个)
#   (RawAnimationData.Num() == TrackToSkeletonMapTable.Num() == AnimationTrackNames.Num() 失败;
#    cooked 的编辑器数据被剥离 → 无法在编辑器里重存) → 放最后, 单独记录 (其交付物是 .psa)
SKIP = {"Function", "PBSMState_EventEnd", "WidgetTree", "SimpleConstructionScript", "StaticMeshComponent",
        "AnimSequence", "AnimMontage", "ParticleSystem",
        "StaticMesh", "SoundCue"}  # SoundCue: Sounds/Voice/Commander/* 的 SoundCue 用 PBSoundNodeVoice → serial size 57 vs 59 崩 (PB 原生类布局差); 跳过类. StaticMesh: resave 后重载在 UStaticMesh::PostLoad 崩 (GetRenderData null) → 不能 resave; 保留 cooked


def main():
    rows = list(csv.DictReader(open(os.path.join(WORK, "inventory_repak.tsv"), encoding="utf-8"), delimiter="\t"))
    out = []
    for r in rows:
        cls = r["cls"]
        gp = "/Game/" + r["relpath"][:-7]
        if cls in SKIP:
            cat = "skip"
        elif cls in BP:
            cat = "bp"
        elif cls.startswith("PB") or cls in ("GESEventStructMapping",):
            cat = "pb"
        elif cls in NATIVE:
            cat = "native"
        else:
            cat = "other"
        out.append(({"native": 0, "other": 1, "pb": 2, "bp": 3, "skip": 4}[cat], gp, cls, cat))
    out.sort(key=lambda x: (x[0], x[1]))
    if ARGS.category != "all":
        out = [x for x in out if x[3] == ARGS.category]
        dst = os.path.join(WORK, "resave_list_%s.tsv" % ARGS.category)
    else:
        dst = os.path.join(WORK, "resave_list.tsv")
    with open(dst, "w", encoding="utf-8", newline="") as f:
        f.write("game_path\tcls\tcategory\n")
        for _, gp, cls, cat in out:
            f.write("%s\t%s\t%s\n" % (gp, cls, cat))
    from collections import Counter
    c = Counter(x[3] for x in out)
    print("resave_list rows=%d %s -> %s" % (len(out), dict(c), dst))


if __name__ == "__main__":
    main()

