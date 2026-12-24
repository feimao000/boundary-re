# 现状一页纸（2026-12-20 · round 36 后）

> 唯一「当前状态」文档；过程细节见 [`k2/progress.md`](k2/progress.md)，方向见 [`ROADMAP.md`](ROADMAP.md)。
> 数字全部来自实测；主观定位/缺口详见 [`k2/gap-to-opensource.md`](k2/gap-to-opensource.md)。

## 一句话

研究/分析层基本做完；UE4.27 重编译子集可编译、可跑 smoke（**157 个 BP 类**（含 Option 设置簇 46 类）、native 123 个实现、pending 1,624）；资源可编辑化与关卡重建已起步（见下文 round 31）；
6624 ConfirmPage 在 `-lpconfirm` + `FSlateApplication::Create()` 下跑通（commandlet + 真 Slate 对象，**不是 PIE**）。
离「可用的开源版」还差：BP 全量、native 全量、资源可编辑化、关卡重建、组装与可玩验证。**fwk 方向见 `ROADMAP.md`。**

## 第 28 轮基线

下表保留第 28 轮的历史数字。第 35 轮的统计见页首，分轮结果见 [进度记录](k2/progress.md)。[原生函数跟踪表](../tools/native/tracker.tsv) 在第 34 轮记录 119 项已实现；第 35 轮 +4（options Apply*）、第 36 轮 complex batch1 +17（TArray/struct 返回 + 标志 setter）后，跟踪表（2026-12-22 同步）记录 **136 项已实现 / 1,611 项待处理**（ProjectBoundary：132 implemented / 12 boundary / 1,611 pending）。

| 项 | 数字 |
|---|---|
| 函数边界 / 反编译 | 306,465 函数，100% 反编译（703.6 MB，不进仓）|
| 命名回填 | 18,433 个函数带 类::方法 名 |
| C 阶段逐字节 matching | 27,982 |
| SDK | 4,397 类 / 21,335 属性（Dumper-7，本仓不含 SDK 原件）|
| D 阶段 BP 字节码 | 3,652 函数 / 97.9% 解码；466 assets；ProjectBoundary 166 assets / 1,539 函数 |
| pak 解包 | 35,431 文件 / 20.11 GB（12 pak，不进仓）|
| 已重写 BP 类 | **26**（E 阶段 8 SDK 类 + F 阶段 10 stub 类 + 深水区 8 类；PlayerController_BP 46/46 entry）|
| native 占位真实化 | **28**（基线 17 + round24 6 + round25 2 + round26 1 + round27 2；另 `HandleLeaveOptionList` 为 TrySave 的 jmp 别名，共 29 个函数名）|
| smoke | default / `-world` / `-world -pcr` / `-world -lp` 四模式全 0 fail；`-world -lp -lpconfirm` 亦 0 fail（opt-in）|

## 验证基座（怎么跑）

- 按 [UE 工程说明](../ue/README.md) 重新构建 `ProjectBoundaryEditor`，再从仓库根目录运行 `python ue/run_smoke.py --mode lp`。第 35 轮记录的是这一种模式。
- 复验时同时核对本次报告和进程退出码。历史环境曾因 Content 的 malformed-tag 报错出现断言通过、编辑器退出码为 1 的情况。新运行出现非零退出码时，需要查看本次日志确定原因。
- round 28 实测：
  - `-world -lp -lpconfirm` → `slate-create-attempt=1 slate=1 lp-create=1 ... endwarm=1`、
    `round23 confirmflow=1`、`round28 confirm-delegate-bound=1 confirm-callback=1`、`RESULT: 0 fail(s)`；
    日志无 `Assertion failed` / `HasFocusedDescendants` 崩。
  - `default` / `-world` / `-world -pcr` / `-world -lp` → 全 `RESULT: 0 fail(s)`；`-lp`（无 lpconfirm）仍 `slate-create-attempt=0 slate=0`。
- 边界：`-lpconfirm` 是 commandlet + 真 `FSlateApplication` 对象（无 renderer / 无窗口 / 无 `UGameViewportClient`），
  **不是 PIE**；`IsInViewport()==0`、`GetCachedWidget()` 失效是预期；`-AllowCommandletRendering` 仍是禁区。

## 第 28 轮原生函数实现表（29 个函数名 / 28 项实现）

| 函数 | native | 轮次 |
|---|---|---|
| UnBindGameInputComponetKey | 0x15C9C30 | r2 |
| GetCurrentActivateInputDevice | 0x16971D0 | r3 |
| SaveGameData | 0x86AFF0（`ret 0` 空函数）| r5 |
| GetOnDeathWidget | 0x15B0EA0 | r5 |
| PushInGameMenu | 0x172CDF0 | r6 |
| UpdateGameServerJoinability | 0x164CB50 | r7 |
| GetAimingRatio | 0x1562D50 | r8 |
| GetCurrentWeapon | 0x17BA810 | r9 |
| GetAirTightness | 0x17BA400 | r9 |
| GetMaxAirTightness | 0x17BAD50 | r10 |
| GetAirTightnessPercentage | 0x17BA440 | r10 |
| GetWeaponPartMgr | 0x1887B20 | r11 |
| GetPartMesh1P | 0x1797910 | r11 |
| GetPBCharacter | 0xCA5070 | r12 |
| ContinueToPlayCurrentBGMusic | 0x1751040 | r13 |
| PauseCurrentBGMusic | 0x1771F60 | r13 |
| HandleLeaveOptionList | 0x16CDAB0（jmp → TrySave；别名）| r14 |
| IsInCharacterLifeStatus | 0x156B8F0 | r16 |
| TrySave / TryBack / TryReset | 0x16F88E0 / 0x16F8880 / 0x16F88D0 | r24 |
| UpdateMemberIcons | 0x16F9660 | r24 |
| GetWeaponSlotPartMap | 0x15F4260 | r24 |
| GetFloatOption | 0x1697650 | r24 |
| StartKillCamera | 0x15C55E0 | r25 |
| SetNormalNavigationConfig | 0x15C2570 | r25 |
| OnConfirm | 0x1415B7250 | r26 |
| ExitTutorialPopUp / PopUp | 0x1712280 / 0x172A560 | r27（Phase 1 数据面）|

另有新增 helper `UPBOptions::HasAnyChanged`（0x169A980，TrySave 的 gate）。

## 未完成 / 边界（截至 round 28）

`PBRecompNativeExt2.cpp` 仍有 **26 个 TODO(F)**：

- **大/未切**：`CheckNeedToSave`、`ExitRange`、`ReturnPrevious` / `InGameReturnPrevious`、`GetKeysOfInput`、`ResetInputKey`、
  `ResetGameUserSettings`、`SetFloatOption`、`SaveOptions`、`GetScreenPositionFromWorldLocation`、`GetPayload`、
  `SetGameData`、`BackLastFocus`、`SetLayerVisibility`、`StopFlushingKeysWhenLostFocus` 等。
- **PromptManager**：Phase 1（数据面）已做；**Phase 2**（AddWidget → 写 `PBPopUpWidget` 字段 → `K2_RefreshPopUp`）
  与 **Phase 3**（`CloseExitTutorial` / 0x1415AE4B0 / `OnPromptClosed` timer；`bPromptShown` 谁复位未定位）未做。
- **audio backend 缺失**：`UPBSoundManager` 的 `TriggerEvent_*` / `Stop*` / `Clear*` 一组 record-only。
- **`UPBDamageNormalComponent`** 自有 `GetAirTightness` / `GetMaxAirTightness` 占位（无 native 依据）。
- **`GetBoolOption` / `GetEnumOption`** 同族未声明、未做。
- **已知边界**（详见 `k2/progress.md` 各 round）：
  - `UpdateMemberIcons`：recompiled 里无接收者（`GameEffect_BP_C` 未重编）→ 安全 no-op；smoke 用子类验证 dispatch。
  - `OnConfirm`：PC 队列 0x7F8 / HUD 队列 0x310 **无 native producer**（只有 LP 0x2D8 有）；smoke 手工构队验证。
  - `StartKillCamera`：headless 无 Slate 改不到真 `KeyEventRules`；timer 只验 armed（未 tick 到期）。
  - `playerHUD_BP_C` 的 `K2_StartKillCamera`、`NotifyOnConfirmMessageShowUp` 等 BP 接收者未重编。
- **BP 逻辑**：~140 assets / ~3,000 函数未重写。
- **资源 / 关卡 / 组装**：资源可编辑化（模型/材质/动画/UMG 树）未开始；关卡重建未开始；cook/可玩未到。
- **实机验证**：`-lpconfirm` 已把 6624 的 widget 生命周期跑到「构造/Set_Info/回调」；真 PIE / 真 viewport 未做。

## 最近进展（Agent Teams round 24–28）

6 名队员（task-1..6）报告全部整合完毕；每轮都有 UBT exit 0 + 四模式 smoke RESULT 0 fail：

| round | commit | 内容 |
|---|---|---|
| 24 | `3dd88f9` | FName 家族 4 函数（+`HasAnyChanged`）、`GetWeaponSlotPartMap`、`GetFloatOption` |
| 25+26 | `b091ed8` | `StartKillCamera`、`SetNormalNavigationConfig`、`OnConfirm` |
| 27 | `9668098` | `ExitTutorialPopUp` / `PopUp` Phase 1 数据面 |
| 28 | `9f845b4` | `-lpconfirm` + `FSlateApplication::Create()` → 6624 ConfirmPage 跑通 |

**2026-12-19 更新**：仓库整理（docs 重组 round29、PBGenerated 同步、全部改相对路径/环境变量 round30）；
合并社区 PR #1（teacateet：本地逻辑服 TCP 分帧与在线状态隔离修复 —— `metaserver/gate-stream.js` + 8 项 `node --test` 回归，
已在本机复验 8/8 通过；合并 commit `19397e7`）。

## 2026-12-19 · round 31（四线并行：BP×2 / native / 资源 / 关卡）

5 名队员 + lead（task-9..14；`RE/out/team/ASSIGNMENT-2026-12-19.md`、`LEAD-LOG.md`）。已提交：`757d194`（tools）→ `a709eab`（代码）；UBT exit 0、`-world -lp` smoke **RESULT 0 fail**。

| 线 | 进展（实测） |
|---|---|
| native | 26 TODO(F)+3 TODO(E) 全清；`PBRecompNativeOptions.cpp`（GetBool/GetEnum/SetBool/SetEnum/SetFloat 的 FName→字段链）；round30 断言全 1；`tracker.tsv` 8,257 语义候选（PB 1,755：implemented 41 / boundary 10 / pending 1,704）；`tools/native/` |
| BP · bp-a | 17 个 GameMode 家族类（`PBCoreRecompGameModes.*`：GameMode_BP / Rush / NavalBoardingRush / Barrage / Purge / HighNoon / Jousting / GoldenGun / GoldenGunRush / SpecOps / Capture / Voxel / Developer / Test / Rush_PVE_*），10 条断言全 1 |
| BP · bp-b | **31 个 UI 类**（`PBUIRecomp*`，batch1–5：Flag 消息族 / TitleScreen / SinglePlayerSettle / MVP* / Squad* / LoadingMap / Widget_* / WIPMark_* / CharacterDescriptionItem / SquadMemberInfo / PersonalGameData / TopTeamScore …），26 行行为断言全过（batch5 commit `8b4a9b6`）|
| 资源可编辑化 | 发现 handoff 双重问题（53B 记录头 + 路径↔内容错配）→ repak 重解官方 11 个 pak 作唯一真源（74,785 文件/28.11GB、30,620 uasset）；开放格式导出 21,701 ok（StaticMesh 1,793 / Texture 12,131 / SkeletalMesh 240 / AnimSequence 708 / SoundWave 2,986 / Material 3,843）；结构 JSON 30,600（UMG 树 9,975 节点）；独立工程 `C:\UEProjects\PBAssets` resave 5,807 成功 |
| 关卡重建 | 92/92 `.umap` 解析（15,577 actors / 112,593 mesh items / 1,414 lights）→ **92/92 重建**（Pass1 占位）→ **真网格 remap 92/92**：632/632 glTF 导入（独立工程 `PBLevels`）、15,602 StaticMeshActor（13,801 真网格 + 1,636 引擎原件 + 165 占位）、1,414 灯 / 9,780 条灯光属性 0 fail、38 NavMeshBounds；落盘 `Content/Maps/LevelsRebuilt/`（92 umap 12.3MB + 632 mesh uasset 244.6MB）。缺口：材质/贴图未重连、BP ISM 96,991 未展开、无玩法/不可玩、导航未验证、未 bake/未截图 |

新增代码：`PBCoreRecompGameModes.*`、`PBUIRecomp*.{h,cpp}`（27 类）、`PBRecompNativeOptions.cpp`、`tools/{native,assets,levels}/`。
细节：`RE/out/team/{native,bp-a,bp-b,assets,levels,LEAD-LOG}.md`（不进仓库）。

## 2026-12-19 · round 32（commit `2200a0c` 代码 / `3599064` tools）

UBT exit 0；`-world -lp` smoke **RESULT 0 fail**（`bp-b` 31 行、native getters 52/52、bp-a GameState_BP 全 1）。累计 **80 个 BP 类**（26 旧 + 18 bp-a + 36 bp-b）。

| 线 | 进展（实测） |
|---|---|
| bp-a | `PBCoreRecompGameStateBP.*` = `APBGameState_BP_C`（**28 函数**，125 语句 FlowStack、16 entry）；PBGenerated +2 个 `TArray<FScriptDelegate>`；smoke +11 行；数据纠错：repak 重抽 `pak_extract`（3508 uasset+3517 uexp），全量 **1086 非 UI BPG 类 / 354 带函数 / 3356 Function export / 319 有 ubergraph / 732 空壳**；todo 313 类 / 2674 函数 |
| native | **52 个** thunk-only getter（field 42 + compare 8 + heuristic 2；21 个 class）+ `PBRecompNativeGettersBatch.cpp`（含 selftest）；tracker：**implemented 97（PB 93）/ boundary 18 / pending 1,652（PB）/ engine-provided 6,490**；P0 45 / P1 975 / P2 632 |
| bp-b | batch6 **5 类**（FieldModRoleTile / Widget_ProgressBar / Widget_CharacterQuota / DoubleScoreState / RoleComponentTitle）→ **36 个 UI 类**（**UI 全量口径 = 830 类**，来自 repak 全量 UI 扫描 `bp-b_work/full_ui_index.tsv`：603 带 ubergraph / 651 有函数 / 109 空类；此前 337 只是 unpack_ui5 子集）→ 已做 36/830；31 行断言全 1 |
| assets | `_paths.py` 环境变量化（无个人绝对路径）；**纠正：resave 过的 StaticMesh 重载崩（GetRenderData null）→ repak 恢复 994 个 cooked**；resave 续跑 **saved 8,274 / cooked_restored 994 / crash 16 / save_false 18 / load_none 1 / pending 21,317**（crash 多疑似 OOM 假标）；材质表 `materials.tsv` 6,753 + `material_texture_refs.tsv` 18,859（Warehouse 50 材质→48 有表 / 145 PNG ok）；`fonts.tsv`（6 ttf + 26 ufont + 15 Font + 26 FontFace）、`anim_montage_refs.tsv`（444 montage→1,842 deps）；工具 `restore_cooked.py`/`material_refs.py`/`map_materials.py`/`setup_pbassets.py` 等 |
| levels | 新 `build_nav_in_ue.py`、`make_material_deps.py`（材质/nav 方向，进行中） |

## 2026-12-19 · round 33（commit `1d06e48` 代码 / `2baf8d2` + tools / docs）

UBT exit 0；`-world -lp` smoke **RESULT 0 fail**（bp-a GameState_Rush、native round33 5/5、bp-b batch7 3 类全 1）。累计 **84 个 BP 类**（26 旧 + 19 bp-a + 39 bp-b）；native **implemented 102 / boundary 21 / pending 1,645**。

| 线 | 进展（实测） |
|---|---|
| bp-a | `APBGameState_Rush_BP_C`（4 函数，`PBCoreRecompGameStateChildren.*`）+ `PBCoreRecompGameStateBP.h` 10 个 `K2_*` 改 virtual；PBGenerated +3 声明（`K2_SetRoundEventTimer` / `GetCurrentRoundRuleSetting` / `DoubleScoring`）；余 312 有函数类 / 2,670 函数（P0 13 类 88 函数） |
| native | round33 +5 getters（selftest 5/5）；tracker `implemented 102 / boundary 21 / pending 1,645 / engine-provided 6,489` |
| bp-b | batch7 3 个 full-only UI：KillerInfo / MVPInfo / MatchMessage → **39 UI 类（39/830）** |
| assets | `mesh_slot_materials.tsv`（1,793 mesh / 3,674 slots / 1,476 材质 / 20 空槽）权威 slot→material；发现 glTF-name→material defaults 偏差（80 set 不同 / 138 顺序错 / 24 slot 材质不在 closure）→ **结论：cooked 原 StaticMesh 优先，glTF 仅 fallback**（slot 顺序/OverrideMaterials 对齐/全 LOD）；resave 大规模续跑：**saved 21,440 / cooked_restored 994 / save_false 47 / crash_deterministic 17 / crash 1 / load_none 4 / pending 8,117**（saved+restored = 22,434/30,620 = **73.3%**）；16 crash 复测全确定性（SoundCue 布局差 2B / DT Niagara AV / VT / AnimSequence 等）；PB 自定义资产试跑 +96 saved 后不稳定（`DT_WeaponPartConfig` LinkerLoad / `DA_SettingOption` BP 递归崩）→ 停，pb 3,058 pending；`save_false 47`（UserDefinedEnum/Struct）修法已找到：`EditorAssetLibrary.save_asset(path, only_if_is_dirty=False)` → `ue_resave.py` 已加 fallback（待重跑） |
**fwk 仓库已建（2026-12-19）**：https://github.com/feimao000/boundary-fwk —— 初始骨架：`README.md`、`docs/ROADMAP.md`、`docs/README.md`、`LICENSE`、`.gitignore`；尚未迁入工具（骨架阶段，见 ROADMAP 的毕业门槛）。

## 第 33 轮后拟定的计划（历史记录）

1. 剩余 native TODO 按边界继续清（`CheckNeedToSave`、`GetKeysOfInput`、`ResetInputKey` 等）；PromptManager Phase 2/3 需 PIE。
2. 真 PIE / 真 viewport：给 PC 加 BlueprintCallable 的 6624 入口 + 造 map/GameMode（成本高）。
3. fwk 两条工具线：等用户定「开源版」限定 + fwk 仓库地址（`ROADMAP.md`）。
4. 资源可编辑化 / 关卡重建（最大空白，尚未起）。

## 2026-12-19 · round 34（commit `0a3e2c7` 代码 / `549d4c7` + `a1a817a` tools）

UBT exit 0；`-world -lp` smoke **RESULT 0 fail**（native-round34 18/18、bp-b 40 行断言、bp-a option-surface 全 1）。累计 **92 个 BP 类**（26 旧 + 21 bp-a + 45 bp-b）；native **implemented 119（PB 115）/ boundary 21 / pending 1,628**。

| 线 | 进展（实测） |
|---|---|
| bp-a | **r4 option surface**：`PBCoreRecompOptionSurface.*`（Option_*/BP_Option_*/UMG_*OptionItem 簇的 native surface，Apply*/GraphicsConfig/Modify*/SetUserSetting 等 stub/trace）+ PBGenerated 声明；`APBGameState_CapFlag_BP_C`、`APBPlayerState_BP_C`（GameStateChildren 扩到 3 类） |
| native | **17 个实现**（`PBRecompNativeRound34.cpp`）：compare 剩余 4（IsCatchedDestructibleMesh/IsCatchedStatic/IsCatchedStaticMesh/IsMoveRelatively；+`FPBCaughtData CurrentCaughtData` 字段）；FVector multi_read 9（GetAnimSimulateMovementInput/GetAxisInput/GetAxisInputToController/GetMovementInput/GetWallAttachPoint/GetWallAttachRotation/GetLastLocation/GetPivotLocation/GetAimToAlignSocketOffset）；options 4（GetRootParent / GetEnumUserSetting / GetProjectBoundaryUserSettings / SetUserSetting(bool)）；tracker implemented 119（PB 115）/ pending 1,628；P0 47 / P1 953 / P2 628 |
| bp-b | batch8 **6 个 full-only UI 类**（UMG_DisplayActor / UMG_CrossHair_AmmoCount + UMG_Missile_Count / UMG_UnderConstructionSign / UMG_DetailedCareerData / UMG_WaterMarkGroup）→ **45 个 UI 类**（35 组，45/830）；40 行断言全 1；`decode_full` 扫完：493 full-only = **9 ported / 375 draft-decoded / 109 empty / 0 pending**（2 个 timeout 类除外） |
| assets | **save_false 47 → 0**（fallback `save_asset(path)`，47/47 saved）；other 136（NiagaraSystem 48 等，+5 crash_deterministic）；**saved 21,487 / cooked_restored 994 / crash_deterministic 22 / crash 1 / load_none 4 / pending 8,112**（73.4%）；**DataTable 值级导出**（`ue_dump_datatables.py` + `pb_structs.py`）：**156 表 → 148 ok / 8 no_columns；101,479 行 / 482 列**（最大 DT_ItemType 40,462 行）→ `export/datatables/` + `manifests/datatables.tsv` |
| levels | `add_entities_in_ue.py` 等；材质/导航 + Pass O 92 图进行中（共享工程整合待拷贝） |

## 2026-12-19 · round 35（commit 见 git log；UBT exit 0 + smoke RESULT 0 fail）

| 线 | 进展（实测） |
|---|---|
| bp-a | `APBGameState_Conquest_BP_C` + `APBGameState_Hardcore_BP_C`（各 7 函数，两者 ubergraph 相同；Is_Attack_Team/PlaySound(Zone)/订阅 ActiveCapturableZone+UpdateZoneStatus）；PBGenerated r5（EM 2 事件 + ZoneName/ShowCapturableZone + IsRoundWinner 占位 + 音效 trace）；删 4 个 Apply* stub（native 接管） |
| native | `PBRecompNativeOptionsApply.cpp`：Apply* 4 个真实现（`native-round35 options-apply tested=4 failed=0`）；`PBRecompNativeOptions.cpp` 加 **未映射 FName fallback map**（`GPBRecompExtraBoolOptions`，StreamerMode 等 UI 名有存储；20 项真链不变） |
| bp-b | **batch9 = Option 设置簇 46 类**（9 个 `BP_Option_*` 基类 + 37 个 `Option_*` 叶子：DisplayMode/MouseSensitivity×4/Brightness/MainVolume/AntiAliasing/MotionBlur/VSync/StreamerMode/语言/音量族…）→ UI 类累计 ~100/830；smoke 40+ 行断言全 1 |
| levels | **Pass O 92/92**（原 cooked mesh 13,810 + 引擎 1,636 + 占位 156；灯 1,414；材质 override 19,047 + default 10,365 / set_fail 0）；**共享工程整合完成**：`ProjectBoundary/Content` 5,955→**11,187 文件/1.88GB**（633 cooked SM + 材质闭包 + Pass O 92 图）；**Warehouse navmesh 已验证持久化**（RecastNavMesh-Default 落盘）；坑：nav bounds 取全体 mesh bbox 会爆（Earth_LOGO_Shot）→ 待改为可玩区 |
| assets | save_false 47→0；**saved 21,487 / pending 8,112（73.4%）**；DataTable 值级 156 表 / 101,479 行 / 482 列 |

## 2026-12-20 · round 36（社区贡献 PR#2/#3 验收合入；commit 26df9c8 / cc04572 / a2b0032 / 621fbf5）

teacateet（PR#1 作者）连续提交两个 PR，**都打在我们当天记录的痛点上**，已逐个实测验收合入：

| PR | 内容 | 验收 |
|---|---|---|
| #2 | smoke 报告按运行隔离（`SmokeRunId` → 独立 `PBRecompSmoke-<id>.txt`，开头写 `RESULT: partial` 防旧报告冒充）+ 补漏掉的 `++Fail`（CreateWorld/GS spawn/PCR/IsA/confirm/LP）+ `ue/run_smoke.py`（检查结束标记/模式标记/编辑器退出码）+ 9 项单测 | 单测 9/9；UBT exit 0；5 模式经 runner 全部「断言通过」。**runner 立刻立功**：抓到既有 lpconfirm 崩溃（旧流程会被 stale 报告骗过） |
| #3 | `tools/levels/nav_bounds.py`（纯 Python 导航体积规划：300/300/120m 钳制、PlayerStart 锚定→median 兜底→skip 带原因）+ rebuild/nav/entities 加载旧图前 preflight + 16 项单测 | 单测 16/16；实机：Earth_LOGO_Shot（曾卡死编辑器、请求 1,073,741,824 块）**加载前拦截** 0.3s；Warehouse 导航体积从 18919/52975/97345 收敛到 6388/3673/2414 cm（剔除 2 个远景 outlier） |

验收中修复的既有 bug（commit 621fbf5）：

- **lpconfirm AV（round31–35 引入的既有回归）**：`UImage::SetBrushFromMaterial` 在「commandlet + FSlateApplication::Create（无渲染器）」下必崩（FSlateBrush::SetResourceObject 走渲染资源）。首轮 batch 以来无人跑过 lpconfirm 所以没暴露；PR2 的 runner 一跑就抓到。修复：移植 widget 的全部 `SetBrush*` 调用加 `IsRunningCommandlet()` 守卫（8 个文件；真游戏行为不变），batch8 断言改读调用计数器。
- `run_smoke.py` 加 `--project` / `PB_UE_PROJECT`（本工作区仓库 ue/ 无 Binaries，为仓库外构建兼容）。
- 说明：5 模式断言全过；本工作区编辑器进程 exit=1 为既有引擎 Content malformed-tag 基线（非断言失败），runner 会如实提示。

回滚对照/时间线/证据：`RE/out/team/LEAD-LOG.md`、PR 页面验收结论（已附在 PR#2/#3 正文）。

**PR#4（同作者，已合入 3422480）**：`tools/scene_batch/` —— 离线批处理 glTF/GLB（展开 `EXT_mesh_gpu_instancing` 实例至 50 万上限、
贴图/材质修复、导航连通性巡检 + 路线试玩）。单测 8/8；`--demo` 实测 96,991 实例 → GLB 8.23 MB（connected，78 面 4 检查点全命中）。
对接缺口「BP ISM 96,991 未展开」：levels 导出的 ISM 实例变换 → 转 EXT_mesh_gpu_instancing 场景 → SceneBatch 离线巡检（CrossDot 94,949 等）。
维护者仅运行源码，未使用作者仓库的二进制发布件；未做 UE 关卡实测（与作者声明边界一致）。

**离线链路已闭环（lead，be4c66d）**：`tools/levels/ism_to_scenegltf.py` 把 levels 导出 JSON 的 ISM 实例
（UE cm/Z-up → glTF m/Y-up 的 TRS 换算，含四元数基变换）转成 `EXT_mesh_gpu_instancing` 场景 →
SceneBatch 展开。实测 Tutorial_Combat：12 组 / 37,513 实例（CrossDot2m 13,503 + CrossDotm_Red 23,977
两族 BP 继承网格 + 6 组已解析引用）→ SceneBatch **37,513/37,513 全部展开** → GLB 7.17 MB（exit 0）。

**升级（d408805）**：`bp_ism_mesh_resolve.py` 解析 BP uasset（SCS GEN_VARIABLE ISM 模板的 StaticMesh 属性，
cooked 合并流）→ 两个类的模板网格全部解出（CrossDot2m→Mesh_St_Env_CrossDot_75cm、CrossDotm_Red→_1X1）；
`ism_to_scenegltf.py` v3 直接**嵌入真实网格几何**（assets 的逐 mesh glTF）——BP 继承的 37,480 实例不再用占位盒，
SceneBatch 实测 37,513/37,513 展开、GLB 7.18 MB（exit 0）。剩余 4 个 tiny BP 类（25 实例）待同法解析。

## round37–38（12-20/22，lead）：自动化周末——引擎内 ISM/导航/resave 收官

**主线：把「量」的活全部交给自动化工具，AI 只做设计。** 四线自动化天花板全部探明。

### 原生 ISMC 引擎内落地（levels 线关键突破）
- **PBDeployISMBPLib + PBDeployISMCommandlet（C++）**：4.27.2 的 Python 无法构造
  `FInstancedStaticMeshInstanceData`，逐 actor spawn 又会 OOM（Tutorial_Combat 20.8GB 崩溃实证）。
  新增原生 BPL（当前编辑器世界 ISMC 批量 AddInstance）+ 原生 Commandlet（CreateWorld + SavePackage，
  **不依赖被裁剪的 UnrealEd/EditorScriptingUtilities 头**——ESU 依赖曾导致整模块 OS 加载失败，已回退为纯 Engine API）。
- **6 张 CrossDot 大户图全部落地并保存（94,990 实例）**：Combat 37,488 / Movement 16,130 /
  Radar 13,506 / Shoot 27,846 / DMTN 20 / Minifarm 0（空图）。每会话仅 1-2GB（旧法 20GB 崩溃）。
- `PBLevels` 工程需与主工程 `Source/ProjectBoundary` 保持同步（曾因旧 Source 缺新类导致
  "could not find the class" ×6）。
- 教训：`-run=X` 的 commandlet 查找发生在游戏模块加载前后的窗口里，工程模块 DLL 一旦
  OS 加载失败即静默降级——新 C++ 类必须两个工程同时构建验证。

### 导航网格（nav build 修复）
- 症状：commandlet 产物地图 `recast_found=False` 全军覆没。根因：**命令行建图没有 NavMeshBoundsVolume**
  （旧 python 流程由 rebuild_in_ue 的 spawn_nav 放置）。
- 修复（纯 python）：`build_nav_in_ue.py` 加载地图后自查——无边界体则从导出 JSON 的实例位置
  经 `nav_bounds.plan_bounds`（300×300×120m 钳制）算边界并 spawn；等待 25s→120s。
- 结果：**5/6 图 RecastNavMesh-Default 生成并落图**（Minifarm 空图跳过，符合预期）。

### resave 收官（assets 线）
- **30,620 / 30,620 全量尝试（100%）**，成功 **27,488（89.8%）**（saved 26,494 + cooked_restored 994）。
- 不可救清单 **3,132**：load_none 1,767（cooked 加载即失败）+ crash 1,298（加载崩溃，含
  AnimSequence/Niagara/PB 原生类布局不一致等确定性崩溃）+ save_false 45 + 确定性 22。
- 工具改造：`run_resave.ps1` 支持 `PBASSETS_OUT` 覆盖 → **4 分区并行**（速度 ×4，~1,300 行/小时）；
  崩溃敏感簇按行跳过（断点安全）。
- 尾段惊喜：最后 1,381 行（纯崩溃预期）实际救回 **1,129 个**。

### BP 线与 native 线：自动化天花板探明
- `bp_chain.json`：724 个零函数 BP 类的继承链映射（运行时查表，无需 UE 编译）——ISM 部署已全覆盖。
- native getter 简单模式**池子耗尽实证**：classify 全量重跑（268 行可分类）→ 生成 10 个候选 →
  编译验证全部为 round34 已实现的重复项。剩余 1,628 pending 均为复杂模式（154 已分类 complex
  + 未分类），需要 AI 逐个转写。

### fwk 产出
- **BoundaryForge.exe（C++ Win32，167KB）**：暗色主题 GUI（游戏本体目录 + 导出目录 + 开始按钮 +
  进度条 + 日志），repak 解包 + PBDeployISM 关卡重建两步已接入；零外部依赖，启动 <100ms。
  已推 boundary-fwk（`src/BoundaryForge.cpp` + `build.bat`，cl /O2 /utf-8 /SUBSYSTEM:WINDOWS）。
- 决策：fwk 仓库只放**成品 exe**，不放脚本源码；脚本留在 boundary-re 成熟后打包。

### 数据快照（12-22）
- levels：92 图引擎内重建 ~100%（85 python 流程 + 6 commandlet + 1 空图）；ISM 95,990（含
  37,480+2 族解析）已部署；nav 5 图 recast ✓。
- assets：resave 89.8% good / 100% attempted。
- bp：157 真 port；724 空壳功能覆盖；~650 复杂类待 AI 转写。
- native：119 implemented；简单 getter 池耗尽；154 complex 已分类待转写。

## 2026-12-22 · round 40（native 线接力）：PBGenerated.h 基类错标大修——145 处一次构建全落地

assets 线 triage（3,132 坏资产）的根因修复：`tools/assets/base_mislabel_audit.tsv`（eda1bde，145 行）→ 逐类改 PBGenerated.h 声明基类。
工具：`tools/native/fix_base_mislabels.py`（幂等；逐行精确匹配 `class X : public <wrong>`，含 include 注入 + 逐类状态报告
`RE/out/native_work/base_mislabel_fix_report.tsv`）。

### 结果
- **applied 134 / skip 11**（145 全对账，0 not_found / 0 ambiguous / 0 mismatch）。applied 覆盖约 1,022 资产行；skip 约 240 行：
  LSM 状态机插件（LifecycleStateMachine）本机不存在 9 类（USMStateInstance/USMConduitInstance/USMStateMachineInstance/USMNodeInstance/USMInstance/USMTransitionInstance 族，含 USMStateInstance_Base）；
  UGEAsyncAction_ListenForGameplayEvent 需 UUE5CancellableAsyncAction 插件（不存在）；APBEarthAndSunV2 需 ASkyAtmosphere（本机 UE_4.27 为裁剪版，引擎头不存在）。
  插件可得后重跑 `fix_base_mislabels.py` 即可补齐（幂等）。首例实证 UPBSoundNodeVoice UObject→USoundNode 在列。
- 引擎头注入：PBGenerated.h 新增 15 个 include（置于 `PBGenerated.generated.h` 之前，UHT 要求 generated.h 最后）。
- Build.cs +6 模块：CinematicCamera、OnlineSubsystemUtils、Lobby（OnlineFramework 插件）、ReplicationGraph、SignificanceManager、GameplayCameras；
  另补 **GameplayTasks**（GameplayAbilities 的 private 依赖，UAbilitySystemComponent 基类落地后链接需要——首轮 LNK2001 8 符号）。
  三个 uproject（仓库 ue/ + ProjectBoundary + PBLevels）启用 OnlineFramework / ReplicationGraph / SignificanceManager（其余 EnabledByDefault=True 无需条目）。

### 编译验证（唯一验收）
- ProjectBoundary：UBT exit 0（UHT 全过 134 处基类变更；模块 unity 全量重编）。
- PBLevels：UBT exit 0（全量重编 129s + 增量两轮），两工程 Source 与仓库逐字节一致（除 bp-b 的 PBUIRecompGenSimple1.* 故意未同步）。
- smoke `-world`：**RESULT: 0 fail(s)**（getters 52/52、round33 5/5、round34 18/18、round35 4/4、complex-batch1 15/15）。
- smoke `-lp`：**RESULT: 0 fail(s)**（真实 CreateLocalPlayer 链：lp-create/setplayer/subsystem/exitTut 全 1——ULocalPlayerSubsystem 族按新基类自动实例化成功）。
  编辑器 exit=1 为本工作区 Content malformed-tag 既有基线（非断言失败）。

### smoke 侧随动修复（新基类的 UCLASS(Within=...) 分配约束）
UGameInstanceSubsystem→Within=GameInstance、ULocalPlayerSubsystem→Within=LocalPlayer、ULocalPlayer→Within=Engine（StaticAllocateObjectErrorTests 致命）。
smoke commandlet 加 `PBRecompSmokeWithinOuter(UClass*)` helper（Engine→GEngine、GameInstance→共享 UPB_GameInstance_C、LocalPlayer→共享 ULocalPlayer）+
getters selftest 的 UPBLocalPlayer 改 GEngine outer；ExitRange 负例 gate 语义保持（plain ULocalPlayer outer 仍被 Cast<UPBLocalPlayer> 拦下）。
commits：f78894d（主体）/ 3c2d06e（GameplayTasks）/ 87ac461（fix2）/ ce2d872（fix3）/ 5f956e8（fix4）。

### 边界与交接
- **PBAssets 的 Source\ProjectBoundary 旧副本未动**（assets resave 工程在线，避免打断）；assets 按簇重跑 resave 前需同步该工程并重编，否则旧基类 DLL 仍会救不回。
- APBGameMode AActor→AGameMode 整条派生链（含全部 _BP_C）编译零报错；UHT/编译器未揪出任何成员冲突。
- 提交 ce2d872 里混入了 bp-b 的 transcribe_batch.py v2（共享工作树被其并行修改，git add -A 带入；内容完整保留，非我线改动）。

## 2026-12-24 · round 43（native 线）：濒死链 P0 batch1 落地（match-study P0-1/2/4/5）
- **代码全量入库**（649e708→a247db0）：APBCharacter 生命状态机（ZeroHealth/BeKilled/Client RPC/OnRep + GES KnockedDown/Killed 广播）、FPBBeDisabledInfo 48B 原版对齐（OnRep 0x15BAA30 实证）、UPBArmorManagerComponent.OnRep_BeDisabledInfo、PBPlayerController QuickRespawn face（5 函数 + 0x15A2080/0x15AFD80/0x15AFE30 反汇编实证）、重生闭环 ServerQuickRespawn→ClientRestartAtStartSpot→ClientReadyAtStartSpot；smoke 新增 PBRecompNearDeathChainSelfTest（7 组断言）。PORT ADAPTATION 边界逐函数注明（证据与推断级别见 RE/out/team/native.md §12）。
- **顺带修 bp-a r41 回归**：Purge LP-leg 在 world 模式 CreateLocalPlayer 撞 FSlateApplication::Get（缺 -lp 前导）→ 补 CLASS_Abstract hack（a247db0）。
- **验收进度**：UBT 双工程 exit 0 达成；smoke -world 尚未绿——被 bp-b GenSimple1-4 transcribe v4 活跃再生成竞态阻塞（每版产出不自洽，详见 native.md §12.2；生成器根因遮蔽 bug 我已修 4331b8c）。tree 稳定后补跑 -world/-lp。
- P1-5 布局规范输入：OnBeHit 的 FDamageEvent 参数为非反射结构，FScriptDelegate 近似无法 marshal——广播延后至布局规范拍板（native.md §12.1）。

## 2026-12-24 · round 44（native 线）：救援链 P1-4 + 换弹面 P1-1 精确 port，-world/-lp 全绿
- **救援链 6 函数**（P1-4）：GetRescueOtherPercent/EscapeTime（33B/56B 精确：计时器剩余/RescueTime）、GetBeingRescuedPercent/EscapeTime（150B ICF 对，契约 port）、EndBeingRescued（会话清理契约 + 虚钩）、AllowRescueOther（规则门，映射推断注明）——濒死 HUD 三件套（P1-2）的数据源就位。
- **换弹面 2 函数**（P1-1）：GetReloadSkippable（32B 精确，FWeaponState 补 bReloadSkippable）、OnReloadFinished（40B，EmptyReload 清循环标志）；GetWeaponSlotPartMap 0x884DC0 确证 callee 误配（FScriptArray helper）。
- 验收：UBT 双工程 exit 0；smoke -world/-lp **RESULT: 0 fail(s)**（round44 14/14；round43 24/24；全套旧断言 0 fail）。tracker +9 行。commits 9615fe4→a34eecc。
- 边界：换弹编排族（OnEnterFire/LoopReloadOneBullet 等 8 函数）与 ICF 合一 getter 族本轮不做（native.md §13.2）；PIE 濒死用例留 pie-v2。
