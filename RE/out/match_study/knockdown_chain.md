# 濒死链路专项 — Event.Character.KnockedDown / BeDisabled 全追踪 + 崩溃假设验证
（match-study-v2，2026-12-24）

> 结论先行：
> 1. **原版**的濒死链生产端全在 native（PBArmorManagerComponent → FPBBeDisabledInfo → PBCharacter
>    CharacterLifeStatus → PBPlayerController.ClientBeKnockedDown/ClientBeKilled RPC → GES
>    Event.Character.KnockedDown 广播），BP 侧只找到 1 个订阅者（PBGameState_Purge_BP_C）。
> 2. **历史崩溃（旧 mock 对局、玩家濒死必崩）有完整档案**：`docs/archive/sessions/session-2026-12-16-night.md`。
>    根因**不是**"订阅者未 port"——当天把死亡链全部 BP 事件逐个 skip 后**仍崩**；崩溃点在引擎/UMG tick 深处
>    读到被错位解读的复制数据（float 位模式被当指针）。定性：**原版客户端消费 mock DS 的复制状态时字段错位/
>    数据损坏**，而非事件处理器逻辑。
> 3. 对**当前重编译 port** 的 PIE 崩溃假设（"订阅者或其依赖未 port → 对局触发即崩"）：**基本推翻**——未 port
>    的订阅者在 PIE 里根本不存在（不会注册、不会被调）；已 port 的唯一 GES 消费链（Purge 音效）全程 null 守卫
>    且 smoke 7 断言覆盖了 KnockedDown 空载荷路径。真正的 PIE 风险在别处（见 §5）。

---

## 1. 生产端（原版 native，全部未移植）

### 1.1 native 符号证据（RE/out/symbols_real.tsv / symbols.tsv，RVA 实测）
```
ProjectBoundary.PBArmorManagerComponent  OnRep_BeDisabledInfo        0x15BAA30 (+2 个同址重定位)
ProjectBoundary.PBProjectile             OnRep_IsDisabled            0xA77230
ProjectBoundary.PBPlayerController       ClientBeKnockedDown         0x183C540 / 0x1840A00   (Client RPC, 双 thunk)
ProjectBoundary.PBPlayerController       ClientBeKilled              (同上双 thunk)
ProjectBoundary.PBPlayerController       EnableQuickRespawn          0x15ACDD0
ProjectBoundary.PBPlayerController       DisableQuickRespawn / AllowQuickRespawn 0x15A2080
ProjectBoundary.PBPlayerController       GetEnableQuickRespawnPercent    0x15AFD80
ProjectBoundary.PBPlayerController       GetEnableQuickRespawnRemainTime / ClientWaitingToRestart 0x15A9220
ProjectBoundary.PBCharacter              IsInCharacterLifeStatus     0x156B8F0
ProjectBoundary.PBCharacter              EndBeingRescued             0x155D100
ProjectBoundary.PBCharacter              AllowRescueOther / InterruptRescue / InterruptBeingRescuedByMechUAV /
                                         GetBeingRescuedPercent / GetBeingRescuedEscapeTime / GetRescueOtherPercent /
                                         GetRescueOtherEscapeTime / NotifyCleanTargetRescued / NotifyHaveTargetRescueRescued /
                                         NotifyInterruptRescue / ClientInterruptRescueOther / ClientReadyAtStartSpot
ProjectBoundary.PBCharacter_BP(…_C)      NotifyZeroHealth / NotifyBeKilled / NotifyStartBeingRescued /
                                         NotifyEndBeingRescued / NotifyStartRescueOther / NotifyEndRescueOther
ProjectBoundary.PBPlayerState            IsInPlayerLifeStatus        (native 0x16728C0: cmp byte[rcx+0x3d0])
ProjectBoundary.PBGameState              BroadcastDeathOfTheWholeCamp 0x1BAE030
ProjectBoundary.PBIndicator              K2_UpdateIsDying
ProjectBoundary.PBPlayerInfoWidget       K2_SetIsDyingImage
ProjectBoundary.PBCheatManager           ForceChangeCharacterLifeStatus 0x1B6A4D0
```

### 1.2 状态与载荷结构（PBGenerated.h 已声明，值域实测）
```
enum EPBCharacterLifeStatus { Alive=0, KnockedDown=1, Dead=2 }        // PBGenerated.h:572
enum EPBPlayerLifeStatus   { ..., HitDown=2, ... }                     // PBGenerated.h:1319
struct FPBBeDisabledInfo { float DamageTaken; FDamageEvent DamageEvent;
                           TWeakObjectPtr<APawn> PawnInstigator; TWeakObjectPtr<AActor> DamageCauser }  // :2472
struct FPBZeroHealthInfo { ActorInstigator(weak)@0; DamageEvent@8; HitZone@0x18;
                           BeKilledImpulseFromAmmo(float)@0x1C; ChangedCharacterLifeStatus@0x20 }       // :4473（12-16 夜崩记录里逐字段核对过）
APBCharacter 字段：PendingBeingRescuedCharacter / BeingRescuedCharacter / Savior / SaviorPlayerState /
                  DoctorMontage / PatientMontage / RescueTime / RescueDistance / GE_ZeroHealthClass /
                  FFE_ZeroHealth / RagdollLifeTime / DeathAnim …（SDK 253 props）
```

### 1.3 生产链重建（推断级别标注）
```
[伤害] 武器/投射物命中 → APBCharacter HitZoneMap/HeadshotRatio 结算 (native ❌)
   ↓
[护甲/血] PBArmorManagerComponent 逐甲结算 → FPBBeDisabledInfo → OnRep_BeDisabledInfo 复制到客户端 (native ❌)
   ↓
[濒死] PBCharacter.CharacterLifeStatus Alive→KnockedDown；服务器广播 GES Event.Character.KnockedDown
       （载荷 FPBGameplayEventParam_CharacterBeDisabled{BeDisabledCharacter}）——
       ★ 广播点无 BP 证据（bp-a/bp-b 全部 decode 语料里 0 处 BroadcastGameplayEvent(KnockedDown)），
         结合 12-16 实机日志「ClientBeKilled → BroadcastDeathOfTheWholeCamp/OnRep_ZeroHealthInfo 一同出现」，
         判定广播在 native（PBGameState/PBCharacter/事件分发器），属推断（高置信）。
   ↓ 同时
[客户端通知] PBPlayerController.ClientBeKnockedDown(Client RPC) → 本端进入濒死 HUD/相机
   ↓（队友救援链：NotifyStartBeingRescued → BeingRescuedCharacter → GetBeingRescuedPercent 驱动 HUD；
     中断：NotifyInterruptRescue；完成：EndBeingRescued → CharacterLifeStatus Dead 或复活）
   ↓（若无人救援/血尽）
[击杀] CharacterLifeStatus→Dead → ClientBeKilled(KillerPlayerState, KilledPlayerState, DamageType, HitZone,
       InstigatorRenderTarget, InstigatorTexture) → BroadcastDeathOfTheWholeCamp(整营灭) / OnRep_ZeroHealthInfo /
       OnRep_PlayerLifeStatus / OnRep_NumDeaths；manager.KillEvent(FPBEventAttackDetailInfo) 广播
```

## 2. 订阅/消费端逐个追踪

| # | 消费者 | 触发面 | 行为 | port |
| --- | --- | --- | --- | --- |
| C1 | **PBGameState_Purge_BP_C** | GES Event.Character.KnockedDown/Killed/Rescued（RoundHasStarted 注册 3 监听，NumTrigger=-1） | GetPayload → BeDisabled/BeKilled/BeRescuedCharacter → 守卫链（IsValid → PlayerState≠本地PC → Get_Camp==Friend → !DedicatedServer）→ PC 根组件挂 `BeHitDown_Purge`/`BeKilled_Purge`/`BeRescued_Purge` 音效（组 "Purge"） | ✅ **r41 全链 port**（PBCoreRecompGameStateChildren.cpp L1090-1299；smoke 7 断言含「KnockedDown 空 PlayerState → Neutral 营 → 不发声」） |
| C2 | **PBGameMode_Rush_BP_C** | manager.KillEvent（注意：不是 GES） | ScorePointByKill → dyncast PBPlayerState → GetCampID → ScoreRoundPointsToCampDirectly(camp,+1) | ✅ BP 侧 port；native 记分体 🔩 记录型 |
| C3 | **PlayerHUD_BP_C**（主 HUD） | native 直调 BP 事件：K2_StartQuickRespawn / K2_StopQuickRespawn / K2_WaitingToRestart / NotifyBeKilled / K2_StartKillCamera / K2_StopKillCamera / K2_ReceiveMessage | QuickRespawn 进度条/等待重开 UI/击杀相机挂接 | ❌ 未 port（13 函数 78 stmts 已解码于 drafts_ui_full/PlayerHUD_BP；**超图未解码**）；smoke 注释明言"shipping receiver 未重编译"（PBRecompSmokeCommandlet.h:39） |
| C4 | **HUD_HitDown / HUD_BeingRescue / HUD_QuickRespawnTips**（濒死 UI 三件套） | Construct/Tick 轮询：PC.GetEnableQuickRespawnPercent/RemainTime；Pawn.GetBeingRescuedPercent/EscapeTime | 重生进度环（材质参数 ProgressPercent/Alpha）+ 倒计时文本 + RemoveFromParent | ❌ 未 port（草稿全解码：HUD_HitDown 25 stmts、HUD_BeingRescue 17 stmts、HUD_QuickRespawnTips + CustomEvent） |
| C5 | **PlayerController_BP_C.K2_NotifyBeKilled** | ClientBeKilled 的 BP 端 | 7095 killer 校验链（已恢复块：校验 KillerPlayerState->GetPawn 为 PBCharacter_BP_C） | 🟡 部分（PBRecompPlayerControllerBP.cpp:464,849） |
| C6 | **GameEffect_BP_C.InitShowKillInfo** | manager.KillEvent | BindUFunction(ShowKillInfo) → 击杀信息浮层 | 🟡 类已生成但 **InitShowKillInfo/ShowKillInfo 未转写**（RefreshMemberInfo 为空 stub，PBUIRecompGenSimple1.cpp:27） |
| C7 | PBIndicator(K2_UpdateIsDying) / PBPlayerInfoWidget(K2_SetIsDyingImage) / UMG_Indicator_Character_C(RescueTarget_* 状态机 + CouldBeRescue/IsInRescueRange) | native 直调 / BP | 濒死图标、救援进度、可救提示 | 🔩/🟡（UMG_Indicator_Character_C 部分转写 GenSimple2） |
| C8 | CameraMgr_DyingCameraOutLine_C / BP_CameraActorDeath_C / PC.DyingCamera* 四参数 + SpringArmHitDownCamera | 濒死相机 | 死亡轮廓相机/第三人称垂死镜头 | ❌（PCDeps 占位类；PC 侧字段 ✅ 已声明） |
| C9 | PBGameState（native）BroadcastDeathOfTheWholeCamp | 整营灭 | → DeathOfTheWholeCampEvent 委托 | 🔩 壳 |

## 3. 历史崩溃复盘（旧 mock 对局，玩家濒死必崩）——档案重建

来源：`docs/archive/sessions/session-2026-12-16-night.md`（主档）+ `-headless.md` + `-summary.md`。
环境：**原版 shipping 客户端 + 我们的 DLL hook + mock metaserver/DS**（注意：是原版客户端，不是重编译 port）。

### 3.1 时间线（12-16 晚实测）
1. 进局正常：HUD/武器/倒计时全出来（MatchState 已到 InProgress）。
2. **低氧/濒死时客户端崩**（多份崩溃报告）：GameThread AV，地址 0x4400000328 / 0x0 / 0x30 / 0x3f800000，栈 61 帧全引擎、无 Payload 帧。
3. 19:13:04 消息级追踪：DS 发 `PBPlayerController.ClientBeKilled` → 客户端一瞬进入死亡/QuickRespawn 全流程
   （BroadcastDeathOfTheWholeCamp / OnRep_PlayerLifeStatus / OnRep_ZeroHealthInfo / K2_StartQuickRespawn /
   HUD_QuickRespawnTips.Construct / NotifyBeKilled / OnRep_NumDeaths…）→ 崩。
4. **skip 二分（关键实验）**：
   | 跳过项 | 结果 |
   | --- | --- |
   | 低氧相机链（LowAirPerrsure/DyingCameraOutLine/OverAirPressure/K2_RefreshAirPressureInfo/UpdateAirPressure/UpdateAirTightness） | 仍崩 |
   | UMG.BrushBinding.GetValue（落点 UMG_Indicator_Character_C…Image_TeamProgressBar） | 仍崩 |
   | **死亡链全部 BP 事件**（ClientBeKilled / K2_StartQuickRespawn / OnRep_ZeroHealthInfo / OnRep_PlayerLifeStatus / NotifyBeKilled，skip 11 次生效） | **19:19:08 仍崩** |
5. 19:19 崩点精读（minidump + 反汇编）：`0x1ccd9cf: mov rax,[rdx]`，rdx=[rcx+0x1c0]=0x3f800000（=1.0f 位模式被当指针）；
   上游 `[rcx+0x1c8]!=0 && [rcx+0x1c0]!=0 → call [rax+0x30]`；字段对照嫌疑 UCharacterMovementComponent
   （0x1C0 BrakingDecelerationFlying=1.0 默认值，0x1C8 AirControlBoostMultiplier）。读取方把 float 当指针、
   把另一个 float 当数组计数——**类型错位消费**。
6. 当日结论（原文）：「跳过所有死亡链 BP 事件并不能阻止崩溃 → 问题更可能在**复制的数据/结构字段被错误消费**
   （类型错位），不是这些事件处理本身」。

### 3.2 佐证：DS 侧同窗口也有复制损坏
18:53:39 DS 崩：`TickFlushHook → UActorChannel::ReplicateActor（0x31F0070+0x2D, mov rcx,[rcx+0x68] 垃圾指针）`
→ 客户端 HostHasLeftTheGame。12-17 headless 马拉松进一步确认：进 RoleSelection 的 tick 里
`GameNetDriver conns=1 players=2 → conns=0 players=0`，连接对象在引擎原生 TickFlush 内被 free（页面写监视
抓到 `rip=0x1a2659d` 在 FMemory::Free 形状的 call 里）→ 连接销毁 → 客户端 ConnectionLost。这两条共同指向
**复制层（actor channel/属性布局）被我们的 DS hook 或缺省数据写坏**，而非 BP 事件流。

### 3.3 根因判定（本次研究给历史崩溃的结案意见）
- **表面**：玩家濒死 → 客户端 AV。
- **根因（验证成立）**：mock DS 对 PB 复制状态的产出不完整/错位（OnRep 载荷结构体 FPBZeroHealthInfo/
  FPBBeDisabledInfo 与客户端布局不一致、或 actor channel 复制路径被 hook 干扰），原版客户端 native/UMG 深处
  把坏数据当对象/数组消费 → AV。证据：skip 全部 BP 消费者无效 + AV 读数均为位模式巧合值（1.0f）+
  DS 侧同期 ReplicateActor 垃圾指针。
- **原假设「订阅者未 port → 崩」**：对历史崩溃**不成立**（那时跑的是原版客户端，订阅者全是原版自带、不缺）。
  对**当前重编译 port** 的 PIE 也不成立，理由见 §5。
- **遗留不确定性**：0x1ccd96f 读取函数归属未最终认定（281B 反编译碎片化，只到"疑似读 CharacterMovement
  组件数组"）；12-17 未再复现低氧崩（回滚到 21:14 基线后先被 DS exit 问题挡住，后被 12-23 禁令冻结）。
  复跑验证路径：起 DS（P2 已 PASS 的 spawnRoomDs 链）+ 无头客户端 → 触发濒死 → 对照 client_msg_trace.log
  与 minidump。

## 4. 完整依赖图（Text 图，P=port 状态）

```
伤害源(APBWeapon/APBProjectile ❌/🔩)
   └→ APBCharacter 生命状态机 ❌（Alive→KnockedDown→Dead；GE_ZeroHealthClass/FFE_ZeroHealth/Rescue 系字段）
        ├→ PBArmorManagerComponent ❌ ─ OnRep_BeDisabledInfo ❌ ─ FPBBeDisabledInfo 🔩(已声明)
        ├→ GES: Event.Character.KnockedDown (native 广播点，无 BP 证据)
        │    └→ [GES 总线 ✅ PR#6] ─→ PBGameState_Purge_BP_C ✅（唯一 BP 订阅者）
        │         └→ FL_PlaySoundFunction_C::TriggerEventInGameSoundAttached ✅
        ├→ ClientBeKnockedDown ❌(native RPC 体) ─→ 濒死 HUD 相机链 ❌(C4/C8)
        ├→ 救援链 ❌（PBCharacter Notify*/GetBeingRescued* 全 native + PBCharacter_BP BP 未抽取）
        │    └→ HUD_BeingRescue ❌ / UMG_Indicator_Character_C 🟡
        └→ 死亡：ClientBeKilled ❌(RPC 体)
             ├→ PlayerController_BP_C.K2_NotifyBeKilled 🟡(7095 链) ─→ KillCam 🟡
             ├→ PlayerHUD_BP_C.NotifyBeKilled ❌ → KillInfoShowDemo ✅(E 阶段) / UMG_KillerInfo ✅(bp-b)
             ├→ manager.KillEvent 🔩(delegate 已声明) ─→ PBGameMode_Rush_BP.ScorePointByKill ✅
             │                                        └→ GameEffect_BP_C.InitShowKillInfo ❌
             ├→ BroadcastDeathOfTheWholeCamp 🔩 ─→ DeathOfTheWholeCampEvent 🔩
             └→ QuickRespawn：EnableQuickRespawn/GetEnableQuickRespawn* ❌ ─→ HUD_HitDown ❌ +
                PlayerHUD.K2_StartQuickRespawn ❌ + HUD_QuickRespawnTips ❌ ─→ ServerQuickRespawn ❌
                ─→ ClientRestartAtStartSpot ❌ ─→ 重生（PBTeamStart ❌/StartSpot native 🔩）
```

## 5. 当前 port 的 PIE 崩溃风险（假设验证结果）

| 假设子项 | 判定 | 依据 |
| --- | --- | --- |
| 订阅者未 port → 事件到达即崩 | **推翻** | 未 port 类不存在 → 不注册监听 → 事件无消费者（静默缺失，不是崩）。已 port 的 C1 全程 IsValid/空载荷守卫，smoke 断言「KnockedDown 空载荷 → 无声」通过（PBRecompSmokeCommandlet.cpp:2736-2741） |
| GES 载荷结构体身份错位 → GetPayload 崩/错读 | 排除 | 发布与订阅两侧同一 C++ 类型（FPBGameplayEventParam_CharacterBeDisabled），无反射名协商；PR#6 按UScriptStruct 身份读副本 |
| **真实风险 R1**：PIE 里 KnockedDown 永远不会发生 | 成立（缺口非崩溃） | 生产端全 native ❌：没有伤害→濒死→广播的任何实现；对局里濒死链是"死路"，Purge 音效链永远不会触发 |
| **真实风险 R2**：UPBGameplayEventManager 壳布局 | 中危 | 59 委托只恢复 10 个（TArray<FScriptDelegate> 近似）。若未来 native 侧直写其余委托（TMulticastInlineDelegate 真布局）→ 字段错位=**12-16 崩溃模式的 port 版**。建议：任何新 delegate 接入先对齐真布局或走 FScriptDelegate 统一近似 |
| **真实风险 R3**：空壳 tickable 子系统 | 已修一例 | UWSWaypointManager 空 IsTickable 曾崩 PIE（4e380ad）；对局进图会加载 WSWaypoint → 模式子关卡实体 port 时必须带同款防崩审查 |
| **真实风险 R4**：验证盲区 | 成立 | 全部 smoke 在 commandlet/-world/-lp 模式（非 PIE、非真局）；濒死链的 PIE 级验证为零。P5（第一局完整对局）前，应把 §3.3 的复跑路径作为 PIE 验收用例 |

## 6. 濒死链最小可跑闭包（给 port_queue 的依据）

要让「玩家濒死不崩且可感知」，最小集合 = ①APBCharacter 生命状态机（TakeDamage→ZeroHealth→KnockedDown→
GES 广播 + ClientBeKnockedDown 形状）→ ②PlayerHUD_BP_C 超图解码+port（QuickRespawn UI 承接）→
③PBPlayerController EnableQuickRespawn/GetEnableQuickRespawn* native 体 → ④HUD_HitDown/QuickRespawnTips
两 widget（②③就位后它们只是数据绑定）→ ⑤ServerQuickRespawn→ClientRestartAtStartSpot 重生链。
排序与工作量见 port_queue.md P0-1..P0-5。
