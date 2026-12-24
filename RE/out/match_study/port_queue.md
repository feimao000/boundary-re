# Port 队列 — 按 phase 排序（match-study-v2，2026-12-24）

> 排序原则：**P0 = 对局一跑就崩 / 开不了局的**；P1 = 玩法不完整（濒死/武器/区域/HUD 断链的）；
> P2 = 结算/体验完善。复杂度：S=单人一轮，M=1–2 轮，L=3 轮+。
> 「草稿」= decode 语句级草稿位置（有草稿 → bp 线可直接转写；无草稿 → 要么先跑 decode，要么 native 线逆向）。
> 依据链：knockdown_chain.md（崩溃/依赖图）、match_composition.md（phase 表）、
> docs/k2/progress.md r41/r42（当前已解锁/已 port 基线）。

## P0 — 对局一跑就崩 / 无法成局（对齐 P5「第一局完整对局」目标）

| # | 项 | phase | 依赖 | 复杂度 | 草稿 | 说明 |
| --- | --- | --- | --- | --- | --- | --- |
| P0-1 | **APBCharacter 生命状态机 native 体**：TakeDamage→ZeroHealth→CharacterLifeStatus(Alive/KnockedDown/Dead)→GES KnockedDown/Killed 广播 + ClientBeKnockedDown/ClientBeKilled RPC 形状 | 5 战斗 | IsInCharacterLifeStatus(0x156B8F0) 已有；FPBZeroHealthInfo/FPBBeDisabledInfo 已声明；需 native 线对 0x183C540/0x1840A00 及 ZeroHealth 广播点做体恢复 | L | ❌（native 无 BP 草稿；src_pdata/FUN_* 有反编译底稿可挖） | **整条濒死链的生产端**。不做它，对局里永远没有濒死；做错它 = 12-16 崩溃模式的 port 版（knockdown_chain §5 R2） |
| P0-2 | **PBArmorManagerComponent + OnRep_BeDisabledInfo**（0x15BAA30）与复制载荷布局对齐（FPBBeDisabledInfo/FPBZeroHealthInfo 逐字段 vs 原版布局） | 5 战斗 | P0-1 | M | ❌ native | 历史崩溃的直接嫌疑面；port 版若布局错会在 PIE 复刻同类 AV。**验收必须含 PIE 濒死用例**（当前全部 smoke 是 commandlet，非 PIE——knockdown_chain §5 R4） |
| P0-3 | **PlayerHUD_BP_C**（主 HUD/濒死 UI 承接者：K2_StartQuickRespawn/K2_StopQuickRespawn/K2_WaitingToRestart/NotifyBeKilled/K2_Start·StopKillCamera） | 2/5 | 先补 decode：13 具名函数已解码（drafts_ui_full/PlayerHUD_BP），**超图未解码**（ui_full_stats nfunc=13 无 ubergraph）→ 需 bp-b 线重跑 decode_full2 对该资产 | M | 🟡 半 | 生产端(P0-1)就位后，没有它则濒死状态无 UI 承接，QuickRespawn 输入无处落地 |
| P0-4 | **PBPlayerController QuickRespawn native 面**：EnableQuickRespawn(0x15ACDD0)/Disable/Allow(0x15A2080)/GetEnableQuickRespawnPercent(0x15AFD80)/GetEnableQuickRespawnRemainTime/ClientWaitingToRestart(0x15A9220)/ServerQuickRespawn | 5 战斗 | P0-1 | M | ❌ native | HUD_HitDown/QuickRespawnTips 的数据源；符号地址已定位（symbols_real.tsv） |
| P0-5 | **重生闭环**：ServerQuickRespawn → ClientRestartAtStartSpot → ClientReadyAtStartSpot → PBTeamStart/StartSpot 选点 | 5/2 | P0-4；模式子关卡 actor（PBTeamStart×30/图）注册 | M | ❌ native + ❌ level actor | 无重生则濒死=永久卡死；12-17 观察过 respawn 后 AcknowledgedPawn=0 不复位（headless.md 时间线证据） |

P0 验收：PIE（或 DS+客户端）里打空自己血量 → 进 KnockedDown → HUD 进度环走完 → 重生到 StartSpot → 全程无 AV、
`Event.Character.KnockedDown` 能被 Purge GS 监听收到（现成 smoke 断言升级成 PIE 版）。

## P1 — 玩法不完整（phase 顺序）

| # | 项 | phase | 依赖 | 复杂度 | 草稿 | 说明 |
| --- | --- | --- | --- | --- | --- | --- |
| P1-1 | **武器系统最小面**：APBWeapon Fire/Reload/Ammo 结算 + PBWeaponPartManager::GetWeaponSlotPartMap（tracker P0 pending，0x884DC0 有底稿）+ 弹道/APBProjectile | 5 | APBCharacter Inventory 字段 🔩 已声明 | L | 部分（initweaponlist_v2.txt；PBNewWeaponCommandlet 已有管线） | 没有它就没有"伤害源"，P0-1 无输入。46 武器定义已从 metaserver 资产面证实 |
| P1-2 | 濒死 UI 三件套 **HUD_HitDown / HUD_BeingRescue / HUD_QuickRespawnTips**（+HUD_Observe 观战） | 5 | P0-3/P0-4（数据源） | S–M | ✅ drafts_ui_full 全解码（25/17/+CustomEvent stmts） | 纯数据绑定 widget，依赖就位后转写成本低（transcribe_batch v3 模式可吃） |
| P1-3 | **GameEffect_BP_C.InitShowKillInfo/ShowKillInfo**（KillEvent→击杀浮层） | 5 | manager.KillEvent delegate 🔩 已声明 | S | ✅ drafts_ui_full/GameEffect_BP（InitShowKillInfo.cpp 6 行） | 现状空 stub（PBUIRecompGenSimple1.cpp:27），转写器可补 |
| P1-4 | 救援链（可选玩法）：PBCharacter NotifyStart/EndBeingRescued、GetBeingRescuedPercent/EscapeTime、EndBeingRescued(0x155D100)、UMG_Indicator_Character_C.RescueTarget_* 补全 | 5 | P0-1 | M–L | 🔩 native + 🟡 UI 半转写 | Rush PVE 里队友互救；不做则濒死只有 QuickRespawn 一条路 |
| P1-5 | **UPBGameplayEventManager 其余 49 委托壳对齐**（ZeroHelthEvent/UpdatePlayerIsDyingEvent/MatchEndEvent/GameEndEvent/DeathOfTheWholeCampEvent 已有/ReviveEvent/HitEvent…） | 5/7 | 布局决策（FScriptDelegate 近似统一 vs 真布局） | M | ❌ | 每接入一个新消费者都会撞；先定布局规范再批量加（knockdown_chain §5 R2 的制度化） |
| P1-6 | Bot 最小面：APBAIController + bEnableBots/TeamBotNums 出兵 + WSWaypoint 寻路 + WSWaypointManager 防崩复核 | 5 | APBGameMode props 🔩；BP_PBAIController_C 草稿 ✅ bp-a_work/drafts | L | 🟡 | PVE 的对手；warehouse 实测 DS 已有 bots 进场（PlayerCount 2→6，12-16 夜），port 侧需等效 |
| P1-7 | 模式子关卡实体：PBTeamStart/PBTeamStartZone/PBActivitiesCollectionVolume/WSWaypoint 的类注册与 spawn | 2 进图 | levels 线（PBLevels 工程） | M | ❌（levels_work/export 有逐图清单） | 不注册则 StartSpot 数组为空、P0-5 无点可选；注意 UWSWaypointManager 前科（4e380ad） |
| P1-8 | Capture/Purge 场景件：APBCapturableZoneV2.ActiveCapturableZone native 体（现为记录型）+ BP_PBCapturableZoneV2_C/V3_C + CapturableZoneWidget_V2 | 4/5（区域模式） | manager UpdateZoneStatusEvent ✅ | M | ✅（bp-a_work/drafts/BP_PBCapturableZoneV2_C） | Rush 不依赖；Capture/DMTN 图需要 |
| P1-9 | Launcher/投掷家族（23 个 BP：EMPGrenade/Smoke/MotionSensor/Trap/MedStation/DeployableADS…） | 5 | APBLauncher/APBProjectile 🔩 | L | ✅ bp-a_work/drafts 逐类 | 草稿齐但多数依赖武器系统面（P1-1） |
| P1-10 | PlayerController_BP_C 余量：超图入口已挂但 block 未恢复清单（HandleVoxel 尾部 TODO(F-r5) 等）+ K2_ControllerClientRestart 全链 | 2/5 | k2cpp/stub8_fix 底稿在库 | M | ✅ stub8_fix/PlayerController_BP__*.dis.txt | ClientRestart 链属重生闭环（P0-5） |

## P2 — 结算/体验（phase 7/8）

| # | 项 | phase | 依赖 | 复杂度 | 草稿 | 说明 |
| --- | --- | --- | --- | --- | --- | --- |
| P2-1 | EndGame 结算屏族：UMG_EndGameWidget/EndGameTeamScore/EndGamePlayerScore/EndGameScrollBoxItem | 7 | MatchEndEvent 🔩 | M | ✅ drafts_ui_full 全解码 | 单局结束必经 UI；转写器批量可吃 |
| P2-2 | MatchEndEvent/GameEndEvent 广播点 + FPBEventAfterMatchInfo 载荷 | 7 | P1-5 布局规范 | S–M | ❌ native | 结算屏触发源 |
| P2-3 | MVP/战绩已有件接线：PBUIRecompMVPInfo/MVPPlayerDisplay/PersonalGameData/TopTeamScore ✅ → 接 GameState MemberIconInfoList 真数据 | 7 | GameState 字段 🔩 | S | — | 主要是数据接线 |
| P2-4 | APBDataStatistics + GetDataStatisticsInfoForDGS 客户端触发（PlayerJoinMatch + ForDGS 上报闭环，gap_audit 定 P4） | 8 | 在线栈 ✅ r42 | M | ❌ native | metaserver 端 69 路已就绪（69/77 e2e 全绿） |
| P2-5 | 回大厅 travel：WaitingPostMatch→LeavingMap + PBGameMode_Menu_BP✅/GameStateMenu fader✅ 的对接 + GameSession.CurrentGameMatchReporter | 8 | — | S | — | 部分已 port，缺状态联动 |
| P2-6 | 经验/解锁落地：CalculateMatchExperience ✅（BP 语句级）→ UPBPersistentUser（PBPersistentUser_BP_C 草稿 ✅） | 8 | — | S | ✅ | 纯计算已验证，缺持久化接线 |
| P2-7 | ScoringSpreeNotify 完整逻辑 + Capture 音效表（InGame_GameEffect StringTable 引用） | 4 | — | S | 🟡 | 类对象已可 Create；文案表需资产面 |

## 依赖主线（一页话）

```
P1-1 武器 ──→ P0-1 濒死生产 ──→ P0-2 复制布局 ──┬→ P0-3 PlayerHUD(decode) ─→ P1-2 濒死 UI
（伤害源）      （GES/RPC）        （防 12-16 型）   └→ P0-4 QuickRespawn ─→ P0-5 重生 ─→ P2-5 回厅
P1-7 关卡实体（StartSpot）──↗ P0-5
P1-6 Bot ──→ PVE 对手 ──→ P5 第一局完整对局验收（含濒死不崩用例）
```

## 附：可直接开工的速赢（S 级，任何窗口可插）

1. PlayerHUD_BP_BP 超图 decode 补跑（bp-b 线 decode_full2.py 单类，~1 资产）→ 解锁 P0-3。
2. GameEffect_BP_C.InitShowKillInfo 转写（草稿 6 行，transcribe_batch v3 单类试点）。
3. 濒死三件套 widget 转写排期（草稿齐、模式库可覆盖，等 P0-3/4 数据源再接线）。
4. PBGameEventManager 布局规范决策（一句话定：新 delegate 一律 TArray<FScriptDelegate> 近似 or 对齐真布局）。
