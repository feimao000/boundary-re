# assets 覆盖与坏资产分类总览（task-12，round 39 / 2026-12-22）

数据：`RE/out/assets_work/manifests/ue_resave*.tsv`（合并取 best status）+ `resave_list.tsv` + `inventory_repak.tsv`
产物：`RE/out/assets_work/bad_assets_triage.tsv`（**3,132 行**：`asset, cls, reason, verdict, action, cluster, status, note`）
脚本：`tools/assets/bad_assets_triage.py`（可复现）。

## 1. 总账（resave 全量，30,620 个包）

| 项 | 数 | 占比 |
|---|---:|---:|
| attempted | 30,620 / 30,620 | 100% |
| **good = saved + cooked_restored** | **27,488** | **89.8%** |
| ├ saved（编辑器格式可编辑） | 26,494 | 86.5% |
| └ cooked_restored（StaticMesh 恢复 cooked 原包） | 994 | 3.2% |
| **bad（本轮 triage 对象）** | **3,132** | **10.2%** |
| ├ crash | 1,298 | |
| ├ load_none | 1,767 | |
| ├ save_false | 45 | |
| └ crash_deterministic | 22 | |

> 剔除 **BP/UMG 族 2,303 个**（编辑器 load 不了、行为已用 bp-a/bp-b C++ 重写覆盖）后：good = 27,488 / 28,317 = **97.1%**。

## 2. 坏资产 12 簇 → 判断（verdict: 放弃 2,729 / 可救 290 / 待定 113）

| cluster | n | 类 | verdict | 根因 / 证据（manifest 原文） | action |
|---|---:|---|---|---|---|
| `bp_load_none` | 1,762 | Blueprint 985, WidgetBlueprint 602, Function 119, AnimBlueprint 54, ControlRigBlueprint 2 | 放弃 | `load_none`：`load_asset->None`（cooked BP/UMG 生成类在本工程 load 不了） | 不重试；保留 cooked + structure JSON；行为由 bp-a/bp-b C++ 重写覆盖；不计入可编辑化 |
| `bp_crash` | 541 | Blueprint 411, WidgetBlueprint 118, AnimBlueprint 12 | 放弃 | `crash: died while load_asset`；前证 `PBArmorComponent ... Serial size mismatch: Got 2256, Expected 2260`（BP load 链） | 同上 |
| `anim_assert` | 425 | AnimSequence 399, AnimMontage 26 | 放弃 | `Assertion failed: AnimSequence.cpp:2560 (RawAnimationData vs TrackToSkeletonMapTable/AnimationTrackNames)` — cook 剥离编辑期数据 | 用 `.psa`（708 AnimSequence）+ `anim_montage_refs.tsv`；不从 uasset 重存 |
| **`soundcue_pblayout`** | **289** | SoundCue 288, PBSoundNodeVoice 1 | **可救** | `PBSoundNodeVoice ...:PBSoundNodeVoice_0: Serial size mismatch: Got 57, Expected 59` | **见 §3：`UPBSoundNodeVoice` 父类写错（UObject→USoundNode），一行修复** |
| `niagara` | 52 | NiagaraSystem 48, NiagaraDataInterface 4 | 待定 | `Niagara EXCEPTION_ACCESS_VIOLATION INiagaraParameterDefinitionsSubscriber::SynchronizeWithParameterDefinitions` / NiagaraSystem load 崩 | 在完整 Editor / 游戏内验证；commandlet 环境崩；暂不重存 |
| `map_build_data` | 45 | MapBuildDataRegistry 45 | 待定 | `save_false`：`save_loaded_asset` + `save_asset(path)` 均 False（地图光照构建数据） | 非标准可编辑资产；地图重建会重新生成；可试 save_packages 重建；非目标 |
| `niagara_datatable` | 4 | DataTable 2, PBDataTable 1, CompositeDataTable 1 | 待定 | `EXCEPTION_ACCESS_VIOLATION in Niagara ...SynchronizeWithParameterDefinitions`（DT_WeaponConfig*）/ PBDataTable LinkerLoad 崩 | 同 Niagara：完整 Editor 验证 |
| `particle` | 4 | ParticleSystem 4 | 待定 | `crashed on load during resave (ParticleSystem; observed twice in round31)` | 暂不重存；structure JSON 已有；完整 Editor 验证 |
| `misc_load_none` | 5 | Texture2D 2, HoudiniPointCache 1, MIC 1, GESEventStructMapping 1 | 待定 | `load_asset->None`（非 BP 类；疑缺依赖） | 逐个单独 load 复核依赖 |
| `misc_crash` | 3 | SlateVectorArtData 2, PBSettingOptionData 1 | 待定 | `crash: died while load_asset` | 逐个单独 load 复核 |
| `sm_oom` | 1 | StaticMesh 1 | **可救** | `crashed on load during resave under memory pressure (FreeMB ~400)` — OOM 假 crash | **无需重存**：cooked 原包 load 正常（`mesh_slot_materials.tsv` 1793 mesh 全 OK，它 3 slots/4 LOD）；保持 cooked（StaticMesh resave 会 PostLoad 崩） |
| `vt_texture` | 1 | Texture2D 1（`RD/Europe_Cloud_Map`） | 放弃 | `Seeked past end of file ...Europe_Cloud_Map.uexp (16777216 / 2800)`（uexp 2094B + ubulk 5.59MB，streamed/VT 类） | 源 pak 即坏；PNG 已有（`texture.tsv` ok）；不重存 |

## 3. 可救类的实证：SoundCue × 289 — `UPBSoundNodeVoice` 父类应为 `USoundNode`

- 证据 1（manifest note，复测原文）：`PBSoundNodeVoice /Game/...:PBSoundNodeVoice_0: Serial size mismatch: Got 57, Expected 59`。
- 证据 2（导出结构）：`export/structure/Sounds/Voice/Commander/CapFlag/V_Cmd_Bomb_Drop.json` 导出 0 = `PBSoundNodeVoice`（size **59**）；其 serial 只有 `ChildNodes`（ArrayProperty，12B）+ `None` 终止 + 6B 尾。
- 证据 3（UE 源码）：`LinkerLoad.cpp:4262` 的 `Got` = 按当前 C++ 类布局读出的字节数（57），`Expected` = 包内 `Export.SerialSize`（59）。
- 证据 4（SDK）：`RE/out/sdk_schema.json` → `UPBSoundNodeVoice: {"base": "USoundNode", "props": []}`。
- 证据 5（引擎源码）：`USoundNode::Serialize()` 在 `Super::Serialize()`（tagged props，45B+None 8B）之后读 `FStripDataFlags`（2B）+ `GraphNode` 指针（4B，editor data 未 strip） = 尾 6B；`USoundNode` 的 `ChildNodes` UPROPERTY 才匹配 export 里的 `ChildNodes` tag。→ 改父类后 45+8+2+4 = **59**，与 Export.SerialSize 一致。
- **修复（1 行）**：`ue/Source/ProjectBoundary/PBGenerated.h:20296`
  `class UPBSoundNodeVoice : public UObject` → `class UPBSoundNodeVoice : public USoundNode`
  （需重编 PB 模块 + 重跑这 289 个 SoundCue；本轮只做了分析定位，**未改共享源/未重编**，留给共享构建空窗做。）
- 修复后重跑命令：`run_resave.ps1 -List <含这 289 行的清单> -Out <out.tsv>`，再按 `ue_resave*.tsv` best-status 重算 `bad_assets_triage.py`。

## 4. 口径 / 边界

- `crash` 行 manifest note 只有统一串 `died while load_asset`（1,297/1,298），**簇级根因**来自 `crash_deterministic` 的复测 note 原文 + round31–34 crash 日志；不是逐行 reason。
- `verdict` 含义：**可救** = 有明确成因/修复路径；**待定** = 需完整 Editor/游戏内验证或非目标；**放弃** = 源数据即坏或路径不可行（BP 族归此）。
- 体量最大的 3 类（BP 2,303 / Anim 425 / SoundCue 289 = 96.3%）都有明确结论；其余 115 个是零散类。
- 相关：`RE/out/team/assets.md` §13；`tools/assets/bad_assets_triage.py`。
