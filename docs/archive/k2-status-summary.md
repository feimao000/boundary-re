# K2 重写 · 现状总结与讨论稿（2026-12-18 23:5x）

> 对象：native 占位真实化马拉松（goal-53f6060a，已 complete，19/19 轮）
> 团队：Agent Teams 已开（Lead + 6 名队员：onconfirm / killcam / popup / fname / pie / misc），共享任务板 task-1..8。

## 一、现在到哪了（一句话）

K2 重写 F 深水区（8 个 stub 类全收尾、PlayerController_BP 46/46 entry、-lp 真 LocalPlayer 链）
之后，又完成了一轮 native 占位真实化：**17 个 native 占位按反汇编还原实现**，
每项带 smoke 行为断言；四模式回归全绿；剩 40 个 TODO 占位已分类标边界。

## 二、native 马拉松成果（17 个）

| 函数 | native | 要点 |
|---|---|---|
| UnBindGameInputComponetKey | 0x15C9C30 | 删 ActionName=="Scoreboard" 的 ActionBindings |
| GetCurrentActivateInputDevice | 0x16971D0 | bOnlyGamepad && Keyboard → XboxController(2) |
| SaveGameData | 0x86AFF0 | `ret 0` 空函数 |
| GetOnDeathWidget | 0x15B0EA0 | return OptionWidget.Get() @0x7b4 |
| PushInGameMenu | 0x172CDF0 | MainMenuLayout→InGameMenuStack→AddWidget |
| UpdateGameServerJoinability | 0x164CB50 | bool field 0x418 := arg |
| GetAimingRatio | 0x1562D50 | HandsState 5..7 && weapon → weapon->AimingRatio |
| GetCurrentWeapon | 0x17BA810 | return CurrentWeapon |
| GetAirTightness | 0x17BA400 | DNC ? AirTightness : 80 |
| GetMaxAirTightness | 0x17BAD50 | DNC ? max(*ptr,0) : 80 |
| GetAirTightnessPercentage | 0x17BA440 | DNC ? factor*AirTightness : 1 |
| GetWeaponPartMgr | 0x1887B20 | return WeaponPartMgr |
| GetPartMesh1P | 0x1797910 | return Cast<UMeshComponent>(PartMesh1P) |
| GetPBCharacter | 0xCA5070 | return PBCharacter |
| ContinueToPlayCurrentBGMusic | 0x1751040 | fade state ops |
| PauseCurrentBGMusic | 0x1771F60 | fade state ops |
| HandleLeaveOptionList | 0x16CDAB0 | = TrySave 尾跳别名 |
| IsInCharacterLifeStatus | 0x156B8F0 | CharacterLifeStatus == InStatus |

（实际 18 行因为 HandleLeaveOptionList 是 jmp 到 0x16F88E0；总计 17 个函数新実装。）
为字段缺失补进 PBGenerated 的字段（名字按语义猜）：bGameServerJoinable、AimingRatio、MaxAirTightnessPtr、
AirTightnessPercentageFactor、WeaponPartMgr、CurrentBGMusicFadeVolume/Speed、BGMusicFadeFlags。

## 三、验证（实测）

- 每轮：UBT exit 0 + `-world` smoke RESULT 0 fail + `WORLD native-roundN …=1` 断言。
- round 17 四模式（同一构建）：default / `-world` / `-world -pcr` / `-world -lp` 全 RESULT 0 fail。
  （exit=1 是既有 Content malformed-tag 基线；-lp 行全 1；旧边界行不变）
- 历史：round21 最后 commit f9126bd → round22/23（-lp 链 / -lpconfirm 边界，badaca7→90711f2）
  → native marathon commits ff943a6 → … → 35af147（HEAD）。

## 四、未完成：40 个 TODO 占位（4 类阻塞）

1. **FName 不可解**：TrySave / TryBack / TryReset / UpdateMemberIcons（FindFunction(FName)→vtable[0x220] ProcessEvent；
   FName 全局读不出字符串，无 name pool dump）→ 已派 fname 队员。
2. **大 / 复杂本体未切**：ExitTutorialPopUp、PopUp、OnConfirm、StartKillCamera、SetNormalNavigationConfig、
   ResetInputKey、ResetGameUserSettings、GetKeysOfInput、GetWeaponSlotPartMap、GetScreenPositionFromWorldLocation、
   GetPayload、SetGameData、ExitRange、ReturnPrevious/InGameReturnPrevious、SaveOptions、CheckNeedToSave、BackLastFocus。
3. **缺依赖**：UPBSoundManager 的 TriggerEvent_* / Stop* / Clear*（audio backend absent，共享 dispatcher 无独立本体）。
4. **BP asset 缺失**：PCDeps 占位、BP 子类 override（如 APBCharacter_BP_C::IsInCharacterLifeStatus 仍占位）。

## 五、Agent Teams 分工（本轮新建的任务板）

| id | 负责 | 任务 | 产出 | 写作用域 |
|---|---|---|---|---|
| task-1 | onconfirm | OnConfirm (FUN_1415B7250) 还原方案（confirm queue 结构、push 方、helper 语义、FName） | RE/out/team/onconfirm.md | RE/out/team/onconfirm.md |
| task-2 | killcam | StartKillCamera (0x15C55E0) + SetNormalNavigationConfig (0x15C2570) | RE/out/team/killcam.md | RE/out/team/killcam.md |
| task-3 | popup | ExitTutorialPopUp (0x1712280) + PopUp (0x172A560) | RE/out/team/popup.md | RE/out/team/popup.md |
| task-4 | fname | 解出 4 个 FName 阻塞（name pool / 候选名 / 探针） | RE/out/team/fname.md | RE/out/team/fname.md |
| task-5 | pie | Slate/PIE 路径：6624 ConfirmPage（HasFocusedDescendants 崩） | RE/out/team/pie.md | RE/out/team/pie.md |
| task-6 | misc | 剩余小件扫尾，挑最可行 1–2 个 | RE/out/team/misc.md | RE/out/team/misc.md |
| task-7 | lead | 整合：review 报告 → 改代码 → UBT/smoke → docs → commit/push | ue/…, docs/… | ue/Source/ProjectBoundary/, docs/ |
| task-8 | lead | 本总结 + 讨论稿 | docs/archive/k2-status-summary.md | docs/ |

协作规则：队员只做只读分析 + 写自己的 RE/out/team/<name>.md，**不改 ue/ 源码**（避免共享文件冲突）；
Lead 串行整合、构建、断言、commit。任务用 team_task_update claim/complete；缺的写清边界。

## 六、下一步选项（供讨论）

A. **大件攻关（已开跑）**：OnConfirm / StartKillCamera / ExitTutorialPopUp / PopUp。
   —— 价值最高（都是「首批」名单里的），但反汇编体量大（1000+ 行），可能只拿到部分切法。
B. **FName 破解（已开跑）**：若成功，一次解锁 4 个函数（TrySave 家族 + UpdateMemberIcons）。
   —— 不成功则维持边界记录。
C. **Slate/PIE 验证（已开跑）**：把 6624 ConfirmPage 真正跑通（headless 下 HasFocusedDescendants 崩）。
   —— 若成功是「真机 PIE」级别的突破，成本风险也最高。
D. **小件扫尾（已开跑）**：ExitRange / SaveOptions / CheckNeedToSave 等。
E. **维持现状 + 文档/复盘**：不再加码，把 handoff 文档交接。

建议优先级：A（并行 3 人）+ B（1 人）先行；C 探索性；D 顺手。
每项落地仍以 UBT exit 0 + PBRecompSmoke RESULT 0 fail 为唯一验收证据。

## 七、round 24 更新（Agent Teams 第一批落地，2026-12-18 21:5x）

> ⚠ 上面第一～六节是 23:5x 的快照；下面是之后的进展（详见 `docs/k2/progress.md` round 24）。

- **fname（task-4）完成**：4 个 FName 全局解出——TrySave=`K2_ShowSaveConfirmPage`、TryBack=`K2_TryBack`、
  TryReset=`K2_ShowResetConfirmPage`、UpdateMemberIcons=`K2_UpdateMemberIcons`（BSS 尾部 + `_initterm` 初始化 thunk）。
  另产出 3071 条 `RE/out/team/fname_global_map.tsv` 全量 FName 地图。
- **misc（task-6）完成**：`GetWeaponSlotPartMap`、`GetFloatOption` 两个可落地 + 其它 TODO 的边界证据。
- Lead 已整合：新增 `UPBOptions::HasAnyChanged`；`TrySave/TryBack/TryReset/UpdateMemberIcons/GetWeaponSlotPartMap/GetFloatOption`
  6 个占位真实化 → **native 実装 17 → 23**（`PBRecompNativeExt2.cpp` TODO(F) 37 → 31）；smoke 断言全 1；
  四模式（default / -world / -world -pcr / -world -lp）RESULT 0 fail。
- 剩余队员：onconfirm、killcam、popup、pie 仍在跑（大件 / Slate）。task-7 整合继续。

## 八、round 25–26 更新（killcam + onconfirm 落地，2026-12-18 22:1x）

- **killcam（task-2）**：`StartKillCamera 0x15C55E0`（真体 500B，非大件）+ `SetNormalNavigationConfig 0x15C2570`
  （FNavigationConfig 8 条默认导航规则）。新增字段 `bKillCameraStarted`/`KillCameraTimerHandle`；
  `NotifyStartKillCamera`/`NotifyStopKillCamera` 补 UFUNCTION；smoke `startkillcam-immediate=1 timer-armed=1 event-dispatch=1`、
  `setnormalnav-guard=1 setnormalnav-rules=1`。
- **onconfirm（task-1）**：`OnConfirm 0x1415B7250`：LIFO `TArray<FConfirmInfo>` 队列（`ConfirmInfoQueue`，SDK 私有 pad）→
  `Callback.ExecuteIfBound` → 尾部 `NotifyOnConfirmMessageShowUp`。`FConfirmInfo` 补 `FScriptDelegate Callback`
  （不能 UPROPERTY）。**PC/HUD 队列无 native 生产者**（只有 LP 0x2D8 有）→ 实机 OnConfirm 大概率队空；
  smoke 手工构队验证 `onconfirm-empty=1 lifo-callback-tail=1 second=1 unbound=1`。
- 四模式 smoke 全 RESULT 0 fail；native 実装 **23 → 26**；NativeExt2 TODO(F) 31 → 28。
- 仍在跑：popup（刚交报告，待整合）、pie。task-7 继续。

## 九、round 27 更新（popup Phase 1 落地，2026-12-18 22:2x）

- **popup（task-3）**：`UPBPromptManager::ExitTutorialPopUp 0x1712280` + `PopUp 0x172A560` 的 **Phase 1 数据面**已实装：
  `PromptEntries`(TArray<FPBRecompPromptEntry>, 0x40)、`InPromptOptionClick`(0x30)、`bPromptShown`(0x50)；
  manager 经 `LP->GetSubsystem<PBMainMenuManager>()` 解析（子类回退命中 `UPBMainMenuManager_BP_C`）；
  选项点击按 0x141702AF0 派发 int32 index。smoke：`exitTut-cdo-queue=1 cdo-shown=0`、
  `WORLD LP round27 exitTut-data=1 exitTut-queue2=1 popup-data=1 popup-click=1`。
- **未做**：Phase 2 widget 侧（AddWidget→Apply→`K2_RefreshPopUp`，需 UUMG_Prompt_C + Slate/PIE）、
  Phase 3 回调动作（CloseExitTutorial / 0x1415AE4B0 / timer；bPromptShown 复位与队列弹出方未定位）。
- 四模式 smoke 全 RESULT 0 fail；native 実装 **26 → 28**；NativeExt2 TODO(F) 28 → 26。
- 只剩 pie（task-5）在跑；其余 5 名队员报告均已整合。

## 十、round 28 更新（pie：6624 ConfirmPage 跑通，2026-12-18 22:3x）

- **pie（task-5）**：找到了 round23 的 Slate 阻塞的解法——**只调 `FSlateApplication::Create()`（不带 `-AllowCommandletRendering`）**
  即可让 `-lpconfirm` 跑通 6624：`AddToViewport → AddToScreen → TakeWidget → Construct → ShowIn → Set_Info` 不再 assert。
- 已在真实工程打补丁并验证：`-world -lp -lpconfirm` → `slate-create-attempt=1 slate=1 ...`、
  `round23 confirmflow=1`、`round28 confirm-delegate-bound=1 confirm-callback=1`、`RESULT: 0 fail(s)`；
  四模式回归全 0 fail（`-lp` 无 lpconfirm 仍 `slate=0`）。
- 边界：commandlet + 真 Slate 对象，**不是 PIE**；无 renderer/窗口/GameViewport → `IsInViewport()==0`（勿当断言）、
  子控件全 null → 视觉/焦点/动画未验。`-AllowCommandletRendering` 仍是禁区。
- **6 名队员（task-1..6）报告全部整合完毕**；native 実装 28 个；task-7（lead 整合）收尾。
