# Lead 日志（2026-12-19 · 四大块全量任务）

> 用户外出，今天交给我总控。goal `goal-7f8d8740-4ed3-4cd0-b451-5b06446eafa4`（max 60 rounds）。
> 任务板：task-9 bp-a · task-10 bp-b · task-11 native · task-12 assets · task-13 levels · task-14 lead。

## 09:58 — 派出 5 名队员
- 共用简报 `RE/out/team/ASSIGNMENT-2026-12-19.md`；全部 claim、running=5。
- BP 全量：~140 assets / ~3,000 BP 函数（2 人合作，bp-plan.md 由 bp-a 维护）。
- native 全量：26 TODO(F) + ~1–2 万有语义 native 函数。
- assets 全量：17,710 对 uasset/uexp（20.11 GB）。
- levels 全量：92 张 .umap。

## 10:00–10:10 — fwk 仓库建好（用户交代）
- 发现用户 12-18 已建 `feimao000/boundary-fwk`（public，只有 `# boundary-fwk`）。
- 初始化骨架 `8f537cb`：README（定位/两条产品线/布局/状态）、docs/ROADMAP.md、docs/README.md、LICENSE、.gitignore；description+topics 已设。
- boundary-re docs（ROADMAP/STATUS/README/progress）更新链接 `a89374a`。

## 10:09–10:10 — QUOTA 402 中断
- `native`、`levels` 先后 QUOTA/HTTP 402 失败（无收尾消息）。留下的半成品：`RE/out/native_work/*`、`RE/out/levels_work/probe/*`。
- 已 send_message 续跑；两员恢复 running，native 已写 `native.md`；用户随后把额度调为 30 元。
- 用户说「正常跑」→ 已撤回之前发给 5 人的省 token 提醒。

## 10:21 — assets 阶段汇报（重要发现）
- 全量盘点：`tools/assets/ue_inventory.py` → `RE/out/assets_work/inventory.tsv`（17,710 包）。
  Texture2D 9035 (17.8GB)、SoundWave 1656、StaticMesh 1199、MaterialInstanceConstant 1119、Material 330、
  AnimSequence 134、AnimMontage 100、SkeletalMesh 85、Skeleton 52、DataTable 83、Font 10、FontFace 24、UMG ~432+。
- **根因**：`_handoff/05-assets` 的 uexp 带非标准 53 字节记录头（大资产多条、每 ~336KB 一段）→ umodel / UE4.27 都报
  "Bad name index"；**repak 用 AES key 可正常解包官方 pak**（已验证 pakchunk5 → 1337 文件，标准格式，PriceTag 可加载）。
- 正在后台：11 个官方 pak 全量 repak 解包 → `RE/out/assets_work/repak_content/ProjectBoundary/Content`（~20GB，10–30 分钟）。
- 计划：StaticMesh 1199 → glTF（umodel，先给 levels manifest）→ 贴图→PNG → 动画/骨骼 → 材质/UI 树/字体 → JSON；
  新建独立工程 `C:\UEProjects\PBAssets` 做「可编辑重建」实测（不碰 ProjectBoundary）。
- 已回 assets：记录 repak 命令/清单；先给 levels 一版 StaticMesh manifest。已告知 levels 不必等，先做占位 E2E。

## 当前状态（10:22）
- 5 员 running：bp-a、bp-b、assets、native、levels。
- repo：`tools/assets/` 未跟踪（assets 的）；其余无改动（`git status` 只此一项）。

## 10:23–10:36 — native 里程碑（verified by lead）
- native：26 TODO(F)+3 TODO(E) 全清（PBRecompNativeExt2.cpp TODO=0）；新增 `PBRecompNativeOptions.cpp`（GetBool/GetEnum/SetBool/SetEnum/SetFloat 链）；
  PBGenerated 增补：GetBoolOption/GetEnumOption/SetBoolOption/SetEnumOption、UPBSettingWidget::HoldEvent@0x260、bStopFlushingKeysWhenLostFocus@0x418、UProjectBoundaryUserSettings::bVSync/DisplayMode。
- smoke 增补：`WORLD native-round30 option-chains=1 setgamedata=1 audio-records=1 boundary-dispatch=1 damagenormal=1`、`checkneedsave=1`；
  另下一批：`get-remaining-time`（PBGameState::GetRemainingTime 0x166C460）。
- lead 独立复验：UBT up to date exit 0；`-world -lp` → RESULT 0 fail；round30 断言全 1。
- native.md（10:11 版）§0 还停留在“待改写”，已提醒更新。

## 10:31 — levels 里程碑：Warehouse E2E 成功
- `tools/levels/` 落 repo（umap.py 30KB / export_levels.py / make_rebuild_config.py / rebuild_in_ue.py / run_ue_python.ps1 / make_coverage.py / make_report_appendix.py / README）。
- 92/92 图解析成功（15,577 actors / 112,593 mesh items / 1,414 lights / 210 volumes / 4,670 others）；导出 JSON 在 `RE/out/levels_work/export/`。
- Warehouse_Art_OP 在 UE 编辑器重建：`Content/Maps/LevelsRebuilt/...`（1.21MB）；1628 StaticMeshActor（195 引擎原件 + 1433 Cube 占位）、125 灯 899 属性 0 失败、
  NavMeshBoundsVolume 1；独立回读校验对得上。随后跑其余 91 图（后台，UE4Editor PID 24148 起于 10:28:57）。
- **DLL 争用**：全编辑器占 `UE4Editor-ProjectBoundary.dll` → bp-b UBT LNK1104。已让 levels 跑完立刻关编辑器并通知；以后长编辑器任务用独立工程副本。

## 10:33 — bp-b 进度
- 数据结论：`kismet_corpus.json` asset→函数错位；`_handoff/05-assets` 大量错名/混杂 → 可靠资产源 `out/bp_extract`(74) + `work/unpack_ui5`(629 UI uasset，337 个 BPG 类)。
- 建 `RE/out/bp-b_work/reliable_index.tsv` + UI K2 草稿（343 类/1796 函数/18854 语句）。
- 第一批 10 个 UI 类（PBUIRecomp*）+ smoke 断言已写；UHT/编译过，链接被 DLL 占用挡。继续第二批。

## 当前（10:38）
- working tree：native（PBGenerated/PBRecompNativeExt2/NativeOptions/smoke）+ bp-b（PBUIRecomp* 10 类 + smoke 断言）+ tools/levels + tools/assets 都未提交；
  因 levels 编辑器占 DLL，**尚未对 10:32 后的混合状态跑 UBT/smoke** → 等编辑器退出后由 lead 统一 build+smoke 再提交。
- 5 员 running（levels 在批量重建中）。

## 10:41 — levels 进度 + 路径约定整改
- levels：全量重建进行中（26/92 @294s；剩 Dusty-Art4 / GangesRiver / Oriolus / RelayStation / Warehouse_Art / OSS，预计 10:42–10:45 完）；脚本会自己 quit_editor 后通知 lead + bp-b「DLL 已释放」；之后长编辑器任务用独立副本 `C:\UEProjects\PBLevels`。
- lead 发现 levels 新工具里有硬编码绝对路径（make_coverage.py:61/64、run_ue_python.ps1 默认值、README）→ 已要求按 round30 约定改成相对/环境变量（UE427_ROOT / PB_UE_PROJECT）。
- 待办（lead）：DLL 释放后 → UBT + smoke 验证当前混合树（native round30/31 + bp-b batch1 + tools）→ commit。

## 10:55–11:20 — 构建波折 → 首次整包绿灯（待 bp-a 修 3 断言）
- 10:56 首次组合 UBT exit 0（含 bp-b 13 类 + native round30）；smoke RESULT 0 fail（bp-b batch1 断言全 1）。
- 10:58–11:12 多 UBT 排队（4 个 UBT 并发，-WaitMutex 串行，单次 build 曾 793s）；期间错误链：
  PBUIRecompSquadWidgets.h 的 UPROPERTY(非 BlueprintType struct) → bp-b 修（plain member）；
  PBCoreRecompGameModes.cpp(115) GetTeamID → bp-a 改 GetId()；
  PBCoreRecompGameModes.cpp(603/684/752) C4102 未引用标签 L_83 → **lead 修**（删 3 处 label，repo+UE 两份同步）；
  PBRecompSmokeCommandlet.cpp(47) 缺 PBUIRecompTitleScreen.h → bp-b 落盘 11:12:53 后解决。
- 11:14 UBT `Target is up to date`；11:15 smoke `-world -lp` → **RESULT: 3 fail(s)**（全部 bp-a GameMode 断言：Rush zones=1(要0/2)、NavalBoardingRush kill=0、GoldenGun beginplay-add=0/endplay-remove=0）。
- bp-b 11:15 里程碑：UBT exit 0，**23 个 UI 类**（batch1–3）断言 19 行全过；确认 3 fail 是 bp-a 的。`bp-b.md` 已写。
- assets 11:12 收尾：report `assets.md`（31KB）+ coverage 30,620 行；导出 21,701 ok / 710 fail / 8,209 仅结构 JSON：
  StaticMesh 1,793 ok、Texture 12,131 ok（13.68GB PNG/HDR）、SkeletalMesh 240、AnimSequence 708 .psa、SoundWave 2,986 .ogg、
  Material/MIC 3,843 ok；结构 JSON 30,600 ok（UMG 树 9,975 节点）；UE4.27 可编辑重建实测：独立工程 PBAssets，resave 5,807 成功（ue4 0→522）。
  边界：BP/WidgetBlueprint 编辑器中加载受限（PBGenerated 原生类差 4 字节）、VT 贴图 ~10、AnimMontage/字体/材质值级未做。**assets 本轮 turn 已结束（未 complete）**。
- levels：OOM 崩于 52/92 → 已建独立工程 `C:\UEProjects\PBLevels` 续跑余下 41 张；assets mesh manifest 已到（645 引用对 632）；hardcoded path 已整改。
- lead 决定：等 bp-a 修 3 断言 → 重跑 UBT+smoke → 提交全部（native + bp-b batch1–3 + bp-a GameModes + tools/levels + tools/assets）。

## 11:16–11:28 — 提交 round 31（a709eab 代码 + dfc47a8 docs）
- bp-a 修完 3 断言（断言写错/环境假设，不是实现问题）：Naval 先取 bKill 再清；GoldenGun 断言显式 BeginPlay；HighNoon 期望式笔误；Rush ok=1。`-world -lp` **RESULT 0 fail**（10 条 bp-a 断言全 1）；default 也 0 fail。
- lead 复验：UBT `Target is up to date` exit 0；`-world -lp` 15s RESULT 0 fail（含 bp-b batch4：MVPPlayerDisplay/WIPMark_A/B/CollectiveInfo1）。
- 提交：`757d194` tools（assets/levels/native 管线，10 个 assets 脚本 + 12 个 levels 脚本 + 9 个 native 文件/表；重复 429 后推送成功）；`a709eab` 代码 43 文件 +4,733/−45（native round30/31 + bp-a 17 GameModes + bp-b 27 UI + NativeOptions）；`dfc47a8` docs（STATUS 标题→round 31、一句话更新、新增 round 31 段；progress.md 追加 round 31）。
- 已 push：757d194 / a709eab；dfc47a8 push 尝试中（429 重试）。
- 待办/未完：BP 全量远未完成（bp-a 1086 非 UI BPG 类仅 17 GameModes；bp-b 337 UI BPG 类已 27 类）；native pending 1,704；assets 已收尾待续；levels 39 张续跑中（PBLevels）。

## 11:16–11:22 — levels 全量完成度大增 + 三条线续派
- levels 本轮收工（未 complete）：92/92 解析；**Pass1 占位重建 92/92 ok**；**Pass2 真网格 remap 92/92 ok**。
  632/632 glTF 导入（`PBLevels`，429s）；`rebuild_real/`: 15,602 StaticMeshActor = 13,801 remap + 1,636 engine + 165 占位；1,414 灯；9,780 灯属性 0 fail；38 NavMeshBounds；逐图对账 0 mismatch；
  coverage 92 行：F3 26 / F2 12 / F1 54。Warehouse_Art_OP Pass2: 1628 sm(1432 remap+195 engine+1占位)+125灯；回读 exports=3530 对齐。
  落盘 `C:\UEProjects\ProjectBoundary\Content\Maps\LevelsRebuilt\`：92 umap 12.3MB + 632 mesh uasset 244.6MB。
  缺口：材质/贴图未重连、BP ISM 96,991 未展开、MODE/SEQ 无几何、无玩法/不可玩、NavMesh 未验证、未 bake/未截图。
- lead 提交：`4d3916f`（tools/levels/README.md + docs numbers）；已 push。
- 11:20 状态：running=bp-a,bp-b；native/assets/levels 本轮结束（inactive）→ 已 send_message 续派下一批：
  - native：330 thunk-only getter 批量 + P0/P1 pending；PBGenerated 与 bp-a 对齐；
  - assets：材质/贴图→levels 映射表、修 tools/assets 绝对路径默认值、续跑 resave、AnimMontage/DataTable/字体；
  - levels：材质重连、8 缺 mesh、volumes/decal、navmesh 验证、流送+玩法 actor。
- 磁盘：C 盘剩 ~47GB（repak 28.11GB + gltf 10.5GB + 贴图 13.68GB…）；提醒别爆盘。
- 当前 HEAD = 4d3916f（main == origin/main，工作区干净）。

## 11:20–11:26 — bp-b 本轮收尾（31 UI 类）+ commit batch5
- bp-b 收尾（未 complete）：batch1–5 共 **31 个 UI 类**（22 组 PBUIRecomp*）；UBT exit 0（bp-b_work/build_bp-b_9.log 11:19:41）；smoke 0 fail（11:20:16）；26 行 bp-b 断言全 1；覆盖 `ui_coverage.tsv` 337 类：30 ported / 214 draft-decoded / 69 empty / 24 pending；+13 extra UI（1/6/0/6）。
- lead 提交：`8b4a9b6` batch5 4 类（CharacterDescriptionItem / SquadMemberInfo / PersonalGameData / TopTeamScore）+ smoke 断言；`2845111` docs（31 UI / 总 74 BP 类）。已 push。
- 同期在跑 WIP（未提交）：bp-a `PBCoreRecompGameStateBP.*`；native `PBRecompNativeGettersBatch.cpp` + PBGenerated getters r32（+118 行）；assets `tools/assets/_paths.py` + 9 文件路径改造。11:20:54 build_native_r32a.log。
- 已续派 bp-b：按报告 §6 顺序（UI/... 键 + draft-decoded 簇 → pending/empty/extra UI）。

## 11:26–11:37 — round32 在途：bp-a batch2 收尾 + native getters 52 + bp-b batch6 + assets/levels 新工具
- bp-a 收尾（未 complete）：`PBCoreRecompGameStateBP.*` = APBGameState_BP_C（28 函数，125 语句 FlowStack 状态机，16 entry）；PBGenerated +2 个 TArray<FScriptDelegate>（RemainingTimeUpdatedEvent/OccupyZoneEvent）；smoke +11 行（GameState_BP 断言全 1）。UBT exit 0（bp-a_work/build_bp-a5.log）、`-world -lp` 0 fail、default 0 fail。
  - bp-a 数据纠错：`kismet_corpus.json` 错位 / `kismet_ui.json` 误报 / 05-assets 错位 → repak 重抽 `bp-a_work/pak_extract`（3508 uasset+3517 uexp）；`bp_index.tsv`：**1086 非 UI BPG 类 / 354 带函数 / 3356 Function export / 319 有 ubergraph / 732 空壳**（远大于 brief 的 ~140 资产/3000 函数）；`asset_status.tsv`：todo 313 有函数类 / 2674 函数。
- native：`PBRecompNativeGettersBatch.cpp` 52 个 thunk-only getter（PBGenerated +118 行）；smoke `native-round32 getters-batch tested=52 failed=0`。新工具 3 个有硬编码路径（已提醒 native 改）。
- bp-b：batch6 进行中（FieldModRoleTile / Widget_ProgressBar / Widget_CharacterQuota / DoubleScoreState / RoleComponentTitle 等新文件）；**我跑 smoke：RESULT 1 fail** = `bp-b Widget_CharacterQuota text=1 progressbar-setup/forward=0 blocks=0 (want 1/1)` → 已 message bp-b 修。
- assets round32：`tools/assets/_paths.py`（RE_ROOT/PBASSETS_WORK/... 环境变量）；9 脚本无个人绝对路径；新增 `restore_cooked.py`、`material_refs.py`、`map_materials.py`；**重要纠正：resave 过的 StaticMesh 重载崩（GetRenderData null）→ repak get 恢复 994 个为 cooked**；coverage：saved 4813 / cooked_restored 994 / crash 9 / save_false 11 / load_none 1 / pending 24,792；材质表 `manifests/materials.tsv`(6,753) + `material_texture_refs.tsv`(18,859)；Warehouse 50 材质→48 有表、145 PNG ok；已交 levels。
- levels round32：新 `tools/levels/build_nav_in_ue.py`、`make_material_deps.py`；`rebuild_in_ue.py` +68 行、`run_ue_python.ps1` 改动（材质/nav 工作）。
- lead 验证：11:31 UBT up to date exit 0；11:33 smoke → 1 fail（bp-b WIP）；等修后提交 round32。

## 11:40–11:52 — round32 提交 + UI 全量口径修正 830
- bp-b 修 Widget_CharacterQuota（根因是 smoke 用例 NewObject 无 world → 改 UWidgetBlueprintLibrary::Create；实现未动）。lead 复验：UBT exit 0、`-world -lp` smoke **RESULT 0 fail**（bp-b 31 行、native getters 52/52、bp-a GameState_BP 全 1）。
- 提交：`2200a0c` 代码（bp-a GameStateBP 28 fn + native 52 getters + bp-b batch6 5 类；+43 文件左右）；`3599064` tools（assets/native `_paths` 去硬编码、材质表、restore_cooked、levels nav/material deps、native getter 工具）；`efefc77` docs round32；`50d9e1b` docs UI 口径修正。全部 push。
- **UI 全量口径修正**：bp-b 扫 repak 全量 `Content/UI` 5,574 uasset → **830 个 UI BPG 类**（603 带 ubergraph / 651 有函数 / 109 空类），unpack_ui5 的 337 全部在内 + 493 full-only；`bp-b_work/full_ui_index.tsv`。此前 337/350 只是子集。docs 已写「UI 已做 36/830」。
- 当前累计：**BP 80 类**（26 旧 + 18 bp-a + 36 bp-b）；native implemented 97（PB 93）/ pending 1,652；assets coverage saved 4813 / cooked_restored 994 / pending 24,792；levels 92/92 真网格重建（材质/nav 进行中）。
- 已续派：bp-a（6 GameState 子类）、bp-b（full-only 大簇：SettingOption 家族等）、native（next_batch P0/P1）。running: bp-a, bp-b, assets, levels。
- 缺口提醒：BP 80 vs 非 UI 1086+UI 830 ≈ 1916 类（大量空壳）；native 1,652 pending；assets pending resave ~24.8k；levels 缺材质/玩法/nav 验证。

## 11:35–11:40 — assets 收尾（round32）+ docs 246e007
- assets 收尾（未 complete）：resave 续跑 saved **8,274**（+3,461）/ cooked_restored 994 / crash 16 / save_false 18 / load_none 1 / pending **21,317**；新 crash 疑似 OOM 假标（已停跑）；`fonts.tsv`（6 ttf + 26 ufont + 15 Font + 26 FontFace）、`anim_montage_refs.tsv`（444 montage→1,842 deps/479 seq）；材质表 6,753/18,859；`setup_pbassets.py`。
- lead 提交 `246e007` docs（assets 数字）；push。
- 续派 assets：材质/贴图配合 levels 落地 → resave 续跑 → 重测 crash → DataTable/Curve/MaterialFunction/AnimMontage/VT/glTF 二次导入。
- 11:35 working tree 新 WIP：bp-a `PBCoreRecompGameStateChildren.*`（6 GameState 子类批，进行中）+ PBGenerated/smoke 改动。running：bp-a、bp-b、native、levels（assets 刚 inactive → 已续派）。

## 11:40–11:56 — round33 提交（BP 84 类 / native 102 / assets 73%）
- bp-a batch3：APBGameState_Rush_BP_C（4 fn，PBCoreRecompGameStateChildren.*）+ 10 个 K2_* 改 virtual；PBGenerated +3；余 312 类/2670 函数（P0 13 类 88）。
- native round33：+5 getters（PBRecompNativeRound33.cpp；SetShadowQualityValue/SetTextureQualityValue/SetCurrentDeployedWeapon/PushNormalPrompt/HandleConfirmSaveOption；GetModeRuleSetting 去重）；tracker implemented 102（PB 98）/ boundary 21 / pending 1,645。
- bp-b batch7：3 个 full-only UI 类（KillerInfo/MVPInfo/MatchMessage）→ 39 UI / 830。
- assets round33：mesh_slot_materials.tsv（1793 mesh/3674 slots/1476 mat/20 空槽）权威 slot→material；glTF defaults 偏差（80 set 不同/138 顺序错/24 slot 缺）→ cooked StaticMesh 优先、glTF fallback；resave saved 21,344 / cooked_restored 994 / save_false 47 / crash_deterministic 16 / crash 1 / load_none 3 / pending 8,215（saved+restored 22,338 = 73%）；16 crash 全确定性。
- lead 提交：`1d06e48` 代码（bp-a+native+bp-b batch7）；`2baf8d2` tools (mesh slots)；`cb28d03` tools+docs round33（tracker、STATUS/progress）。全部 push。一次 index.lock 冲突 → 重新 add（tools 先成了 2baf8d2，代码后成 1d06e48）。
- 续派：bp-a（5 GameState 子类）；native（P0 45）；bp-b 在跑 batch8；assets/levels 在跑。

## 11:46–11:50 — bp-b batch7 收尾 + 设置项 blocker 协调
- bp-b：batch7（KillerInfo/MVPInfo/MatchMessage）已随 1d06e48 提交；工作区无其未提交改动。30 组 PBUIRecomp*.h/.cpp、39 UCLASS。
- full-only 盘点 `bp-b_work/full_ui_coverage.tsv`：493 full-only = 3 ported / 134 draft-decoded / 109 empty / 247 pending-decode；`decode_full.py` 已解 137 类（全量扫卡住已 kill）。
- **blocker**：设置项大簇 63 类（Option_*/BP_Option_*/UMG_*OptionItem，同构）需 PBGenerated 补 SDK 已有方法的声明：UPBSettingOption::SetUserSetting(bool)/GetRootParent、UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings/ApplyVSync/ApplyAntiAliasing/…/GetEnumUserSetting/GetBoolGraphicsOptionConfigValue/GetEnumGraphicsOptionConfigValue/ModifyValue/ModifyViaDependencies 等。已转 bp-a（补声明）+ native（options 链有线索，接真实现/对齐）。
- 已续派 bp-b：先做不依赖 blocker 的 full-only：UMG_InGameHUD_LeftPod_C/RightPod_C（16 函数同构）、UMG_FieldModQuotaItem_C、UMG_MatchState_C、UMG_FieldModCharacterDetail_C、UMG_InventorySlot_C + 扫完 247 待 decode。
- 状态：5 员 running（bp-a、bp-b、native、assets、levels）；working tree clean（HEAD cb28d03）。

## 11:50–12:00 — levels 材质/贴图重连（Pass M / Pass O A/B）+ 集成决策 (a)
- Pass M（glTF mesh + 材质）：92/92 ok；mat override 19,045 + default 10,166、load_fail 85、overflow 89、set_fail 0；但 glTF-imported slot 顺序与原 slot 不同（138/612）→ 按 index 套材质错位。
- Pass O（原 cooked StaticMesh + 权威 defaults）：assets 恢复的 cooked SM；633 个 cooked mesh 拷进 PBLevels（1266 文件 1398.6MB）；重建 `prefer_original_mesh`（先 load 原 /Game mesh，失败 fallback glTF）。Warehouse A/B（`rebuild_ab/`）：sm=1628（engine 195 + orig 1433 + ph 0 + remap 0）；light 125；mat ov 2394 + def 510、fail 22（=light_bright_cold_4 22 次）、overflow 0；回读 88 mat refs；默认材质 `Inst_Env_ShootingRange_CeilingFrame`×72 正确；top mesh 原 `/Game/Environments/FarmLand/Mesh_Env_FrameBoard`×810；0.6 分钟/张。
- 全量 92 图 Pass O 在 PBLevels 跑（5 批后台，ETA 10–12 分钟）；之后 navmesh 验证 + 反射捕获/PostProcess/BlockingVolume。
- 材质闭包：refs 390 → seeds 675 existing（3 missing 官方包缺）/ closure 1941 existing → 拷贝 3882 文件 78.5MB。
- 集成问题：Pass O maps 引用原路径资产，共享 Content 只有旧 UI + LevelsRebuilt。**lead 决定 (a)**：允许把 PBLevels 新增资产（633 SM 1.4GB + 闭包 80MB）拷进共享 `ProjectBoundary/Content` 原路径；用 Pass O maps 替换 LevelsRebuilt；不删现有目录。磁盘：C 剩 45.7GB；共享 Content 0.59GB；PBLevels 1.64GB。拷贝后要验 `-world -lp` smoke 仍 0 fail。已回 levels。

## 11:49–11:52 — assets round33 收尾增量 + docs 159536d
- assets：saved **21,440** / cooked_restored 994 / save_false 47 / crash_deterministic 17 / crash 1 / load_none 4 / pending **8,117**（saved+restored 22,434/30,620 = 73.3%）；PB 自定义资产试跑 +96 saved（PBWeaponDefaultConfig 52 / PBCharacterDefaultConfig 23 / PBDataTable 21）后在 DT_WeaponPartConfig / DA_SettingOption 崩 → 停，pb 3,058 pending；save_false 47（Enum 27 + Struct 20）修法：`EditorAssetLibrary.save_asset(path, only_if_is_dirty=False)` → `ue_resave.py` fallback（待重跑）。
- lead 提交 `159536d` docs（assets 数字），push。
- 续派 assets：重跑 other 136（含 47 save_false）；配合 levels (a) 整合后验证共享工程 smoke；值级 DataTable/Curve/MaterialFunction/AnimMontage/VT/glTF 二次导入；pb 3,058。
- 当前 WIP（native round34，未提交）：PBGenerated.h +121、PBRecompNativeOptions.cpp 改、新 PBRecompNativeRound34.cpp、tools/native/gen_options_cpp.py — 疑似在做设置项 native 方法（响应 bp-b blocker）。

## 11:52–11:58 — assets round34：save_false 全修 + DataTable 值级导出
- save_false 47 → 47 saved（新 fallback `save_asset(path)`）；**save_false 0**；other 136：MapBuildDataRegistry 52 / NiagaraSystem 48 等，Niagara 连续崩 → 归 crash_deterministic（+5 → 22）；`crash 1`；load_none 4；**saved 21,487 / cooked_restored 994 / pending 8,112**（saved+restored 22,481 = 73.4%）。
- **DataTable 值级导出**（新 `tools/assets/ue_dump_datatables.py` + `pb_structs.py`）：156 表（DataTable 105 / Composite 30 / PBDataTable 21）→ 148 ok / 8 no_columns；**101,479 行 / 482 列** → `export/datatables/<path>.json` + `manifests/datatables.tsv`（DT_ItemType 40,462 行；DT_WeaponPartSlotPaintingRedirection 30,774 行）；8 no_columns 原因 = row struct 不在 PBGenerated。
- 共享工程整合：assets 清掉遗留 `_assets_probe`；共享 Content 仍 5,955 文件/0.49GB（levels 的 633 SM+闭包尚未拷）；拷完 assets 会跑 `-world -lp` smoke 核 0 fail。
- lead 提交 tools（pb_structs.py, ue_dump_datatables.py）。
- 11:57 WIP：native round34（PBRecompNativeRound34.cpp / PBRecompNativeOptions.cpp / PBGenerated +121）、bp-a（GameStateChildren 改动 + PBCoreRecompOptionSurface.*）、bp-b（AmmoCount/CareerData/DisplayActor/UnderConstructionSign/WaterMarkGroup 等 batch8）、levels（add_entities_in_ue.py）。

## 11:58–12:05 — round34 提交（92 BP 类 / native 119）
- 提交：`0a3e2c7` 代码（native round34 17 实现 + bp-a r4 option surface + GameState CapFlag/PlayerState_BP + bp-b batch8 6 类）；`549d4c7` tools（native tracker 119、r34 decls、levels add_entities）；`a1a817a` tools/assets DataTable 导出；`00b8b8b` docs round34。全部 push。
- 验证：native r34b build exit 0 + smoke RESULT 0 fail（native-round34 18/18、bp-b 40 行、bp-a option-surface 全 1）；bp-a 独立 smoke/default 也 0 fail。
- 本轮提交后 working tree clean。累计 **BP 92 类**（26 旧 + 21 bp-a + 45 bp-b）；native implemented 119（PB 115）/ pending 1,628；assets 73.4% resaved + DataTable 156 表 101,479 行。
- 续派：bp-a（Capture/Conquest/Hardcore/Purge 4 个 GameState 子类 → 3 GameMode → Tutorials/Menu/ShowRoom）；native（options 复杂体 Apply*/config getters/Modify* → P0 47）；bp-b 在跑 batch9（Option 簇 63 类）；assets/levels 在跑。
- 当前 running: bp-b, assets, levels（bp-a、native 刚被 send_message 唤醒 → 应转 running）。

## 12:00–12:06 — assets 收尾 / levels 整合在途 / round35 WIP
- assets 收尾：tools/ue_dump_datatables.py + pb_structs.py 已提交 a1a817a；共享工程 baseline smoke（拷贝前 12:00）RESULT 0 fail；共享 Content 仍 5,955 文件/0.49GB（levels 633 SM+闭包尚未拷，PBLevels Content 1.66GB，UE4Editor PID 32472 12:00 起在跑 rebuild_orig）。assets 已再次 ping levels。
- 已发 levels 询问 Pass O / 拷贝 ETA。
- round35 WIP（未提交）：bp-a `PBCoreRecompGameStateChildren.*` 改动（Capture/Conquest/Hardcore/Purge 之一）；native `PBRecompNativeOptionsApply.cpp`（options Apply* 真实现，响应 bp-b 63 类）；bp-b `PBUIRecompOptionApply.*`/`OptionBases.cpp`（batch9 Option 簇）。
- assets 已 inactive（等拷贝后复测 smoke）。

## 12:10–12:18 — levels Pass O 92/92 + 共享工程 (a) 拷贝完成 + navmesh 验证；smoke 1 fail 定位
- levels：**Pass O 92/92 ok**（rebuild_orig）：sm 15,602 = engine 1,636 + orig 13,810 + placeholder 156 + remap 0；lights 1,414；props 9,780/0 fail；mat ov 19,047 + default 10,365（load_fail 90 / overflow 84 / set_fail 0）；nav bounds 38；逐图 0 失败。
- **共享工程 (a) 拷贝完成**：Content 5,955 文件/0.49GB → **11,187 文件/1.88GB**；+16 目录（633 cooked SM 1.4GB + 材质闭包 78.5MB）+ LevelsRebuilt 换 Pass O 92 张（旧 glTF Meshes 保留未引用）；跳过闭包 28 个 UI 文件（14 与旧 UI 重名）；没删原目录；C 剩 44.26GB。
- smoke 复核：拷完 `-world -lp` 1 fail；回滚 16 目录仍 1 fail → 非拷贝引起（是 bp-a/bp-b/native 在飞改动）。lead 12:12:54 跑：null 问题已解决，**唯一 fail = `WORLD bp-b Option_S(bool) StreamerMode commit-on=0 commit-off=1`** —— StreamerMode 不在 native bool 链 20 项里（SetBoolSetting 忽略）→ 已让 bp-b 把断言 OptionName 换成 VSync/InvertY；native 确认 StreamerMode 是否有其他字段。
- navmesh（Warehouse）：`build_nav_in_ue.py` → RebuildNavigation（0.08s）→ 回读出现 `RecastNavMesh-Default` + NavigationSystemModuleConfig；地图 1,345,522B → 已持久化（未做寻路/可玩验证）。坑：Earth_LOGO_Shot 的 nav bounds 过大（含远景 outliers）→ 卡 10 分钟，待修（只取可玩区）。实体 pass（BlockingVolume/PostProcess/ReflectionCapture…）受 nav 自动 build 卡住，未落地。
- 待办：levels 更新 coverage/levels.md/README 后报最终结果。

## 18:59–19:03（用户回来）— round35 补提交
- 12:17 全员 QUOTA 402 后至 18:59 无进展（working tree 保持 12:13 状态）。
- lead 补验证：UBT exit 0 + `-world -lp` smoke RESULT 0 fail（StreamerMode=1/1，round35 断言全 1）；repo↔UE 18 文件哈希全同。
- 补提交：`e16be7a` 代码（bp-a Conquest/Hardcore + native options-apply/extra-bool-map + bp-b batch9 Option 46 类）；`213fc4a` tools（levels Pass O coverage/README、gen_options_cpp）；`db77fbb` docs round35（**BP 157 类**、native 123、levels 92/92 Pass O + 共享 Content 1.88GB + navmesh、assets 73.4%）。已 push。
- 累计：BP **157 类**（26 旧 + bp-a 22 + bp-b UI ~109）/ UI 簇 Option 46 类；native implemented 123 / pending ~1,624；levels 92/92 真网格重建 + 共享工程自包含；assets 73.4%。
- 待续：bp-a P0 余 8 类（Capture/Purge GameState + 3 GameMode + Tutorials/Menu/ShowRoom）；native options 复杂体（Modify*/GetGraphicsOptionConfigValue/float/enum SetUserSetting）+ P0 47；bp-b 下一批（full-only 剩余 + LeftPod/RightPod/MatchState 等）；levels nav bounds 修正 + 实体 pass + 寻路验证；assets pb 3,058 / 值级 / VT / glTF 二次导入。
- 队员状态：全部 inactive（12:17 QUOTA 402）→ 19:03 起 lead 逐个唤醒续跑（先探 bp-a 是否还有额度）。

## 00:35-01:50 (2026-12-20) — 社区 PR#2/#3 验收合入（round 36）
- teacateet 新提 PR#2（smoke 报告隔离/模式标记/退出码 + run_smoke.py + 9 单测）与 PR#3（nav_bounds 钳制/加载前 preflight + 16 单测），均基于 db77fbb、文件不相交。
- PR#2: 26df9c8 ff 合入；9/9 单测；UBT exit 0；5 模式 runner 断言全过。runner 抓到既有 lpconfirm AV（SetBrushFromMaterial 在 commandlet+Slate 无渲染器时崩；bisect 证明系 round31-35 既有回归、旧 runner 被 stale 报告掩盖）。
- 修复: 8 个移植 widget 的 SetBrush* 加 IsRunningCommandlet 守卫（621fbf5）；batch8 断言改读新增计数器；run_smoke.py 加 --project/PB_UE_PROJECT（a2b0032）。
- PR#3: rebase 合入 cc04572；16/16 单测；实机 Earth_LOGO_Shot 加载前拦截 0.3s（原卡死 1,073,741,824 tiles）；Warehouse nav 收敛 6388/3673/2414cm（1626 pts/2 outliers）。
- PR#2/#3 已附验收结论并 closed（正文先被误覆盖已恢复原文+追加验收）。
- docs round36 (d803210) 已推。HEAD=d803210，main==origin，工作区干净。
- 经验: UBT merge-obj 缓存不一致曾致假 LNK2001 → 删模块 obj 全量重编；#include 位置/UHT stale 行号坑；smoke 大单函数 + FPO 使 AV 帧归因不可靠 → 用 CKPT/UE_LOG 插桩定位。
- 待续: subagent 额度仍未恢复（bp-a 19:03 探测 402）；quota 恢复后按 LEAD-LOG 续派 5 员。


## 11:53-12:10 (2026-12-20) — PR#4 验收合入（SceneBatch）

- teacateet PR#4「新增 SceneBatch 离线场景批处理工具和巡检示例」：tools/scene_batch/（scene_batch.py 1012 行 + 106 行测试 + README，纯 Python 标准库，Tk GUI + CLI）。
- 功能：批处理 glTF/GLB、展开 EXT_mesh_gpu_instancing（上限 50 万）、贴图/材质槽修复（scene.json 配置：baseColor/metallicRoughness/normal/occlusion/emissive）、离线导航连通性巡检（可行走面 + 检查点分段连通 + XZ 试玩路线）。
- 验收：单测 8/8；--demo 实测 96,991 实例 → GLB 8.23MB（约 1s，exit 0）；navigation=connected、78 可行走面、4 检查点全命中 face。rebase 干净（README 与 PR2 改动无冲突）→ ff 合入 3422480 → push。
- 正对接「BP ISM 96,991 未展开」缺口（levels 导出 ISM → glTF 场景 → SceneBatch 离线巡检，CrossDot 94,949）；转换器是我们侧的后续。
- 安全边界：只运行源码，未使用作者仓库的二进制发布件（PR 附下载链接，未采信）。
- PR#4 已附验收结论并 closed（正文恢复原文+追加验收）。docs d5f1a60 已推。HEAD=d5f1a60，main==origin，工作区干净。
- 待续：subagent 额度未恢复（续派 5 员需用户充值）；ISM→glTF 转换器可由 lead 或 levels 队员做。


## 11:53-12:10 (2026-12-20) — PR#4 验收合入（SceneBatch）

- teacateet PR#4「新增 SceneBatch 离线场景批处理工具和巡检示例」：tools/scene_batch/（scene_batch.py 1012 行 + 106 行测试 + README，纯 Python 标准库，Tk GUI + CLI）。
- 功能：批处理 glTF/GLB、展开 EXT_mesh_gpu_instancing（上限 50 万）、贴图/材质槽修复（scene.json 配置：baseColor/metallicRoughness/normal/occlusion/emissive）、离线导航连通性巡检（可行走面 + 检查点分段连通 + XZ 试玩路线）。
- 验收：单测 8/8；--demo 实测 96,991 实例 → GLB 8.23MB（约 1s，exit 0）；navigation=connected、78 可行走面、4 检查点全命中 face。rebase 干净（README 与 PR2 改动无冲突）→ ff 合入 3422480 → push。
- 正对接「BP ISM 96,991 未展开」缺口（levels 导出 ISM → glTF 场景 → SceneBatch 离线巡检，CrossDot 94,949）；转换器是我们侧的后续。
- 安全边界：只运行源码，未使用作者仓库的二进制发布件（PR 附下载链接，未采信）。
- PR#4 已附验收结论并 closed（正文恢复原文+追加验收）。docs d5f1a60 已推。HEAD=d5f1a60，main==origin，工作区干净。
- 待续：subagent 额度未恢复（续派 5 员需用户充值）；ISM→glTF 转换器可由 lead 或 levels 队员做。


## 12:14-12:40 (2026-12-20) — BP 模板网格解析成功 + 真实几何转换器 v3（d408805 / d7a995f）
- 用户问「引擎内落地能否自动化」→ 答：能，缺的一环是 BP CDO 网格解析 → lead 直接做完了解析器。
- `tools/levels/bp_ism_mesh_resolve.py`：umap.Package 解析 BP uasset（cooked 合并流）；关键坑：export cls 为负数导入索引
  （import_path(-cls-1)）、parse_props 返回 (d, list, end)、导出数据在 uasset+uexp 拼接缓冲。
- 解析结果：Instancing_CrossDot2m_10X10_BP_C → Mesh_St_Env_CrossDot_75cm；Instancing_CrossDotm_BP_Red_C → _1X1。
  即 94,949 个 BP 继承 ISM 实例的网格全部解出（表 ism_bp_mesh.json）。
- ism_to_scenegltf v3：BP 组查表后嵌入 assets 的真实网格 glTF 几何（POSITION/NORMAL/TEXCOORD_0+索引）；
  修复三处：EXT 挂 node 非 mesh、ROTATION=VEC4、每 accessor 独立 bufferView（SceneBatch 不支持 acc.byteOffset）+
  POSITION min/max 自动补算。实测 Tutorial_Combat：SceneBatch 37,513/37,513 展开、GLB 7.18MB、exit 0。
- 意义：BP ISM 离线巡检拿到真实网格；解析表同时打通引擎内 ISM spawn 的依赖（rebuild_in_ue 扩展待做——quota 恢复后 levels 任务）。
- 提交：d408805（converter v3 + resolver）+ d7a995f（docs）。已推。HEAD=d7a995f，干净。


## 13:16 (2026-12-20) — Track B 第一轮完成 85/85，7 张 CrossDot 大户图超时续跑中
- 引擎内 ISM 落地批跑（10 批）：85/92 ok，spawn 15,561（orig 13,789——即 632 可重建网格全量）。
- 缺的 7 张 = BP ISM 大户（Tutorial×5 + Minifarm×2，共 94,949 实例）：单批 1h 超时被杀、无结果文件。
- 已起 B2 续跑：7 张每图一个编辑器会话、超时 5400s（后台 pwsh-339ac5482cbb4c1a）。完成后对账（离线 112,593 vs 引擎内）。


## 12-22 18:55 lead：五人团队复活（额度解除）
- 模型路由验证：zai-coding-cn/glm-5.3-flash，强度 low/high/max 可选；测试子代理 OK（quota-test）。
- 现有队友以存量上下文唤醒（未重置）；新子代理一律显式 provider=zai-coding-cn model=glm-5.3-flash effort=high。
- 派单：levels=材质apply接入6图commandlet产物；bp-b=draft-decoded 375简单类批量转写器；native=154 complex getter（简单池已耗尽实证）；bp-a=650复杂类按P0玩法链；assets=3,132坏资产分类判断（triage）。
- 复活前仓库状态：boundary-re @0ed0427（commandlet final state 已补提交），boundary-fwk @8aefae4；两库 clean+pushed。
- 周末自动化成果详见 docs/STATUS.md round37-38（ISM 94,990部署/nav 5图/resave 100%尝试 89.8% good/bp_chain 724/BoundaryForge.exe）。

## 12-22 19:01 assets：3,132 坏资产 triage 完成（bad_assets_triage）
- 产物：RE/out/assets_work/bad_assets_triage.tsv（3,132 行：asset/cls/reason/verdict/action/cluster/status/note）+ coverage_summary.md（一页）+ tools/assets/bad_assets_triage.py。
- 12 簇 → 放弃 2,729 / 可救 290 / 待定 113。大头：BP/UMG 族 2,303（bp_load_none 1,762 + bp_crash 541 → 放弃，编辑器 load 不了/崩，行为已 bp-a/bp-b C++ 重写）；Anim* 425（Assertion AnimSequence.cpp:2560 → 放弃，用 .psa）；SoundCue 289（可救）。
- SoundCue 实证：SDK base=USoundNode 但 PBGenerated.h:20296 写成 UObject；USoundNode::Serialize 读 FStripDataFlags 2B → 解释 57 vs 59。修复=改父类一行 + 重编后重跑 289；本轮未改共享源（PBGenerated.h 有他人 WIP）。
- 其余：sm_oom 1 可救（保持 cooked，原包 load OK）；niagara 52+niagara_datatable 4、map_build_data 45、particle 4、misc 8 → 待定；vt_texture 1 放弃。

## 19:00-19:15 (2026-12-22) — bp-a 复杂类 batch1：GameState_Capture
- `APBGameState_Capture_BP_C`（10 函数；92 语句 FlowStack 状态机 + ScoringSpree 计时器/动态 widget + ZoneStatus 音效）→ PBCoreRecompGameStateChildren.*；PBGenerated r6（NormalScoring + CheckIsAllZonesCapturedByAlly/Enemy）；UBT exit 0（-ForceHeaderGeneration）+ `-world -lp` smoke RESULT 0 fail（bp-a 16 行全 1）；`PBGameState_Purge_BP_C` 阻塞于 GameplayEventSystem（GESAsyncAction_ListenForGameplayEvent）→ 记录跳过。

## 21:32 (2026-12-22) — levels：6 图 commandlet 产物后处理收官（nav 重跑 + 材质/灯/PlayerStart + 共享工程同步）
- nav 重跑（run_nav6.ps1 → build_nav_in_ue.py，每图独立编辑器会话）：**5/6 recast_found=true 落盘**（Combat 37,510 / Movement 16,134 / Radar 13,507 / Shoot 27,876 / DMTN 28 导航点；Minifarm 空图 preflight 
o navigation volume 跳过，符合预期）。上一轮 nav 是在 RF_Transient 空壳上跑的，本轮在 12-22 20:48 重部署的真 ISM 上重跑并落图。
- 材质/灯/PlayerStart（前任的 apply_cmd_slots_in_ue.py，单会话顺序 6 图）：**6/6 ok**。ISM 94,990 实例 / 26 组件 / 26 材质槽全设（override 2 + mesh default 24，fail 0 skip 0）；灯 28（Combat 12 / Movement 5 / Radar 2 / Shoot 9）+ 灯光属性 159/0 fail；PlayerStart 4（Tutorial 4 图各 1）；DMTN 只有 PBTeamStart×50（PB 玩法类，不在本 pass 范围）；Minifarm 空图。6 张 umap 21:22 全部落盘，Combat umap 二进制复核含 RecastNavMesh + NavMeshBoundsVolume + DirectionalLight + PlayerStart + CrossDot 材质。
- 途中修 1 坑：PowerShell Set-Content -Encoding UTF8 写配置带 BOM → apply 脚本 json.load(utf-8) 模块级崩（无日志、不 quit_editor、编辑器空转到杀）→ 脚本全部 json 读点改 utf-8-sig（与 build_nav_in_ue.py 一致）。
- 共享工程同步：6 umap + Mesh_St_Env_CrossDot_{75cm,1X1}.uasset/.uexp（PBLevels 独有、umap ISM 依赖）→ ProjectBoundary/Content 同相对路径，字节级校验过；材质 Inst_Atest_Prop_CrossDot* 两工程已有无需拷。
- commit 14465c8 已推 origin main（BOM 修复 + tools/levels/README 新增「commandlet 产物后处理」一节 + results_cmd_b3/ 12 份结果快照）。未动 ue/Source/。

## 19:40 (2026-12-23) — bp-a-v3：PR#6 GES 集成完成 + Purge GameState 端口解锁
- **PR#6 集成（lead 审查批准的 teacateet 973 行）**：弃用前任 bp-a-v2 自研 GES 草稿（工作区未提交版，备份 `RE/out/bp-a_work/r41_ges_purge_wip.patch`），`--no-ff` 合并 `83629fa`。merge-base=d39fd2e → 0 冲突（lead 预警的 PBGenerated.h/Smoke 手工合并未触发：基点已含基类大修）。PR 恰好补齐 82162fe 意外带入的 PBRecompGES.h include 悬空。
- 验证：两工程 UBT exit 0；`-world -lp` smoke RESULT 0 fail + `GES event-chain OK broadcasts=5 deliveries=2 payload-checks=2`。一个坑：bp-b 同步 GenSimple 与我方头文件同一窗口落盘 → UHT 中间态误报委托宏错（日志首行 source file added invalidation）；写入停止重跑即绿。共享树多代理并发的既知风险，建议错峰同步 Source。
- **PBGameState_Purge_BP_C（7 函数）已在 PR#6 真 GES 上落地**（`3cb66c1` 已推）：RoundHasStarted 3 监听（KnockedDown/Killed/Rescued，ListenForGameplayEvent + AddDynamic + Activate）→ typed GetPayload → camp 守卫链 → Be*_Purge 挂附音效；TryToProhibit Purge 变体；ProjectBoundary.cpp 补 KnockedDown native tag；smoke 新增 7 断言全 1（started3/killed-chain(pc=1)/rescued-chain/tag-filter 等）。progress.md cb31f5a 已推。
- 遗留：PR#6 GitHub 页面验收评论未留——本机无 gh CLI、无 token 凭据；评论文本见 bp-a-v3 回报，请 lead 代发（不 close）。
- 待续：GameMode_Menu / ShowRoom 受影响类批次（APBPlayerController_Menu / APBGameMode_Menu / APBPlayerController_ShowRoom / APBPawn_ShowRoom / APBShowRoomCameraActor / APBGameMode_ShowRoom）。

## 20:05 (2026-12-23) — bp-a-v3：Menu/ShowRoom 受影响类批次 1 完成（c0e3ae2 已推）
- 3 类端口（PBRecompMenuShowRoomBatch1.*）：PBPlayerController_Menu_BP_C（BeginPlay→Delay 0.2 近似→SetInputMode_UIOnlyEx，Slate 调用带 commandlet 守卫）；PBGameStateMenu_BP_C（CreateFaderWidget/FaderWidgetShow→BlackFader Fade + dispatcher.Clear，顺带激活 E 阶段 FadeOutShowDispatcher TODO）；ABP_PBShowRoomCameraActor_ShowRoom_C（SetCameraMode→DT 行 lerp 旋转/FOV/光圈 + Timeline；Tick→StartRoll 滚转）+ FShowRoomCamDataRow。空壳核验：ShowRoom_PC 0 语句空壳、GameMode_ShowRoom 在 bp_chain、Pawn_ShowRoom 无 BP 子类、GameMode_Menu_BP E 阶段已有。
- smoke：batch1 3 断言全 1 + 全量 RESULT 0 fail(s)。三个脚手架教训已记 progress.md（CreateWidget 拒无玩家 PC→GI 夹具；GetDataTableRowFromName FTableRowBase& 重载是 check(0) 存根→Generic_ 入口；UHT CameraComponent 遮蔽→GetCameraComponent()）。
- 跳过（progress.md 有依赖清单）：PBGameMode_Tutorials_C 草稿无函数体；CapFlag/Conquest/Hardcore 草稿完整但缺 QueryDynamicObjectSpawnStartArrayOfClass + SpawnCarriedObject 两个入口与 BP_PBFlag_C/BP_PBFlagSpawnStart_C 两类——事件面/计分/Zone 数组均已就绪，下批补齐即可。

## 22:40 (2026-12-23) — bp-a-v3：客户端在线栈登录链 port（编译通过、待联调）46e846c 已推
- 新增 `PBOnlineStack.h/.cpp`（1367 行）：手写 protobuf wire + 最小 HTTP/1.1 over ISocketSubsystem + gate 6969 帧收发；FRunnable 链：HTTP GET / 发现 → POST /connectServer → JWT 握手回显 → 主菜单 RPC 批（ack 8 + typed 11）→ 15s QueryPresence 心跳；按需 RPC 队列供 party/lobby/matchmaking 钩子。
- 5 类全面（SDK 无函数面→补委托/属性 + 端口入口）：OnlineSessionClient / AuthManager / PartyManager / LobbyManager / MatchmakingManager（StartUnityMatchmaking 带 MatchmakingRequestorUserId）+ APBGameSession RegisterServer + UPBLogicServerLibrary 帮助 + PB_GameInstance Init/Shutdown 接线（补从未挂接的 ubergraph 295；解析 -LogicServerURL 启链）。Build.cs +Sockets；smoke `--mode online`（-world -lp -online -LogicServerURL=...）。
- **验证**：两工程 UBT exit 0。禁令前联调实跑到：GET / OK → POST /connectServer OK（endpoint=127.0.0.1:6969, gateToken 172B）→ gate connect OK → handshake echo mismatch。静态定位根因=**EncodeRequest 漏了 4 字节 BE 长度头**（服务端 frameReader 判长度非法断连）；已修（SendFrameAll 统一加帧头 + Message 字段始终编码与探针一致），修复后仅编译验证。**按用户禁令未再启动编辑器/客户端/metaserver；待用户发话联调**（起过的 metaserver 已 kill）。
- 过程：`-world` 不带 `-lp` 时 Purge 夹具 CreateLocalPlayer 触发 CommonInput→Slate assert（既有环境约束，online 模式带 -lp）；unity 分块重排暴露 bp-b GenSimple3/4 缺 PBRecompFLPlaySoundFunction.h include → 已补。

## 23:12 (2026-12-23) — bp-a-v3：在线栈联调两小修收口（1baec94 已推，联调 0 fail）
- **首轮联调主链全通**（lead 跑）：ONLINE chain 全 1 + 19 路 RPC + 真票据。按 lead 反馈修两处：
  1. smoke 采样时序：`-online` 块改四阶段（ready→匹配三件套→RequestStop 并轮询 IsFinished→冻结后采样断言）；匹配改走 UPBMatchmakingManager 端口 API。根因澄清：lead 看到的 Saved\PBRecompSmoke.txt 是 22:29 无 SmokeRunId 直跑的旧失败快照，成功报告在 PBRecompSmoke-<uuid>.txt。
  2. Query/Stop 带参：实证 wire 语义 field1=userId(steamid)、field2=ticketId(uuid)（proto 字段名是反的）；新增 EncodeQuery/StopUnityMatchmaking；DecodeResponse 输出 field4=JSONMessage；NotePushFrame 从 CreateTicketServerCall/QueryTicketServerCall JSON push 解析 ticketId/gameServerIP；manager 加 GetTicketId/GetGameServerIP。
  - 顺带修丢帧 bug：ReadFrame 局部缓冲在「一次 Recv 多帧」时丢后续帧（CreateTicketServerCall ticketId push 蒸发→Stop 空参）→ ReadBuf 提为成员持久化 + TryReadFrame/DrainPushes，队列 RPC 应答后 drain 尾随 push 再 signalling。
- **复跑全绿**（干净 metaserver + /api/ds/pool/self seed + 8s 心跳保活）：报告 ONLINE 全 1 + RESULT 0 fail(s)；客户端 15:07:14 取到 ticket=f71d4cf5-…；metaserver `Query user=76561198222833676 ticket=f71d4cf5-… -> found` + `Stop ticket=f71d4cf5-… (released)` ✓。证据：RE/out/bp-a_work/smoke_online_fix3b.log、metaserver_bp-a-v3_joint3.log、Saved/PBRecompSmoke-57f05f3a…txt。
- 备注：queued 票据服务端不披露 ticketId（仅 found 的 Start/Query push 带）→ 无 DS 池时 Stop 只能 unknown；DS 池 TTL 60s，smoke 到 online 段约 90s → 联调需 seed + 心跳保活。跑完已停心跳+metaserver（端口无 LISTENING）。


## 12-23 20:52 lead：Track A（可看冲刺）主要阻塞修复
- 共享工程 Content 发现 2,116 个 ≤16B 坏拷贝（UI/HUD_V3 材质纹理为主，12/14 复制残留）——repak_content 抽取产物是完好的（M_BeHitLock 1,708B 等），按相对路径覆盖修复，0 遗留。
- PBLevels/PBAssets Content 检查为干净（0 坏拷贝）。
- 预期效果：PIE/编辑器的 1,053 个 1 字节坏包报错清零（pie 排行的 P1.5 项），UI 黑屏大幅缓解；malformed-tag 基线错误可能同步减少（部分源于坏包）。
- 工具：RE/out/fix_tiny_content.py（可复用：repak_content 对照共享 Content 修坏拷贝）。

## 21:38–22:15 (2026-12-23) — metaserver-v1：P3/P4 剩余 45 路 RPC 全量补齐（69/69 全绿）

- **验收**：e2e-probe **77/77 行 OK**（**69 路唯一 RPC 路径** + 握手回显 + 4 HTTP + UDP QoS + 2 INFO；0 异常 exit 0）；
pm test **15/15**。日志：RE/out/metaserver_work/e2e_probe_20261223_2212_full.txt。
- **框架**：index.js 新增 P34_RPC Map + handleP34（既有 23 路 if-chain 之后兜底，零改动原分支）。45 路 handler 分 5 批（chat 7+collector 2 / party 7+mission 2 / gameplay 4+store 4 / challenge 2+redeem 2+account 2+feedback 2 / assets legacy 5+mission internal 2+playerdata 4）。
- **schema 原则**：响应字段号未证实 → 空正文回执（proto3 默认值，与 QueryProgress 等既有 ack 同款），不猜字段号编码；请求字段按 proto_schema_strings 声明序推断字段号（P34_strField，只读不写回包）；handler 异常回空正文不杀连接；definitions 懒加载缺表即空表（dt-export-v1 的 149 张已到位：DT_StoreProduct 190 / DT_Challenges 320 / DT_ChallengeSets 319 被真逻辑消费）。
- **真逻辑**：store 购买/RedeemCode 命中 DT_StoreProduct → RewardItemList → Unlocks 解锁；InternalUnlockAll 全解锁；SignIn 每日 streak/total；party 7 路生命周期状态机（Create 真 partyId 登记）；chat 频道状态机；GetDataStatisticsInfoForDGS 复用 GetDataStatisticsInfoResponse schema（StatusCode=0）。
- **顺手修真 bug**：降级模式（无 MatchServer 账号库）connectServer 不记 lastPlayerId → 后续 RPC 全落 "unknown" 会话（改枪/档案/组队/商城/签到）；票据 userId 也恒空（socket.playerId 从未赋值）。修复后 probe 日志 sid=76561198222833676、ticket user= 正确。回归测试新增。
- **commits（均仅 metaserver/，AGPL 边界）**：fe29e87(B1) / 6c01fbc(B2) / 2f49f87(B3) / 8e35c5f(B4) / 6e15a24(B5)。
- **push**：B1-B5 全已推（B5 首推遇 gh-proxy 429，冷却 20s 后重试成功；origin/main == HEAD）。
- 交付：RE/out/metaserver_work/gap_audit.md §7 追加；e2e_probe_20261223_2212_full.txt。


## 12-24 12:12 lead：主线锁定「对局」，规划授权给 lead（用户赴机房）
- 用户指令：主要是对局；后续规划交 lead。
- 路线（lead 规划，Phase 1 立即执行）：
  P1 match-study-v2 对局构成研究（进行中）→ 产出濒死链路 + port 队列
  P2 DS 拉起验证（不依赖 bp 进度）：BOUNDARY_GAME_DIR + spawnRoomDs → 原版 shipping exe -server 拉起 → 监听验证
  P3 port 队列执行（match-study 产出后按 phase 派 bp-a-v3/bp-b-v3）
  P4 客户端进图联调（等 bp-a-v3 在线栈完成 + P3 缺口收敛）
  P5 第一局完整对局：客户端 + DS + GES 事件流动 + 濒死链不崩
- 约束延续：12-23 禁令（不开游戏/编辑器）在用户离场后解除——对局验证本身需要拉起 DS（原版 shipping exe），属主线工作。


## 12-24 12:45 lead：DS 拉起验证 PASS（对局地基 ✓）
- BOUNDARY_GAME_DIR 须指向游戏根目录（内含 Engine + ProjectBoundary，非 ProjectBoundary 本体）——首测传错层级导致 HostedDsEnabled=false。
- 修正后走 metaserver 房间流程：POST /api/rooms（warehouse + Rush_PVE_Normal）→ /start → spawnRoomDs 拉起原版 shipping exe（-server -nullrhi -map=warehouse -mode=/Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Normal_C -port -pve -online=<logic url>）。
- 实测：DS 进程加载原版内容（~1.25GB），TCP 7778 LISTENING ✓（ Shipping 无日志属正常）。测试实例已清理。
- 附注：kill metaserver 会连带终止其 spawn 的 DS（上游把 DS 生命周期绑在逻辑服上）——重启链路时注意顺序。
- 待 match-study-v2 的 port 队列 → bp 线补齐玩法件后：客户端 -match= 进 DS 对局 = 第一次真实对局。


## 12-24 14:50 lead：高峰期停工收尾（用户：高峰先收工）
- 代理全员 inactive（bp-b-v3 round44 中途 429 停在途；native-v2 round43 已交付收官）。
- WIP 保全：branch wip/bp-b-round44（已推送）—— transcribe v4 改 GenSimple1 + GenSimple2-5 新文件；patch 快照 RE/out/wip_bp-b_round44_20261224.patch。
- main = 32640e5（干净）：同步两 UE 工程后 UBT ProjectBoundaryEditor exit=0 验证绿。
- 今日战果：PR#7（在线身份 + DS 保活占位）并入 24/24 绿；对局构成研究三件套（eadbabf）；DS 拉起验证 PASS（原版 shipping exe -server 监听 7778）；P0 濒死链 batch1（native-v2：生命状态机/结构对齐 48B/QuickRespawn/重生闭环/7 组自测）；widget 家族链式 port 在途（WIP）。
- 复工起点：WIP 分支续 widget 家族 round44（先让 GenSimple1 自洽绿 → sync 编译门禁）；native smoke 补交；然后 P0-3 收口 → PIE 濒死用例（需用户在场点 Play）。


### 收尾验证发现（12-24 14:48，待复工修）
- main 同步两 UE 工程后 UBT ProjectBoundaryEditor exit=0 ✓
- 补跑 smoke -world（native batch1 被 GenSimple 竞态挡住的验收）：RESULT 1 fail(s)（报告 PBRecompSmoke-b91a6aa4….txt）
  - 唯一失败：FAIL near-death ZeroHealthInfo payload（PBRecompNearDeathChain.cpp:378，selftest 24 项里 1 项）
  - 定性：impl（:66-71）写 ZeroHealthInfo.ActorInstigator = PawnInstigator；selftest 调 ZeroHealth(FDamageEvent{}, nullptr, C, 0, 10.0f)（PawnInstigator=nullptr, DamageCauser=C）却断言 ActorInstigator.Get()==C → 实现与自测语义不一致（1 行级）
  - 复工修法：按原版字段语义定夺（ActorInstigator 存 PawnInstigator 还是 DamageCauser），改 impl 或改 selftest 调用/断言，重跑 -world 至 0 fail


## 12-24 12:20 lead：完整对局流程真值确立 + 派单 travel-to-DS/ShowRoom
- 真值：12-16 原版会话实录完整梳通（393 行）。超级完整流程 = 登录链 → 主菜单批 → 匹配(ticket found) → 【客户端↔DS 直连对局，服务端日志盲区】→ 退局 → InShowRoom 改枪(UpdateWeaponArchive 全家桶) → InShootingRange 打靶 → 回 InHall → **反复重新 Start Matchmaking（原版行为确认：会继续匹配，且票据 found 后客户端先去 ShowRoom/打靶再重匹配）** → 会话重连循环。
- 关键缺口重排：④ travel-to-DS（票据 found 后客户端进对局的 travel 逻辑——未实现）；⑤ ShowRoom 改枪流（客户端 UI 未 port，服务端 UpdateWeaponArchive 已实现）；⑥ InShootingRange 打靶。
- 派单：bp-a-v3（glm5.3f-high）= travel-to-DS + Presence 状态机（InHall/InMatching/InShowRoom/InShootingRange 流转）+ ShowRoom 菜单（协同 bp-b-v3 的 widget 转写器）。
- 用户已解禁游戏启动（12-24 回到机器旁）：联调可起客户端/编辑器/DS，但启动前告知 lead。

## 17:20 (2026-12-24) — levels：DMTN 玩法实体 spawn 完成（PBTeamStart×50 + PBTeamStartZone×2）
- stub 确认：PBGenerated.h 13839 APBTeamStart:APlayerStart / 13866 APBTeamStartZone:AVolume 两工程逐行一致，无需补声明、无需改 ue/Source/；load_class(/Script/ProjectBoundary.<cls>) 直接可用。
- apply_cmd_slots_in_ue.py 扩 spawn_native_ents pass（kind=other + cls 前缀 → native 类路径；set_props 增强：/Game|/Engine 引用 load_asset 解析、PersistentLevel 内联引用与 "None" 跳过并计数 prop_skip、str 数组直设 Tags）。
- 实跑（单图重跑，skip_existing 保护其余 5 图）：**native=52/52（clsfail 0 / spawnfail 0）**；props set=175（Radius×50 + InitialOwningCampID×25【队伍归属】+ VelocityCurve×50 + Tags×50）/ skip=100（Spline/CapsuleComponent 内联引用）/ unknown=150（编辑器项 GoodSprite/BadSprite/SpawnCollisionHandlingMethod）/ fail=0。
- 补资产：StartSpotCurve.uasset/.uexp（VelocityCurve 引用的 cooked CurveFloat，两工程原本都缺）从 repak_content 补拷 PBLevels + 共享工程；加载解析成功（否则会落 skip 而非 set）。
- 落盘复核：DMTN umap 18.7KB→95.1KB，二进制含 PBTeamStart×50/Zone×2 导出 + StartSpotCurve 引用 + RecastNavMesh（nav 保持）；已同步共享工程（3 文件字节校验过）。
- 已知缺口（如实记录）：PBTeamStartZone 原为纯 brush volume，export JSON 未导出 brush 几何（props 全空）→ 落图 actor 为默认空 brush，含容判断若依赖 brush 会失效——留 PIE 验证；Spline/CapsuleComponent 为原图内联组件引用无法跨图解析。
- commit c8f470d 已推。未动 ue/Source/（工作区 4 个 Source 改动是 native 线在飞工作）。

## 12-24 17:2x native-v2：round43（P0 濒死链）+ round44（P1 救援链/换弹面）双批落地，-world/-lp smoke 全绿
- round43（649e708…a34eecc）：APBCharacter 生命状态机（ZeroHealth/BeKilled/Client RPC/OnRep + GES KnockedDown/Killed 广播）、FPBBeDisabledInfo 48B 对齐、UPBArmorManagerComponent.OnRep_BeDisabledInfo、QuickRespawn face 5 函数、重生闭环 ServerQuickRespawn→ClientRestartAtStartSpot→ClientReadyAtStartSpot；smoke 7+24 断言。
- round44（9615fe4…）：救援链 6 函数（GetRescueOther/BeingRescued Percent+EscapeTime——计时器数学与 QuickRespawn 同族 33B/56B 精确 port；EndBeingRescued 契约；AllowRescueOther 规则门）+ 换弹面（GetReloadSkippable 32B 精确/OnReloadFinished 40B/FWeaponState.bReloadSkippable 补字段）；GetWeaponSlotPartMap 0x884DC0 确证为 FScriptArray Reset helper（callee 误配，tracker 注记）。
- 顺带修 bp-a r41 回归（Purge LP-leg world 模式 CreateLocalPlayer 撞 Slate，a247db0）+ bp-b transcribe v4 遮蔽根因（4331b8c）+ GenSimple1-4 include/成员配对修复 + 在途 SetFloatOption 块 extern 补齐（仅工程侧）。
- 验收：UBT 双工程 exit 0；smoke -world **RESULT: 0 fail(s)**（near-death 24/24、rescue-weapon 14/14、getters 52/52、complex 15/15、r33/34/35 全过）；smoke -lp **RESULT: 0 fail(s)**（LP 真实链全 1）。编辑器 exit=1 = malformed-tag 基线。tracker +9 行（7 implemented / 2 注记）。PIE 濒死用例留 lead/pie-v2（match-study §5 R4）。


## 12-24 18:40 lead：-game 真实对局链路 —— 打通到 DS 握手（OutdatedClient 是下一关）
- 修 3 个 bug（已提交）：①PBOnlineStack.cpp:518 *PBOnlinePresenceName(From) 多解引用 → UE_LOG %s 把 TCHAR 当指针 → AV 0x7ff800000049（3 次 crash 真凶，非抽象类 ensure）→ 修后 online smoke 全绿：presence-cycle=1 travel-ready=1；②KINDA_SMALL_NUMBER 拼写（round45 曾编不过）；③zone-capture 自测接线 2 处（绑 EM->ActiveCapturableZoneEvent；completion 从 1.0 起 2 tick 翻转）
- -game 真实链路三修：GameInstanceClass=PB_GameInstance_C（ini，之前没配 → 用引擎默认 GI 无在线链）；ExecuteUbergraph_PB_GameInstance 的 ReceiveInit 自递归（栈溢出）→ 去掉 L_245 的 ReceiveInit() 调用
- **里程碑**：-game 客户端全链跑到 travel——登录/握手/batch19/InMatching/ticket found(ds=127.0.0.1:7777)/ClientTravel TRAVEL_Absolute → **连上 DS 收到 NMT_Upgrade**：OutdatedClient（FNetworkVersion checksum 6289939 与 retail DS 不一致）
- 下一关：对齐 FNetworkVersion（GetLocalNetworkVersionOverride 返回 DS 期望的 CRC32；或用 -networkversionoverride）。已试 UDP 代理嗅 NMT_Upgrade 包（未完成，脚本 RE/out/udp_sniff_proxy.py 留下次）
- 现场清理：UE/DS/node 全停。main=0d34e5b（push 遇 gh-proxy 429，稍后补推）


## 12-24 19:15 lead：netver 通关（OutdatedClient 过）→ 新门 Illegal platform user（UniqueId 是 NULL OSS 主机名）
- netver-v1 (dsv4f low) 交付 25bf27b：DS 期望版本 3840913678 (0xE4EFB10E) 经 UDP relay 抓 NMT_Upgrade 逐 bit 解出；客户端模块 startup 绑 FNetworkVersion::GetLocalNetworkVersionOverride 返回它 → OutdatedClient 消失，DS 回 Challenge → 客户端 NMT_Login → DS 回 NMT_Failure "Illegal platform user"（PreLogin 平台用户校验）。
- lead 继续：在 UPB_GameInstance_C 里 override GetOnlinePlatformName() → Steam，嗅包确认 Login 的 OnlinePlatformName 已是 'Steam'（RE/out/netver/runs/after_platform_override2）——但仍 Illegal platform user → 卡的是 UniqueId（仍 NULL OSS：typeHash=1，内容=主机名 feimao-…）。
- 尝试启用 Steam OSS：uproject 加 OnlineSubsystem/OnlineSubsystemSteam 插件 + DefaultEngine.ini DefaultPlatformService=Steam / SteamDevAppId=1364020 + steam_appid.txt → 日志 'OSS: TryLoadSubsystemAndSetDefault: LoadSubsystemModule([Steam]) failed' → 仍 NULL OSS。
- 反汇编 retail PreLogin（0x141639D90）：先比一个运行时全局 FString(0x145C76950, BSS)，不等→Illegal platform user；然后 match 状态门（Match is over! / The Match has started）；还有 'Illegal platform user ID' 字符串。compare 的 arg2 推测是 Address 或 platform 名，未定论。
- 下一步：让 UniqueId 变 Steam 型——(a) LocalPlayer->SetCachedUniqueNetId(FUniqueNetIdSteam)（需构造 Steam 型 UniqueNetId）(b) 修 Steam OSS 模块加载失败。


## 12-24 19:5x steamoss-v1 + uniqid-v1：Steam OSS 起来 + 过 "Illegal platform user" / "incompatible_unique_net_id" → 收到 NMT_Welcome（下一关 = PackageMissing 地图）
**最终通到 `LogNet: Welcomed by server (Level: /Game/Maps/EA/Domination/Warehouse/Warehouse, Game: /Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Normal...)`（uniqid_v6_sss / uniqid_v7_default）；之后卡客户端 Content：`Travel Failure: [PackageMissing]: /Game/Maps/EA/Domination/Warehouse/Warehouse`（不是握手）。**

### 1) `LoadSubsystemModule([Steam]) failed` 根因（steamoss-v1）
- `IOnlineSubsystem::IsEnabled("Steam")`（OnlineSubsystem.cpp:295）读 **`[OnlineSubsystemSteam] bEnabled`**（plain section）；`BaseEngine.ini` 里它 = false。之前只写了 `[/Script/OnlineSubsystemSteam.OnlineSubsystemSteam] bEnabled=true`（另一个 section）→ IsEnabled=false → LoadSubsystemModule 连 LoadModule 都没调就返回 nullptr。
- 修（项目 `C:/UEProjects/ProjectBoundary/Config/DefaultEngine.ini`，已同步 repo `ue/DefaultEngine.ini` + `ue/ProjectBoundary.uproject` 的 OnlineSubsystem/OnlineSubsystemSteam 插件项）：
  `[OnlineSubsystem] DefaultPlatformService=Steam`；`[OnlineSubsystemSteam] bEnabled=true / bUseSteamNetworking=false / SteamDevAppId=1364020`。

### 2) 修好后第二坑：bUseSteamNetworking 默认 true → IpNetDriver 绑 SteamID 失败（steamoss-v1→v2）
- 日志：`Tried to bind address with protocol Steam to a socket with protocol IPv4` / `Could not create socket for bind address 76561199016105372` / `TravelFailure: PendingNetGameCreateFailure`。旧 Steam P2P socket 层覆写了默认 ISocketSubsystem，其 GetLocalBindAddresses 返回本机 SteamID，而 IpNetDriver 用 IPv4 socket bind。
- 修：`[OnlineSubsystemSteam] bUseSteamNetworking=false` → 回到平台 IPv4 socket；`Created socket for bind address: 0.0.0.0`，连接正常。
- 修后日志确认 Steam OSS：`OSS: Creating online subsystem instance for: Steam` → `STEAM: Steam User is subscribed 1` → `[AppId: 1364020] Client API initialized 1` → `TryLoadSubsystemAndSetDefault: Loaded subsystem for module [Steam]`；Login 变 `UniqueId=Steam 型（typeHash 3, 76561199016105372）` + `OnlinePlatformName='Steam'`。

### 3) `Illegal platform user` 真判据 = NMT_Login Options 必须含 `PlatformUniqueNetIDJsonString`（steamoss-v1）
- DS PreLogin override 0x141639D90（xref 0x141639DD2）：`FString Temp=Options; if (TokenContains(Temp, G)) allowed; else ErrorMsg="Illegal platform user"`。G = 全局 FString @ DS RVA **0x5C76950**；用 ReadProcessMemory 实读 DS 内存 = `'PlatformUniqueNetIDJsonString'`（steamoss_probe.py）。
- 客户端真实产生者：`ULocalPlayer::GetGameLoginOptions()` 覆盖 = exe 0x1416674A0：`FString::Printf("%s=%s", "PlatformUniqueNetIDJsonString", value)`；value 由 0x1433E1AD0 拼 `Platform:UniqueId`。我们的 -game 用默认 ULocalPlayer → 无此 option（旧 RequestURL 只有 `?Name=...`）。
- 修（uniqid-v1，PBOnlineStack.cpp PumpTravel）：ClientTravel URL 追加 `?PlatformUniqueNetIDJsonString=Steam:76561198222833676`（env `PB_PLATFORM_UNIQUEID_JSON` 可覆盖）→ RequestURL=`?PlatformUniqueNetIDJsonString=Steam:...?Name=...`，`Illegal platform user` 消失。

### 4) 新门 `incompatible_unique_net_id` → **DS 默认 OSS 名 = `SSS`**（uniqid-v1；steamoss-v1 定位到引擎判断）
- 报错来自引擎 `AGameModeBase::PreLogin`（GameModeBase.cpp:636）：`!UniqueId.IsValid() || UOnlineEngineInterface::Get()->IsCompatibleUniqueNetId(*UniqueId)`；后者 `UniqueId.GetType() == IOnlineSubsystem::Get()->GetSubsystemName() || CompatibleUniqueNetIdTypes.Contains(...)`。
- 实测（PB_UNIQUEID_TYPE env 扫，wire=TypeHash_Other+TypeString）：Steam / NULL / Official / MCP / LIVE / EOS / TENCENT / OnlineSubsystemOfficial / OnlineSubsystemSSS 都 incompatible；**只有 `SSS` 过**（exe 字符串里的 `OnlineSubsystemSSS` 是 config section 名，子系统名就是 SSS）。
- => UniqueId 用 FUniqueNetIdString(76561198222833676, type "SSS")（uniqid-v1 的 PBSteamLoginId 默认已改 SSS）。
- DS 不读磁盘 Config：在 RE/work/game/ProjectBoundary 的 Config/*、Saved/Config/WindowsNoEditor/* 写 DefaultPlatformService=Steam + CompatibleUniqueNetIdTypes=Steam 均无效（shipping DS 无视或读 pak）。

### 5) 通过后
`Welcome`（Level=/Game/Maps/EA/Domination/Warehouse/Warehouse）→ `Travel Failure: [PackageMissing]` → 客户端缺该地图包（-game 工程 Content 没有此图）。下一步：客户端 Content 补图 / 让 DS 用客户端有的图（服务端 -map=warehouse 但下发的 URL 是 /Game/Maps/EA/Domination/Warehouse/Warehouse）。

### 证据/文件
- 报告：`RE/out/netver/STEAMOSS-REPORT.md`；脚本：`steamoss_probe.py`（含 DS 内存读全局字符串）、`decode_login_steam.py`（解 Steam/TypeHash_Other 的 Login）。
- runs：`steamoss_v1`（LoadSubsystem 失败→修 bEnabled 后 Steam OSS 起、socket 绑 SteamID 失败）、`steamoss_v2`（bUseSteamNetworking=false，Login=Steam 型，Illegal platform user）、`uniqid_v2b`（加 option → incompatible_unique_net_id）、`uniqid_v3/v4_null/v5_*/v6_*`（DS config & type 扫描）、**`uniqid_v6_sss` / `uniqid_v7_default`（Welcomed by server）**。
- repo 改动：`ue/DefaultEngine.ini`、`ue/ProjectBoundary.uproject`（steamoss-v1 同步的 Steam OSS 配置）+ ue/Source 的 PBOnlineStack/PBSteamLoginId（uniqid-v1）。

### uniqid-v1 补充（commit `f4802e1`，已 push；RE/out/team/LEAD-LOG.md 另一份 stale 副本曾单独追加，以下为权威记录）
- **commit f4802e1**（main，已 push）：新增 `ue/Source/ProjectBoundary/PBSteamLoginId.h`、`PBSteamLoginId.cpp`；改 `ue/Source/ProjectBoundary/PBOnlineStack.cpp`。已同步 `C:\UEProjects\ProjectBoundary\Source\ProjectBoundary\`，UBT 5/5 exit 0（`RE/out/uniqid/build_v4.log`）。
- **终验 run：`RE/out/netver/runs/uniqid_v7_default/`（未设任何 env，默认配置）**
  - `PBOnline: Login UniqueId override (CachedUniqueNetId): [type=STEAM contents=76561199016105372] -> [type=SSS contents=76561198222833676]`
  - `PBOnline: TRAVEL -> 127.0.0.1:17778?PlatformUniqueNetIDJsonString=Steam:76561198222833676 (...)`
  - NMT_Login 解码：`UniqueId flags=0xFD (typeHash=31 TypeHash_Other, IsEncoded=1, IsPadded=1)`；`UniqueId type='SSS'`；`contents='76561198222833676'`；`OnlinePlatformName='Steam'`；`RequestURL='?PlatformUniqueNetIDJsonString=Steam:76561198222833676?Name=InvalidOSSUser'`；bytes consumed 920/920。
  - DS 回：`LogNet: Welcomed by server (Level: /Game/Maps/EA/Domination/Warehouse/Warehouse, Game: /Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Normal...)`；随后 `Travel Failure: [PackageMissing]`（客户端缺图，下一道门）。
- `RE/out/netver/decode_login.py` 已补 `IsEncoded/IsPadded`（uint8 size + packed nibble → hex，padded 去首字符），并保留原 TypeHash_Other/TypeString 支持；修后 uniqid_v1/v2b/v6_sss/v7_default 均可完整解码。
- 证据：`RE/out/uniqid/build_v1..v4.log`、`run_uniqid_v7_default.out`；`RE/out/netver/runs/uniqid_v1`（Steam 型 UniqueId、无 option → 仍 Illegal platform user）、`uniqid_v2b`（加 option → incompatible_unique_net_id）、`uniqid_v3`/`uniqid_v4_null`（DS 磁盘 config 无效）、`uniqid_v5_*`/`uniqid_v6_*`（type 扫描）、`uniqid_v6_sss`/`uniqid_v7_default`（Welcomed）。
- 收尾：GAME_DIR 里试写的 4 个 DS config（`RE/work/game/ProjectBoundary/{Config,Saved/Config/WindowsNoEditor}/{Engine,DefaultEngine}.ini`）已删除恢复原状；`ue_run.lock` 已释放；无 UE/DS/node 残留进程。


## 12-24 20:1x mapgate-v1：-game 客户端地图内容门打通（Warehouse 主图+原路径子图）；下一门 = 客户端缺 /Game/... 零售 BP 类

**成果：`Travel Failure: [PackageMissing]` 消失；客户端能加载 DS Welcome 指定的 `/Game/Maps/EA/Domination/Warehouse/Warehouse`（LoadMap 0.83s，Art_OP + SEQ 子图加载，世界 up for play）。但还没进对局**：服务器随后回放 25 个 actor 频道，客户端因缺 `/Game/...` BP 包全部 `SerializeNewActor failed`，~0.2s 后服务器下发 close → `ConnectionLost` → 回 Entry。下一门 = 客户端 Content 缺零售 BP 资产（或把 net 路径重定向到 native recomp 类）。细节：`RE/out/team/mapgate.md`。

### 原版主图是什么（umap.py 解析 retail cooked `Warehouse.umap` 9,222B + `.uexp` 32,297,501B）
- **Blueprint 地图**（非空容器）：World + PersistentLevel（**无 placed actor**）+ LevelScriptActor `Warehouse_C`（ubergraph：ReceiveBeginPlay/EndPlay/OnResolutionSettingApply）+ WorldSettings（DefaultGameMode=BP_PBGameMode_Rush_PVE_Easy）+ FlyingNavigationData。
- **streaming 引用 = 组合方式**：2×`LevelStreamingAlwaysLoaded` = `.../Warehouse_Art_OP`、`.../SEQ/Warehouse_Sequence`；4×`LevelStreamingDynamic` = `.../WarehouseT_MODE_Rush`、`.../Warehouse_MODE_Rush_PVE_{Easy,Normal,Hard}`（WorldAsset 都是 `/Game/Maps/EA/Domination/Warehouse/...`）。
- `Warehouse_C` import 表**没有 LoadStreamLevel**：只调用 `PBWorldManagerV2.FinishLoadSubLevel`、`PBOptions.RegisterOptionApplyers`、分辨率选项/ConsoleCommand → 主图无玩法逻辑；动态 MODE 子图加载由 native `PBWorldManagerV2`/GameMode 驱动，level BP 只做「子关卡加载完成上报+选项」。DS 启动日志确认它强制加载上述全部流送层，`Warehouse_MODE_Rush_PVE_Normal` 是本局 MODE。重建的 7 张子图彼此无引用（Art/MODE/SEQ 独立），所以只需要主图 + 子图原路径。

### 做了什么
1. **7 张子图重建到原版路径** `Content/Maps/EA/Domination/Warehouse/...`（Art、Art_OP、T_MODE_Rush、MODE_Rush_PVE_{Easy,Normal,Hard}、SEQ/Warehouse_Sequence）：`make_rebuild_config.py --only Warehouse --prefix /Game/Maps --prefer-original-mesh --apply-materials --remap mesh_remap.tsv --mesh-defaults mesh_default_materials.json --results-subdir rebuild_ea --no-skip-existing` → `rebuild_in_ue.py`，7/7 ok（44s）。Art_OP=471 SM + ISMC 18组/1157实例 + 125 灯 + 899 props + nav；Art=394 + ISMC 18组/1145 + 121 灯 + 887 props + nav；MODE/SEQ 空图（F1 空骨架，原本只有 PBTeamStart/WSWaypoint 等实体）。（`--prefix` 必须是 `/Game/Maps`，rel 自带 `EA/...`；填 `/Game/Maps/EA` 会变 `EA/EA`。）
2. **修 `tools/levels/rebuild_in_ue.py`**：`PBDeployISMBPLib.PBDeployISMInstances` 签名已变成 `(FString MeshPath, json)`（`PBDeployISMBPLib.h`），旧代码传 UStaticMesh → `Nativize: Cannot nativize 'StaticMesh' as 'String'`，17 个 ISMC group 全失败。改为先传 path 字符串、TypeError 回退对象；重跑 OK。
3. **新主图** `tools/levels/make_warehouse_main_map.py`：`new_level('/Game/Maps/EA/Domination/Warehouse/Warehouse')` + `EditorLevelUtils.add_level_to_world` 加 6 张子图（2 AlwaysLoaded + 4 Dynamic，与零售一致；`set_current_level_by_name('Warehouse')` 后 `save_current_level()`）→ 10,655B 编辑器图；复核 6 个 WorldAsset = 原路径。
4. **原路径是必须的（引擎依据）**：`UNetConnection::UpdateLevelVisibilityInternal`→`ValidateLevelVisibility`：客户端上报的可见关卡包名服务器不存在 → `Close()`（NetConnection.cpp:1139）。v1 子图在 `/Game/Maps/LevelsRebuilt/...` 也能 Load（2.31s）但仍被 close；v2 换原路径后 0.83s 加载且无 level 相关错误。

### 实测证据（`RE/out/netver/runs/mapgate_v2/`；v1 在 mapgate_v1）
- client：`Welcomed ... Level: /Game/Maps/EA/Domination/Warehouse/Warehouse` → `LoadMap: 127.0.0.1:17779/Game/Maps/EA/Domination/Warehouse/Warehouse?...` → `RequestLevel(...Warehouse_Art_OP)` / `RequestLevel(...SEQ/Warehouse_Sequence)` → `Bringing World /Game/Maps/EA/Domination/Warehouse/Warehouse.Warehouse up for play` → **`LogLoad: Took 0.833134 seconds to LoadMap(/Game/Maps/EA/Domination/Warehouse/Warehouse)`**；**无 PackageMissing**。
- 随后：`Failed to load '/Game/Blueprints/Pawns/PlayerController_BP'` 等 13 个包（`PlayerHUD_BP`、`PBPlayerState_BP`、`PBGameState_Rush_BP`、`BP_PBGameMode_Rush_PVE_Normal`、`PBCharacter_BP_Medic`、`WP_GSW_CAR`、`WP_GSW_MSP`、`PB_BurstVehicle_BP`、`PSXBaseHeatDetector_BP`、`PBMedStationLauncher_BP`、`BasicKnife`、`CatchingModule_BP`）→ 25 个 channel `SerializeNewActor failed` → 12.05.51:050 服务器 close bunch → `NetworkFailure: ConnectionLost` → `Connection failed; returning to Entry`。
- DS：`Streaming level loaded: Warehouse_Art_OP` 等 + `Server is now listening` + `HEARTBEAT PlayerCount = 2` + `BRT-BOT-POD/KIT`（Join 被接受、机器人入场；不是握手/登录被拒；无 NMT_Failure）。
- 地图加载期间另有 ~9 个材质/贴图缺包 warning（`Tex_Env_ORME_SKins_pack_10`、`GRiver/SpaceShuttle/Mat_Metal`、`MatBP_MeshDecalNormal`、`HUD_V3` 等），不挡加载，后续渲染要对账。

### 下一门候选（未做）
- A. 补零售 BP 资产：`repak_content/ProjectBoundary/Content/{Online(0.5MB),Blueprints(51MB),Gameplay(0.6MB),UI/PlayerHUD_BP...}` 按原路径拷进 project Content（cooked BP 在 editor -game 能否加载、native UFUNCTION/父类闭包是否齐 → 未验证）。
- B. `[CoreRedirects]` PackageRedirects/ClassRedirects：`/Game/...` BP 包/类 → `/Script/ProjectBoundary.<同名 native recomp 类>`（`APBGameState_Rush_BP_C`/`APBPlayerState_BP_C`/`APlayerController_BP_C`/`APBGameMode_Rush_BP_C` 等已存在）；PackageMap 对 package GUID 走 async load（AsyncLoading.cpp:5722 有 Type_Package redirect，但回调 key 待实测）；未验证。
- 之后还有：本地 PC 生成 → `ServerUpdateLevelVisibility` → 客户端动态子图加载（`UPBWorldManagerV2` 是空壳 stub、无 FinishLoadSubLevel；主图里 4 个 Dynamic 条目在，`LoadStreamLevel` 可按名找到）→ HUD/角色/武器 → 玩法状态机。

### 文件/复现
- 提交：新 `tools/levels/make_warehouse_main_map.py`；改 `tools/levels/rebuild_in_ue.py`（ISMC 签名兼容）。
- 工程侧（不进 git）：`C:\UEProjects\ProjectBoundary\Content\Maps\EA\Domination\Warehouse\{Warehouse.umap(新主图), 6子图, SEQ/...}`；`LevelsRebuilt` 旧 92 图未动；Content 其它未动。
- harness：`RE/out/netver/mapgate_run.py`（netver_capture copy：terminal 忽略 Entry LoadMap/Game class；`--settle`；`mapgate_v2 --mode direct --settle 40`）。
- 构建证据 copy 在 `RE/out/netver/runs/mapgate_v2/evidence/`（mapgate_build.log / rebuild_ea_run.log / rebuild_ea/*.json / ue_*.log / 探针）。
- 注：`run_ue_python.ps1` 需 `UE427_ROOT=C:\Users\33735\Epic Games\UE_4.27`、`PB_UE_PROJECT=C:\UEProjects\ProjectBoundary`（本机 `$env:ProgramFiles` 为空）；`tools/levels` 的 rebuild 结束时 wrapper 用 WatchLog 杀进程。UE/DS/node 已全部清理。


## 12-24 20:20–20:38 bpassets-v1（路线 A：零售 BP 包按原路径拷入 Content）— ⏸ 已按 lead 指示暂停（用户真人实测）
状态：未持有 `ue_run.lock`；无 UE/DS/meta 进程；只改 Content + `tools/uasset_parse.py`，未碰 ini/Source。详情：`RE/out/team/bpassets.md`。
**一句话**：零售 cooked BP 在 editor -game **能加载/反序列化**（不再 13 包全 Failed to load），但 25→**9** 个 actor channel 仍 `SerializeNewActor failed`；v4 随后 20:37:22 在 `UStaticMesh::PostLoad (StaticMesh.cpp:5242)` 里 `EXCEPTION_ACCESS_VIOLATION 0x8` 崩溃（client 自挂，DS 未 close）。另有 native 重编译父类 CDO 模板冲突：`PBCharacterMovement CharMoveComp`（native 是 CharacterMovementComponent）、`PBPathFollowingComponent PathFollowingComponent`。
改动：
- 拷 13 seeds + 完整 import 闭包（修正解析器后 2548 包）：新拷 4672 文件 972.5MB，0 覆盖；清单 `runs/bpassets_v1/copied_manifest.json`。
- 发现工程原有 856 个“有 uasset 缺 uexp/.ubulk”的残缺包（uasset hash==retail）；对 hash 相同者补 846 文件 229.4MB（+closure 内 233 文件 81.5MB）；21 个 hash≠retail 的未动。清单 `copied_sidecars*.json`。
- `tools/uasset_parse.py`：修 `read_imports` FName index 0 误当 "None" 的 bug（漏父包 import；闭包 2228→2548）。
runs（`RE/out/netver/runs/`）：
- v1 20:20：WBP_InGameHUD 有 uasset 无 uexp → Serialization Error 模态框 → 20:21:24 AsyncLoading.cpp:7963 `Seeked past end of file ... WBP_InGameHUD.uexp (1676/1671)` 崩。
- v2 20:23（+233 sidecar）：依赖加载推进到 UI/SocialSystem，停在 `S_TextStyle_Bold_20`（预存 uasset 缺 uexp）→ 静默挂起，50s 被杀；0 net 错误。
- v3 20:25：13 包全 `GetObjectFromNetGUID: Failed to resolve path`、无 BP 加载尝试；**当时 20:25:16 `DefaultEngine.ini` mtime 被 redir-v1 改过（client 20:25:17 启动）→ 疑似 ini 竞争/重定向；此 run 视为污染**。
- v4 20:36（+846 sidecar，ini 内容 plain 无 CoreRedirects）：LoadMap 1.336121s，BP 加载上千包；Failed to load 158（`/Script/GameplayEventSystem`×75、`/Script/UMGSlot`×38 + 约 40 个 `/Game` `_N` 子对象/音效/特效，如 `VF_RandomNoise_01_90`、`Tex_UI_Image_InGameHUD_NewTargetAnimation_1`、`GSW_MP43_Fast_Reload_*`、`NSIC_*_Vision_*`）；SerializeNewActor failed **9**（ch 2,3,4,6,7,8,9,10,11）；GetObjectFromNetGUID 13 次/6 包：PlayerController_BP、PlayerHUD_BP、PBPlayerState_BP、PBGameState_Rush_BP、BP_PBGameMode_Rush_PVE_Normal、PBCharacter_BP_Tank。20:37:22.384 崩于 `FNetGUIDCache::GetObjectFromNetGUID ← LoadPackage ← EndLoad ← UBodySetup::PostLoad ← UStaticMesh::PostLoad`（AV 0x8，client rc=3），无 ConnectionLost。
- 结论：路线 A 的瓶颈 = native 父类 CDO 模板冲突 + 缺包（含 `/Script/GameplayEventSystem`、`/Script/UMGSlot`）+ 某 StaticMesh PostLoad 崩溃；尚未到“spawn 成功/蓝图 ubergraph 执行”。
- 恢复后先做干净 config 对照重跑、用 UE Python 单载 `PBCharacter_BP_Tank` 等定位崩溃 mesh；回滚按 manifest 删。
