# 对局构成图 — Rush_PVE_Normal（match-study-v2，2026-12-24）

> 结论先行：一局 Rush_PVE_Normal = **metaserver 票据 → DS spawn(warehouse + BP_PBGameMode_Rush_PVE_Normal_C)
> → GameState_BP 的 8 个 K2 状态钩子 → 局内实体(角色/武器/HUD/事件总线) → RoundHasEnded 结算 → DGS → 回大厅**。
> 玩法逻辑集中在 4 个已解码的 BP 类（PBGameMode_Rush_BP / PBGameState_BP / PBGameState_Capture·Purge /
> PlayerController_BP）+ 1 个 native 事件总线（UPBGameplayEventManager，59 委托）+ 1 个 GES 标签事件面。
> **BP_PBGameMode_Rush_PVE_Normal_C 本体是 0 函数空壳**（asset_status.tsv: parent=PBGameMode_Rush_BP_C,
> `P2-empty`），难度参数全在父类——所以对局构成研究的目标类就是 Rush_BP 这条链。
> port 状态口径：✅ 已 port 有语句级验证；🟡 部分端口（函数级 skip 见 transcribe_fn_skips.tsv）；
> ❌ 未 port；🔩 壳声明（PBGenerated.h 有 UCLASS 无实现）。

---

## 0. 对局的定义链（DS 拉起参数 → 资产 → 类）

```
metaserver 房间/匹配                 metaserver/index.js
  POST /api/rooms (map=warehouse, mode=Rush_PVE_Normal)
  POST /api/rooms/:id/start
    └ spawnRoomDs(): <GameRoot>/ProjectBoundary/Binaries/Win64/<exe>
        -log -server -nullrhi -map=warehouse
        -mode=/Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Normal.BP_PBGameMode_Rush_PVE_Normal_C
        -port=7777 -external=7777 -pve -online=<LogicPublicUrl> -serverregion=CN
匹配链（vanilla 抓包 2026-12-16）      RE/out/metaserver_work/vanilla_client_session_serverlog_20261216.log
  Start Matchmaking → CreateTicketServerCall(ticket) → QueryTicketServerCall → found ds=127.0.0.1:7777
  （12-23 e2e 32/32 + 12-24 DS 拉起 PASS：warehouse 模式子关卡加载，TCP 7778 LISTENING）
```

**地图构成**（levels_work/export，每个对局图 = Art 主关卡 + MODE_ 模式子关卡）：
| 图 | 模式子关卡内容 | 备注 |
| --- | --- | --- |
| warehouse（实测唯一跑通） | 74 WSWaypoint + 30 PBTeamStart + 2 PBTeamStartZone + 2 PBActivitiesCollectionVolume | Rush_PVE_Normal/Easy/Hard 三个变体同构 |
| CircularX / DataCenter / MiniFarm / OSS | 同构（100/74 waypoints…） | MAP_WHITELIST 共 10 图，verified 仅 warehouse |
| Tutorial_Radar（教学图） | PlayerStart + 目标靶 Actor + BlockingVolume + BP_GE_MS_WarmUp_C + Tutorial_Radar_C | 无模式子关卡，纯训练靶场 |

模式子关卡 actor 全部 ❌ 未 port（`UWSWaypointManager` stub 曾因空 IsTickable 崩 PIE，commit 4e380ad 已修）。

---

## Phase 1 大厅/匹配（metaserver 面）

| 事件/RPC | 作用 | port |
| --- | --- | --- |
| POST /connectServer → endpoint+gateToken | 登录 | ✅ PBOnlineStack r42（联调 0 fail，ticket f71d4cf5 实证） |
| QueryPlayList / QueryUnityMatchmakingRegion | 模式列表（PVE Easy/Normal/Hard） | ✅ |
| StartUnityMatchmaking → CreateTicket push → QueryTicket push | 票据→dsAddr | ✅ NotePushFrame 解析 ticketId/gameServerIP |
| GetDataStatisticsInfo（大厅档案） / GetDataStatisticsInfoForDGS（DS 侧上报，见 Phase 8） | 战绩 | ✅ 服务端（schema 复用 StatusCode=0）；客户端消费 🔩 |

Presence 状态机（vanilla 日志）：`InHall → InMatching → InShowRoom → InShootingRange` ——/SetPresence 驱动，✅。

## Phase 2 连接/进图（MatchState: EnteringMap→WaitingToStart，已实测流转）

| 事件/RPC | 方向 | 说明 | port |
| --- | --- | --- | --- |
| PostLogin → GameModePostLoginEvent | S→C | APBGameSession 当前为日志边界（RegisterServer 原 FUN_167de00 未移植） | 🟡 |
| ClientGotoState / ClientSetHUD / ClientEnableNetworkVoice / ClientCapBandwidth | S→C | PostLogin 序列（12-17 无头日志逐条记录） | ❌ native PBPlayerController RPC 面 🔩 |
| ClientRestart / ClientSetCameraMode ×2 / ClientSetRotation / ClientRestartAtStartSpot / ClientMatchHasStarted / ClientSelectRole | S→C | 进局复位链（手点与无头流程逐项一致，session-2026-12-17-headless） | ❌ |

## Phase 3 WaitingToJoin / RoleSelection / Countdown（GameState_BP 8 钩子 = 对局状态机骨架）

PBGameState_BP_C 超图解码（offs2/conv_PBGameState_BP.txt，125 stmts）给出全部状态入口；✅ port 于
PBCoreRecompGameStateBP.cpp（StateHasChangedEvent 订阅/反订阅 + 组件托底）：

| K2 钩子 | BP 行为（bytecode） | port |
| --- | --- | --- |
| K2_StartWaitingToJoin (1789) | ShowCurrentGameStateWidget + `WaitingRoomBG` 音乐 | ✅（音乐面走 FL_PlaySoundFunction port） |
| K2_StartRoleSelection (1541) | ShowCountDownWidget + `SelectRole_General` | ✅ |
| K2_StartMatchIntro (1606) | ShowCurrentGameStateWidget + ClearAllSoundsAndVoices + `MatchIntroMusic` | ✅ |
| K2_StartCountdownToStart (1708) | ShowCurrentGameStateWidget + **OnCountDownStart.Broadcast** + StartGameMusicName | ✅ |
| K2_StartMatchEnding (1788) | → WaitingToJoin 区段（RoundResult/MatchResult widget 推入视口逻辑见 720–1011 区段） | ✅ |
| K2_RoundHasStarted (1296) | ToggleGameEffectWidget(true) + RemainingTimeUpdatedEvent 订阅（客户端） | ✅ |
| K2_RoundHasEnded (1401) | ToggleGameEffectWidget(false) + RoundResultWidget(Effect_SubWinBoard) + StateHasChangedEvent 挂 RemoveRoundResultWidgetWhenStateChanged | ✅ |
| K2_UpdateTeamMemberInfo (1453) | TopScoreBoardWidget->UpdateMemberIcons | ✅ |

选角链（服务端 APBGameMode::CanPlayerSelectRole / PC ServerConfirmRoleSelection → ClientSelectRole →
ClientRefreshRolePreOrderingInventory ×6 / ClientRefreshRoleEquippingInventory）：native 🔩（12-17 无头自动化用
`ConfirmRoleSelection(FName("Vodka"))` 实跑通过）；BP 侧 `K2_BeginRoleSelection/K2_EndRoleSelection/
K2_OpenInGameSelectRole` 在 PlayerController_BP 超图入口 ✅（部分 block 恢复）。

## Phase 4 InProgress / RoundHasStarted（玩法主循环点火）

| # | 事件 | 触发者 → 消费者 | port |
| --- | --- | --- | --- |
| 4.1 | `CommonInit → ServerInit/ClientInit` | GameState_BP 1217 区段（ReceiveBeginPlay 后段） | ✅ |
| 4.2 | KillEvent 订阅 | PBGameMode_Rush_BP SetUpScorePointsEvent → manager.KillEvent += ScorePointByKill | ✅ PBCoreRecompGameModes（smoke 断言） |
| 4.3 | K2_OnSetRoundState("InProgress") | Rush_BP 超图 204：NotEqual_NameName 守卫 → ActiveAllCapturableZonesInTheWorld → UPBWorldManagerV2.GetCapturableZoneArray → zone.ActiveCapturableZone(true) | 🟡 BP 侧 ✅；`ActiveCapturableZone` native 体 🔩（记录型 stub） |
| 4.4 | GES 三监听 | PBGameState_Purge_BP RoundHasStarted → Event.Character.KnockedDown/Killed/Rescued（NumTrigger=-1） | ✅（r41，smoke 7 断言） |
| 4.5 | UpdateZoneStatusEvent 订阅 | PBGameState_Capture_BP ReceiveBeginPlay → manager（ZoneStatus 1/3/4/5/6 五态音效链 + OnceTakedZone） | ✅（92 语句状态机） |
| 4.6 | ScoringSpree 三计时器 | Capture GS ScoringSpreeTimer：45s UIShow / 60s Enter(DoubleScoring) / 120s End(NormalScoring) → GameMode.DoubleScoring/NormalScoring | ✅（native DoubleScoring/NormalScoring 🔩 记录型） |
| 4.7 | TryToProhibitPlayersFromJoiningTheMatch | Capture 变体 IsServer→IsLastRound→RoundTime−180 定时；Purge 变体 RoundsRuleSetting.len−CurrentRoundCount==2 | ✅ 两变体 |
| 4.8 | RemainingTimeUpdatedEvent | GameState_BP → FightEnd30/60/90 音乐（SoundConfigMap 按 SoundConfig 枚举） | ✅ |

## Phase 5 局内实体清单（含 port 状态）

### 5.1 Character / Pawn
| 实体 | 角色 | port |
| --- | --- | --- |
| APBCharacter（native 基类，253 props：Inventory/HitZoneMap/GE_ZeroHealthClass/Rescue 系/CharacterLifeStatus） | 玩家/Bot 载体 | 🔩 壳 + 局部 getter（r32/r34/r36：移动输入/抓取/气密/CurrentWeapon 等约 25 方法）；**生命状态机/伤害/濒死/复活全部未实现** |
| APBCharacter_BP_C（PBCharacter_BP，Playable BP） | 6 职业（Assassin/Assault/Medic/Recon/Sniper/Tank ±TTKtest + TrainingStage） | ❌ **资产未抽取**（PBRecompPCDeps.h 明注 placeholder；仅 bIsRescueLocked + SpringArmHitDownCamera 两字段占位） |
| APlayerController_BP_C | 玩家控制器 BP（46 入口全图恢复） | 🟡（K2_NotifyBeKilled 走 7095 killer 校验链已恢复；HandleVoxel 尾部 TODO(F-r5)） |
| APBPlayerState（13340 区段：MyCampID/NumDeaths/LastUpdatedPlayerLifeStatus/bAllowQuickRespawn/QuickRespawnCoolDownTime） | 战绩/生命状态复制载体 | 🔩（GetCampID/IsInPlayerLifeStatus 两个 getter ✅） |
| APBAIController + BotControllers/TeamBotNums/bEnableBots（APBGameMode props） | PVE Bot | ❌（BP_PBAIController_C 有 decode 草稿在 bp-a_work/drafts，未 port） |
| WSWaypoint（74–100/图） | AI 寻路点 | ❌（WSWaypointManager stub 已防崩） |

### 5.2 武器/弹药/模块
| 实体 | port |
| --- | --- |
| APBWeapon（GetCurrentWeapon/GetCurrentAmmo/SetCurrentAmmo ✅ 记录型；PBWeaponPartManager::GetWeaponSlotPartMap 在 tracker P0 pending） | 🔩 |
| APBLauncher 家族（Launcher Fire/Deploy：APBAutoMissileLauncher/HomingMissileLauncher/MiniGun/SmokeGrenade/EMPGrenade/MotionSensor/Sensor/MedStation/DeployableADS/PBTrap…） | ❌ BP 草稿齐（bp-a_work/drafts 23 个 Launcher/投掷类）未 port |
| 移动模块 APBMobilityModule（Braking/Catching/Dash/OverBoost module BP 草稿齐） | ❌（getter 层 ✅） |
| 弹药/命中：FPBEventAttackDetailInfo（KillEvent/Hits 载荷）、EPBHitZone、HitZoneMap、HeadshotRatio | 🔩 结构 ✅；伤害结算 native ❌ |
| 武器 UI（UMG_IngameHUD_WeaponInfo_AmmoCount/WeaponName、PBUIRecompAmmoCount） | 🟡 |

### 5.3 区域/目标/队伍
| 实体 | port |
| --- | --- |
| APBCapturableZoneV2（ZoneStatus 枚举 1 Taking/3 Took/4 Stalemating/5 Lost/6 Losing；BP_PBCapturableZoneV2_C/V3_C 草稿） | 🔩（ActiveCapturableZone 记录型；BP 草稿未 port） |
| CapturableZoneWidget_V2 / UMG_FlagBaseWidget / UMG_InGameTopScore_FC（RegisterCapturableZone） | 🟡/❌ |
| APBFlag / APBFlagBase / CarriedActor 状态机（CapFlag 模式） | ❌（BP_PBFlag_C/BP_PBFlagSpawnStart_C 草稿在 offs2；缺 SpawnCarriedObject + QueryDynamicObjectSpawnStartArrayOfClass 两个入口，r41 已记依赖清单） |
| PBTeamStart ×30 / PBTeamStartZone / PBActivitiesCollectionVolume（模式子关卡） | ❌ |
| 队伍：Get_Camp（GetCampAttitude ✅）、TeamMatchScores/TeamRoundScores/TeamTotalKills（GameState props 🔩） | 🟡 |

### 5.4 HUD widget 树（局内）
| Widget | 挂接点 | port |
| --- | --- | --- |
| PlayerHUD_BP（parent=PBHUD）主 HUD：K2_StartQuickRespawn/K2_StopQuickRespawn/K2_WaitingToRestart/NotifyBeKilled/K2_StartKillCamera/K2_ReceiveMessage/UpdateKillInfoShowDemoWidget（13 函数 78 stmts 已解码） | 由 PC/native HUD 创建 | ❌ **未 port（smoke 注释明言 shipping receiver 未重编译）** |
| UMG_InGameHUD_Mother（HUD_BeingRescue 子件、AddBackPackWidget/ShowBeingRescuedTip） | 🟡 GenSimple2 |
| HUD_HitDown / HUD_BeingRescue / HUD_QuickRespawnTips / HUD_Observe（濒死四件套，drafts_ui_full 全解码） | ❌ |
| UMG_HelmetHUD_*（Health/WeaponInfo/MiniMap/Dash/Catching/OverBoost/Pod ×16） | 🟡 部分（Braking/Catching/Dash/OverBoost/WeaponInfo/Mother/Pod） |
| GameEffect_BP（KillEvent→ShowKillInfo 订阅者；InitShowKillInfo 未转写，RefreshMemberInfo 为空 stub） | 🟡 空壳级 |
| UMG_EndGameWidget / EndGameTeamScore / EndGamePlayerScore / EndGameScrollBoxItem（结算屏） | ❌（drafts_ui_full 解码齐） |
| Effect_WinBoard / Effect_SubWinBoard（Round/Match 结果板，GameState_BP 直接 Create） | ✅（PBCoreRecompGameStateChildren 引用 PBRecompEffectWinBoard/SubWinBoard） |
| ScoringSpreeNotify（Capture 连杀 UI，ScoringSpreeUIShow Create 目标） | ✅ 类对象（PBRecompWaitingToRestartProgress 侧） |

### 5.5 事件总线（对局神经系统）
| 总线 | 面 | port |
| --- | --- | --- |
| UPBGameplayEventManager（WorldSubsystem，**59 个 TMulticastInlineDelegate**：KillEvent/HitEvent/ZeroHelthEvent/UpdatePlayerIsDyingEvent/MatchEndEvent/GameEndEvent/StateHasChangedEvent/UpdateZoneStatusEvent/…） | native 广播 + BP 订阅 | 🔩 **只恢复 10 个 delegate**（TArray<FScriptDelegate> 近似：StateHasChanged/Kill/DeathOfTheWholeCamp/BaseRecycleFlag/CarriedActorLifeStatusChanged/ZoneOccupationScoreIncrease/RemainingTimeUpdated/OccupyZone/CarriedActorStatus/UpdateZoneStatus/ActiveCapturableZone）；其余 49 未声明 |
| GES（PBRecompGES，PR#6 per-world 总线） | Event.Character.KnockedDown/Killed/Rescued/KillEnemy/ArmorDestroy | ✅ 总线 + 5 native tag |
| OnCountDownStart（GameState_BP 委托） | 倒计时广播 | ✅ |

### 5.6 玩家状态字段（对局可见）
APBGameState：CurrentRoundCount/MaxRoundCount/RemainingTime(+Replicated)/SelectedRoleRemainingTime/
MatchGoalScore/RoundGoalScore/TeamMatchScores/TeamRoundScores/TeamZeroKills/TeamOneKills/MaxPlayerNum/
MemberIconInfoList/PBPlayerArray —— 🔩 props 全声明（RemainingTime getter ✅）；APBPlayerState：MyCampID ✅、
NumDeaths/LastUpdatedPlayerLifeStatus 🔩。

## Phase 6 回合循环（RoundHasEnded → 下一轮）

- Purge/Capture 的 `IsLastRound`（GameState_BP 594B 函数 ✅ port 引用）+ RoundsRuleSetting.RoundsRuleSetting 数组驱动。
- RoundHasEnded：ToggleGameEffectWidget(false) → RoundResultWidget(Effect_SubWinBoard.Init(FinishAnimationName) →
  PBAddWidgetToViewport(2,0) → StartShow + 挂 StateHasChangedEvent 移除钩子 ✅。
- Purge 特有：EndScoringSpree → GameMode.NormalScoring。

## Phase 7 MatchEnding → 结算

| 步骤 | 依赖 | port |
| --- | --- | --- |
| K2_StartShowingMatchResult / K2_StartMatchEnding | MatchResultWidget(Effect_WinBoard) + StateHasChangedEvent 移除钩子 | ✅ |
| EndGame 屏（UMG_EndGameWidget 族 + MVP：PBUIRecompMVPInfo/MVPPlayerDisplay/PersonalGameData/TopTeamScore ✅ batch5） | ❌ EndGameWidget 族本身 |
| 经验计算：PBGameMode_BP_C::CalculateMatchExperience（分段 500/1500/FunctionOne/FunctionTwo 公式，全解码） | ✅ PBCoreRecompGameModes（语句级） |
| GameEndEvent / MatchEndEvent(FPBEventAfterMatchInfo) | manager 🔩 未声明 |

## Phase 8 DGS 上报 → 回大厅

- 客户端对局内：`APBDataStatistics` actor（🔩 壳）收集 → DS 侧调逻辑服 `/playerdata.PlayerDataClient/
  GetDataStatisticsInfoForDGS`（metaserver 69 路收官 ✅ schema 复用 GetDataStatisticsInfoResponse，
  StatusCode=0；gap_audit 定级「专服→逻辑服上报闭环 PlayerJoinMatch + ForDGS = P4」）。
- 原版会话日志（vanilla 12-16）里大厅侧只见 GetDataStatisticsInfo（档案查询）；ForDGS 是 DS→逻辑服方向，
  客户端抓包不含——依赖 DS hook 层（原版 shipping exe 无我们的代码，该路径由原版 native 完成）。
- 回大厅：MatchState WaitingPostMatch → LeavingMap → travel 回主菜单（PBGameMode_Menu_BP ✅ E 阶段；
  GameStateMenu fader ✅ r41 batch1）；GameSession.CurrentGameMatchReporter（🔩）。

---

## 缺口总览（按 phase 聚合，详见 port_queue.md）

| Phase | 玩法可跑 | 主要缺口 |
| --- | --- | --- |
| 1 匹配 | ✅ | — |
| 2 进图 | 🟡 | Client RPC 面 native 体 |
| 3 选角/倒计时 | 🟡 | 选角 inventory RPC native 体 |
| 4 点火 | 🟡 | ActiveCapturableZone/native 计分记录型 |
| 5 战斗 | ❌ | **角色 BP/伤害/濒死/武器结算/事件总线 49 委托/Bot/HUD 濒死四件套** |
| 6 回合 | 🟡 | IsLastRound native 体（保守 false） |
| 7 结算 | 🟡 | EndGame widget 族、MatchEndEvent |
| 8 DGS/回厅 | 🟡 | APBDataStatistics、ForDGS 客户端触发点 |

证据源清单：decode 草稿 = `RE/out/bp-a_work/offs2/conv_PBGameState_*.txt` + `offs_*` + `drafts/`（155 非 UI 类）、
`RE/out/bp-b_work/drafts_ui_full/`（384 UI 类）+ `ui_full_stats/*.json`；GM 反汇编 = `RE/out/gm_disasm/`；
vanilla 会话 = `RE/out/metaserver_work/vanilla_client_session_serverlog_20261216.log`；
native 符号 = `RE/out/symbols_real.tsv`（ProjectBoundary.PB* 行）；SDK = `RE/out/sdk_schema.json`（4,397 类）；
关卡 = `RE/out/levels_work/export/EA__*.json`；崩溃史 = `docs/archive/sessions/session-2026-12-16-night.md`、
`session-2026-12-17-headless.md`、`session-2026-12-17-summary.md`；port 现状 = `docs/STATUS.md` + `docs/k2/progress.md`（r41/r42）。
