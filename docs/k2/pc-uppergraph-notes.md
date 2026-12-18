# PlayerController_BP ubergraph 工作笔记（round 5 读完后落盘）

disasm 源: RE/out/k2cpp/stub8_fix/PlayerController_BP__ExecuteUbergraph_PlayerController_BP.dis.txt (411 stmts, 7632 bytes)
入口 7670 = return；[0000] pushexec 7670; [0005] computedjump EntryPoint

## 46 路由函数 → entry PC
CloseOptionMenu 5741 | EventOnMatchEnd 5190 | Event_CheckInput 6336
InpActEvt_AddAimSensitivity 7638 | InpActEvt_AddCameraSensitivity 3595
InpActEvt_ReduceAimSensitivity 7481 | InpActEvt_ReduceCameraSensitivity 922
InpActEvt_U 5933 | InpActEvt_Y 6230 | K2_BeginRoleSelection 4626 | K2_EndRoleSelection 4627
K2_CloseScoreBoardForKeyboard 7298 | K2_ControllerClientRestart 7601
K2_EnterObserverState 7530 | K2_ExitObserverState 7535 | K2_NotifyBeKilled 7095
K2_OnMVPShowStart_Experiment 4720 | K2_OnMVPShowStop_Experiment 5907
K2_OpenExitTutorial 7513 | K2_OpenFeedback 7476 | K2_OpenInGameSelectRole 7335
K2_PawnReplicatedPossess 7600 | K2_PawnReplicatedUnpossess 7460 | K2_PressedScoreBoard 7293
K2_StartThirdPersonCamera 7450 | K2_StopThirdPersonCamera 7455 | LaunchFreeCam 2819
NotifyClearInterface 5534 | NotifyEndWarmUp 5895 | NotifyFirstTimeInGame 5602
NotifyOnConfirmMessageShowUp 6624 | NotifyStartKillCamera 7340 | NotifyStartWarmUp 5894
NotifyStopKillCamera 7355 | NotifyUpdateKillCamera 7384 | OnConfirmFromUI 7075
OnScoreBoardDestruct 7518 | ReceiveBeginPlay 4830 | ReceiveEndPlay 4725 | ReceiveTick 6235
ServerHasInput 6312 | ServerHaveNoInput 6324 | ServerVoxelReady 7475 | ShowCursor 7423
ShowSelectWeaponWidget 5912 | SwitchPossessMultiCast 3429

## 关键发现：entry PC 与 k2mem 语句偏移有 0~20 字节漂移
- ShowCursor 7423 落在 [7420] ClearScreenFX() 语句内部（语义上应属邻近块）
- InpActEvt_ReduceCameraSensitivity 922 落在 [906] Temp_struct_Variable := K2Node_InputAction 块内（语义吻合：清定时器+减敏+Delay）
- ⇒ ExecuteUbergraph 的 switch 不能按 PC 相等；要按「entry PC 落在哪个块/语义归属」对齐。

## 块摘要（按 disasm 顺序；[...] 为语句偏移）
- [15] ClearScreenFX(); [30] StartKillCamera(0); [45] DisableOutlineWithFocuseCharacter();
- [60] WinnerWidget 有效? PBAddWidgetToViewport(3,0); [147] WidgetBlueprintLibrary::Create(WinnerWidgetClass) -> WinnerWidget; jump 103
- [224..905] 4 组 IsInputKeyDown(重复事件) + K2_SetTimer(0.5 自动重复) —— 输入长按灵敏度定时器 (4 个 input action)
- [906..1095] InpActEvt_ReduceCameraSensitivity 块：K2_ClearTimer("SetCameraSensitivityDown") → IsGamePlaying → SetCameraSensitivityDown() → Delay 0.5
- [1096..1223] BattleMatchInfor IsValid && IsVisible → RemoveFromParent
- [1224..1900] BattleMatchInfor 有效性/可见性检查 + PBOptions GetCurrentActivateInputDevice 枚举分派 → GetBattleMatchBoardClass → Create → BattleMatchInfor=… → Cast UMG_BattleBoard_InGame_Panel → 绑 OnScoreBoardDestruct → Show_Scoreboard(true/false)
- [1901..2094] GetLocalPlayerSubsystem(PBMainMenuManager)→PushInGameMenu(InGameOption…); PBOptions device==? → jump 1116
- [2099..2233] MainMenuManager PushInGameMenu(UMG_RoleSelection…) / PromptManager::ExitTutorialPopUp()
- [2234..2328] FL TriggerEventInGameSoundAttached("ObserveNoise","Observe",root) → ClearScreenFX()
- [2343..2595] DeathCameraActor 销毁/停 Tick/Detach/SetActorLocation → jump 15
- [2600..] StartThirdPersonCamera(0) (Latent Delay 2) … SwitchPossessMultiCast 分支（FreeCam 的 Possess(FreeCamChar)/Possess(OriginalPlayerCharacter)）、EnteringFreeCam/LeavingFreeCam、K2_ClearTimer("SetCameraSensitivityUp") 等
- [3429..] SwitchPossessMultiCast 区：ToFreeCam? Possess FreeCam / Possess 原角色; EnteringFreeCam/LeavingFreeCam
- [3630..3848] input 输入状态机: HasInput=false + ServerHaveNoInput(); SetMouseSensitivity RemoveFromParent; … HasInput=true+ServerHasInput();
- [3853..4697] KillCamFocusActor / PBPlayerState 相关 (UpdateContent) + GetVoxelBallBuildSpec(VoxelSize,100) → HandleVoxel(true/false) → SetMouseSensitivity Create
- [4702..4800] BattleMatchInfor RemoveFromParent + ClearScreenFX
- [4802..5162] ReceiveBeginPlay: OnMatchEnd.Add(EventOnMatchEnd); IsLocalController → 生成 DeathCameraActor (BeginDeferredActorSpawnFromClass/FinishSpawning); ShowGameBoardWidget.Broadcast()
- [5186..5528] OnMatchEnd? 多段 push + GetOnDeathWidget RemoveFromParent; SaveGameData(); Delay 0.05; UnBindGameInputComponetKey(); bWaitToStart=false; bWarmupEnd=false; SetCinematicMode...
- [5534..5900] NotifyClearInterface: bWaitToStart=false→... FinalBattleBoard RemoveFromParent → CloseWideget.Broadcast → ChangeToSeeMesh(...) ... bWarmupEnd=true ... SetNormalNavigationConfig
- [5906..6190] 输入灵敏度上下键块：Delay 0.5 + K2_ClearTimer + SetADSSensitivityUp/Down + IsGamePlaying
- [6195..6300] IsLocalController → SetInputValue() → Event_CheckInput() → UpdateControlledPawnThirdPersonCamera(); HasInput 置位
- [6301..6579] HasInput 状态机 + VSize(LocalInputVector) 阈值比较
- [6584..7054] NotifyOnConfirmMessageShowUp / OnConfirmFromUI：ConfirmPage 创建 → Set Info(…) → AddToViewport → OnConfirm(bYes)
- [7055..7258] K2_NotifyBeKilled：KillerPlayerState IsValid → Cast PBCharacter_BP → …
- [7263..7630] 尾区：输入事件/CloseScoreboard/PressedScoreBoard(=Game playing?) / NotifyStartKillCamera→BP_UpdateKillCamera / NotifyStopKillCamera→BP_NotifyStopThreePersonCamera / StartControlledPawnThridPersonCamera→bShowMouseCursor=true / ClearScreenFX / OpenFeedback→StopInGameSoundByEventGroup("Observe") / ShowCursor→bShowMouseCursor = true 区

## 下一步（round 6）
1. 用「entry PC 落在哪个语句区间」的区间归属法生成 entry→chunk 映射表（脚本：对每个 entry PC 找 <=PC 的最近语句起点 + 归属块），人工校核语义后写 ExecuteUbergraph switch。
2. 4 个恢复的大函数（stub8_fix 37/84/16/18 行）：BP_NotifyStartKillCamera / BP_NotifyStartThreePersonCamera / SetInputValue / BackMainWidget。

## round 10 更新：路由 stub 的参数复制链可反推 entry 归属

stub8_disasm/PlayerController_BP/*.dis.txt 的 stub 首段是
`letpersistent K2Node_Event_X := 参数 [owner=路由函数]` 再 `local final ExecuteUbergraph_PlayerController_BP(int N)`。
ubergraph 里读同一名字的语句即该 entry 的块。

| 路由函数 | entry | 写入的持久局部 | ubergraph 里使用它的语句 |
|---|---|---|---|
| InpActEvt_ReduceCameraSensitivity | 922 | Key_2 | [0906] |
| InpActEvt_AddCameraSensitivity | 3595 | Key_8 | [3567] |
| InpActEvt_ReduceAimSensitivity | 7481 | Key_4 | [7441] → jump 6081 (SetADSSensitivityUp) |
| InpActEvt_AddAimSensitivity | 7638 | Key_6 | [7598] → jump 5993 (Delay 0.5 起 ADS 定时器块) |
| InpActEvt_U | 5933 | InputKeyEvent_Key（ubergraph 未读） | — |
| InpActEvt_Y | 6230 | InputKeyEvent_Key_2（ubergraph 未读） | — |
| NotifyUpdateKillCamera | 7384 | K2Node_Event_DeltaTime | [7344] BP_UpdateKillCamera |
| NotifyOnConfirmMessageShowUp | 6624 | K2Node_Event_info | [6768] ConfirmPage->Set_Info(info…) |
| K2_NotifyBeKilled | 7095 | K2Node_Event_KillerPlayerState 等 6 个 | [7055..7258] |
| SwitchPossessMultiCast | 3429 | K2Node_CustomEvent_ToFreeCam | [3401] if ToFreeCam goto 3519 |
| OnConfirmFromUI | 7075 | K2Node_CustomEvent_bYes | [7035] OnConfirm(bYes) |
| ReceiveTick / ReceiveEndPlay | 6235 / 4725 | DeltaSeconds / EndPlayReason | 未被读 |

ubergraph 内另有 K2Node_InputActionEvent_Key / Key_3 / Key_5 / Key_7 四个 key 局部变量，
不属于这 46 个路由函数（应是 ubergraph 内 input 节点或 latent resume），不要硬指派。

本轮已接 entry(8/46)：922, 3595, 7340, 7355, 7368, 7384, 7395, 7423。
连续小块（每块以 popexec 收尾，语义自洽）：
[7300] EnableOutline → 7340 NotifyStartKillCamera
[7315] BP_NotifyStopKillCamera + [7329] DisableOutline → 7355 NotifyStopKillCamera
[7344] BP_UpdateKillCamera → 7384 NotifyUpdateKillCamera
[7368] BP_NotifyStopThreePersonCamera → 7455? 实为 K2_StopThirdPersonCamera=7368（反名：entry 7368）
[7383] bShowMouseCursor=true → 7423 ShowCursor
[7395] StartControlledPawnThridPersonCamera → 7450 K2_StartThirdPersonCamera
[7441] Key_4 → 7481 InpActEvt_ReduceAimSensitivity
[7598] Key_6 → 7638 InpActEvt_AddAimSensitivity
[7436] jump 2119 → PushInGameMenu(UMG_FeedbackWidget_C) → 766? 很可能是 7476 K2_OpenFeedback（待证）
[7473] jump 2191 → ExitTutorialPopUp → 7513 K2_OpenExitTutorial（待证）

## round 11 更新：block 切分 + 第 2 批 entry（7476/7513/7518/7530/7535）

基本块切分：popexec / 无条件 jump / return 为终止符 → 159 块（脚本 RE/out/pc_blocks2.py）。
popexec 之后通常是下一个独立 flow 的起点（很多入口块 ≤ 3 条语句，以 popexec 结束），
所以「entry → 某块首条语句」语义对位可行；entry 值与该块首句 offset 有 0..60 字节差（内存偏移膨胀），
不能相等 switch。

本轮已接（13/46）：
- 7476 K2_OpenFeedback → [7436] jump 2119 → B26 [2099..2170] PushInGameMenu(UMG_FeedbackWidget_C)
- 7513 K2_OpenExitTutorial → [7473] jump 2191 → B27 [2171..2233] PBPromptManager::ExitTutorialPopUp()
- 7518 OnScoreBoardDestruct → B150 [7478] bShowScoreboard := false
- 7530 K2_EnterObserverState → B151 [7490] jump 2254 → B28 [2234..2342]
  TriggerEventInGameSoundAttached("ObserveNoise","Observe", root, 0, self); ClearScreenFX()
- 7535 K2_ExitObserverState → B152 [7495..7559] StopInGameSoundByEventGroup("Observe", self); ClearScreenFX()

对应关系（已确认的 jump 目标 → 块）：
- 2119 → [2099] 块（Feedback widget）；2191 → [2171]（ExitTutorialPopUp）；2254 → [2234]（ObserveNoise）。
- 2439 → [2419] 块（IsValid(DeathCameraActor) → destroy/tick off/detach/SetActorLocation → jump 15）
- 6192 → [6195] 块（IsLocalController → SetInputValue → Event_CheckInput → UpdateControlledPawnThirdPersonCamera）
- 1921 → [1901] 块（GetLocalPlayerSubsystem(PBMainMenuManager) → PushInGameMenu(InGameOption_V2_C)）
- 6081 → [6076] SetADSSensitivityUp；5938 → [5957]? ClearTimer Up；6026 → [6041]? ClearTimer Down；6154 → [6152] IsGamePlaying(Display_4)；
  5993 → [5990] Delay 0.5；6116 → [6114] IsGamePlaying(Display_3)；6135 → [6114]?；4197 → [4197] (Voxel/HasInput 区)
- 4309 → [4281] 块；4411? ; 4525 → [4497] 块；4664 → [4662] HasInput=true；4099 → [4071] GetVoxelBallBuildSpec；
  5761 → [5749] dyncast；5602 → [5581] IsValid(FinalBattleBoard)...

## round 12 更新（16/46）：OnConfirmFromUI / SwitchPossessMultiCast / NotifyOnConfirmMessageShowUp
- 3429 SwitchPossessMultiCast(bool ToFreeCam)：ToFreeCam → IsValid(FreeCamChar)? EnteringFreeCam() : LeavingFreeCam()。
- 7075 OnConfirmFromUI(bool bYes) → [7035] OnConfirm(bYes)（原生 APBPlayerController::OnConfirm，PBGenerated 补丁 43 + 占位）。
- 6624 NotifyOnConfirmMessageShowUp(info) → [6594..7034]：确保 ConfirmPage → IsInViewport? AddToViewport(0) →
  BindUFunction(OnConfirmFromUI) → Set_Info(info 7 字段 + delegate)。（原 pushexec 6785/6980 的顺序语义重排）
- 6624 smoke 不可跑：AddToViewport→Construct→ShowIn→ExecuteUbergraph_Card_ConfirmPage L_15 HasFocusedDescendants 崩。
- smoke 顺带修：FPBEventAttackDetailInfo Info = {}（原未初始化，Cast(VictimObject) 0x28 崩）。

## round 13 更新：entry 编号审计 + ReceiveTick(6235) / NotifyClearInterface(5534)
- 纠错：K2_StartThirdPersonCamera 真 entry=7450、K2_StopThirdPersonCamera 真 entry=7455（round10 误写 7395/7368 是块偏移）。
  已改 routing + case；新增 RE/out/pc_entry_audit.py 全量审计（0 mismatch）。
- SetInputValue 改为无参（stub 无参数复制）。
- 6235 ReceiveTick → [6195..6271] if(IsLocalController){ SetInputValue(); Event_CheckInput(); UpdateControlledPawnThirdPersonCamera(); }
- 5534 NotifyClearInterface → [5502..5569] GetPlayerController(0)->SetCinematicMode(false,false,false,true,true)
- 18/46 wired，剩 28；smoke 新行 round13 tick-local=1 OK。

## round 14 更新（22/46，剩 24）
- 5602 NotifyFirstTimeInGame → [5570..5708] bWaitToStart=true; IsValid(FinalBattleBoard)?; IsInViewport?; RemoveFromParent()
- 5741 CloseOptionMenu → [5729..5861] GetPawn→Cast PBCharacter_BP_C→ChangeToSeeMesh(false)
- 5894/5895 NotifyStartWarmUp/NotifyEndWarmUp → [5890] SetNormalNavigationConfig()（同一块；语义猜测）；PBGenerated 补丁 44 + 占位计数 GPBRecompSetNormalNavCalls
- ChangeToSeeMesh 加计数（GPBRecompChangeToSeeMeshCalls / Last）。smoke: round14 firsttime=1 closeoption=1 warmup-nav=1
- 注意：Block [5709..5728] CloseWideget.Broadcast() 是独立 flow（popexec@5728 前结束），未归给任何 entry。

## round 15 更新：LaunchFreeCam(2819) + AFreeCamChar_C base fix
- 2819 LaunchFreeCam: pawn PBCharacter_BP → set OriginalPlayerCharacter; 若无 FreeCamChar 就 spawn(FreeCamChar_C)；
  IsValid 后 Possess(FreeCamChar)；若 pawn 已是 FreeCamChar → Possess(OriginalPlayerCharacter)。
- AFreeCamChar_C 的 base 从 AActor 改为 APBCharacter（SDK schema base=APBCharacter；Possess 要 APawn）。
- smoke: round15 launchfreecam=1（双向 possess toggle）。23/46 wired，剩 23。

## round 16 更新：6312/6324 HasInput setters + 偏移规律 +40（需复核既有对位）
- 6312 ServerHasInput → [6272] HasInput=true；6324 ServerHaveNoInput → [6284] HasInput=false。smoke round16 hasinput=1 havenoinput=1。
- 观察：6xxx-7xxx 区 entry = 块首 + 40（6235→6195 … 7638→7598 共 18 个锚点一致）；早期区 +16/+28（922→906, 3429→3401, 2819→2791）。
- 待复核：7450/7455（round10/13 选了 7395/7368 偏移 +55/+87）按 +40 应为 [7410]/[7415]；
  5894/5895→[5890]（+4）、5602→[5570]（+32）、5741→[5729]（+12）也可疑。
- 若 +40 成立：7455→[7415] jump 7408→[7395] StartControlledPawnThridPersonCamera（Stop→Start?可疑）；
  7450→[7410] jump 7435→popexec（空）；7460→[7420] ClearScreenFX；7475→[7435] popexec；
  5907/5912→[5863] bWarmupEnd=true；5933→[5890] SetNormalNavigationConfig。

## round 17 更新：7481/7638 aim-sensitivity 输入事件；−40 偏移模型交叉验证
- 7481 InpActEvt_ReduceAimSensitivity → Key_4 → jump 6081 → (−40) [6041] K2_ClearTimer("SetADSSensitivityDown")
- 7638 InpActEvt_AddAimSensitivity → Key_6 → jump 5993 → (−40) [5957] K2_ClearTimer("SetADSSensitivityUp")
- 交叉验证 7450/7455：entry→[7410]/[7415] 两个 jump 块 → 目标−40 分别是 [7395]/[7368]，与现有 case 效果一致（等价内联）✓。
- 仍待复核：5894/5895→[5890]（+4），5741→[5729]（+12）。
- smoke round17 aimsens-clear up=1 down=1 ok=1；27/46 wired，剩 19。

## round 18 更新：按偏移模型修正 5741/5894/5895 的旧对位
- 5741 CloseOptionMenu → [5709] CloseWideget.Broadcast()（原 [5729] ChangeToSeeMesh 作废）
- 5894 NotifyStartWarmUp → [5862] popexec（空 flow）；5895 NotifyEndWarmUp → [5863] bWarmupEnd=true（原 [5890] SetNormalNavigationConfig 作废）
- smoke round14 改为 firsttime=1 closeoption-bcast=1 warmup-start-noop=1 warmup-end=1
- 计数仍 27/46（修正 3 个）。下一轮候选：5907→[5875]jump5761、5912→[5880]pushexec5922+jump5602、5933→[5901]jump4099、6336→[6296]。

## round 19 更新（31/46，剩 15）
- 5907 K2_OnMVPShowStop_Experiment → [5875] jump 5761 → [5729] GetPawn→Cast→ChangeToSeeMesh(false)
- 5912 ShowSelectWeaponWidget → [5880] push 5922; jump 5602 → [5570] firsttime flow → [5890] SetNormalNavigationConfig
- 7298 K2_CloseScoreBoardForKeyboard → [1973] device==Keyboard→[1096] hide BattleMatchInfor（RemoveFromParent）
- 7335 K2_OpenInGameSelectRole → [1901] UPBMainMenuManager->PushInGameMenu(UInGameOption_V2_C)（native manager，非 _BP_C）
- UInGameOption_V2_C base UUserWidget→UPBCommonActivatableWidget（SDK schema）
- smoke round19 mvpstop=1 showselect=1 OK；剩 15: 4626,4627,4720,4725,4830,5190,5933,6230,6336,7095,7293,7460,7475,7600,7601

## round 20 更新（35/46，剩 11）
- 7460 K2_PawnReplicatedUnpossess → [7420] ClearScreenFX()（entry−40）
- 7475 ServerVoxelReady → [7435] popexec（空）
- 7600 K2_PawnReplicatedPossess → [7560] popexec（空）
- 7601 K2_ControllerClientRestart → [7561] jump 2439 → [2419] DeathCameraActor teardown（Destroy/TickOff/Detach KeepWorld×3/SetActorLocation 零）→ [15] ClearScreenFX
- PBGenerated 补丁 45：APBPlayerController::StartKillCamera(float)（SDK 8355）+ record-only 占位
- smoke round20 clientrestart-destroy=1；剩 11: 4626,4627,4720,4725,4830,5190,5933,6230,6336,7095,7293

## round 21 更新：46/46 全接线完成
- 最后 11 个 entry：4626/4627（低置信同块 [4620]->[4281] SetMouseInput widget）、4720（MVPShowStart：hide+teardown+beginplay setup）、
  4725（EndPlay：hide+teardown）、4830（BeginPlay：bind OnMatchEnd+spawn DeathCamera+widget）、5190（EventOnMatchEnd 全序列）、
  5933/6230（U/Y voxel 放/拆）、6336（Event_CheckInput 状态机）、7095（K2_NotifyBeKilled 校验链）、7293（PressedScoreBoard 设备分支）。
- PBGenerated 补丁 46：OnMatchEnd TArray<FScriptDelegate> + GetOnDeathWidget/SaveGameData/UnBindGameInputComponetKey 占位。
- 共用 helper：TeardownDeathCameraActor / BeginPlaySetup / CreateAndShowBattleMatchBoard。
- 审计 46/46 case 全真实；smoke round21 全 1；RESULT 0 fail。
- 边界：CreateWidget(PC) 需 LocalPlayer（headless null，null-safe）；4626/4627 低置信；HandleVoxel 尾部未恢复。

## round 22 更新：真 LocalPlayer 链（-lp smoke mode）
- GI outer 改 GEngine（CreateLocalPlayer 的 CastChecked<UEngine>(GetOuter()) 需要）；CreateLocalPlayer(0,Err,false) →
  AddLocalPlayer → PlayerAdded → SubsystemCollection.Initialize → 自动创建所有 ULocalPlayerSubsystem 子类；PCL->SetPlayer(LP)。
- 无 Slate：CommonUI 的 UCommonInputSubsystem / UCommonUIActionRouterBase 的 Initialize 调 FSlateApplication::Get() 会 assert →
  LP 创建前把这两个 UClass 打 CLASS_Abstract 跳过自动创建（smoke-only hack）。Build.cs 加 CommonInput 模块。
- 结果：WORLD LP slate=0 lp-create=1 setplayer=1 widget=1 subsystem=1 exitTut=1 rolesel-widget=1 warmup-start-noop=1 endwarm=1
  （真 CreateWidget(PC) 成功；真 UPBPromptManager 子系统实例 ExitTutorialPopUp 计数 +1；4626/4627 低置信对位在真链上跑通）。
- 回归三模式（默认/-world/-world -pcr）全 RESULT 0 fail。边界：headless 实例化验证，不是编辑器 PIE。

## round 23：-lpconfirm 重试 6624 → 仍崩在 HasFocusedDescendants→FSlateApplication::Get()
- Create(PC) 在真 LP 下成功，但 AddToViewport→AddToScreen→TakeWidget→Construct→ShowIn→HasFocusedDescendants 需要 Slate app → assert。
- 试 FSlateApplication::Create()+ -AllowCommandletRendering：引擎启动 LoadSpecialMaterial 材质编译 assert，走不到 smoke。已撤回。
- -lp 新增 exitTut-route=1（7513 经真 PromptManager→计数+1）、mgr=1（真 PBMainMenuManager_BP_C 实例）；plain -world 回归 0 fail。
- -lpconfirm 保留为已知崩溃 repro（默认关，勿在 CI 开）。
  > round 28 已推翻：只 `FSlateApplication::Create()`（不带 `-AllowCommandletRendering`）即可跑通 6624；见 docs/k2/progress.md round 28。
