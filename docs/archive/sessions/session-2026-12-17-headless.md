# 2026-12-17 凌晨 — 无头客户端环境 + 复活链调查

接 docs/archive/sessions/session-2026-12-16-night.md（低氧崩溃 → VEH → 回滚到 21:14 基线）。

## 背景

- 电量不足，不开正常游戏客户端 → 改用 **`-nullrhi` 无头客户端** 做自动化验证。
- 回滚后的「21:14 基线」build 中 `VehFreeDetour` 对非 UObject 形状的 free 直接 `return`（没调原
  `FMemory::Free`）→ 内存泄漏：无头跑 3 分钟 11GB。已修（不管是否记录都调原 free）。
- `ClientHooks.cpp`/`Entry.cpp` 加了无头自动化（下面）。

## 无头自动化（当前 DLL 里的）

- 客户端启动参数：`-nullrhi -nosplash -clientdebuglog -autoopen=127.0.0.1:7777`
  （`RE\out\headless_run.ps1` 一键：build → 杀 guardian/游戏 → 拷贝 → 起 guardian → 等22s → 起无头客户端）
- `-autoopen=` → Entry.cpp 起个 worker thread：Sleep 20s → `gHeadlessFlowRequest=1` → Sleep 12s → `=2`
- **所有 UE 调用在游戏线程**：`ClientHooks.cpp: HeadlessFlowTick()`（挂在 ProcessEventHookClient 尾部）
  - req==1：`UKismetSystemLibrary::ExecuteConsoleCommand(w, L"open 127.0.0.1:7777")`（之前先 store(0) 防递归）
  - req==2：找 PC → `APBPlayerController::ServerConfirmRoleSelection(FName("Vodka"))`（EPBRoleName 代号：
    Vodka/Probe/Leeway/Shielder/Spiker/Fixer）；每 2s 重试，RoundState 出现 Countdown/InProgress 就停
  - `thread_local inTick` 重入保护（GetPlayerController 等 SDK 调用会走 ProcessEvent 再进 hook → 递归死）
- 结果：无头客户端能 主菜单 → open → 连上 DS → ServerConfirmRoleSelection → DS match_started 流程跑起来。

## 当前卡点：DS 在 match_started 后 ~瞬间 死掉（只在无头自动化流程里）

- 手动 UI 点选角色的旧流程里，match_started 之后 DS 会继续
  （`ClientStartRoleSelection → ClientSelectRole → ClientReadyAtStartSpot… → CountdownToStart → InProgress`）。
- 无头流程：`ClientRestart / ClientSetCameraMode / ClientSetRotation / ClientRestartAtStartSpot /
  ClientMatchHasStarted → [SERVER_LIFECYCLE] match_started` → 发送 4xx 字节包 → 收 18B/9B → **日志终止**。
- 最初以为 AV，但 server VEH（`ServerCrashVeh`，只打 AV）从没命中。
- Windows 事件日志：`0xc0000409` P9=7 `FAST_FAIL_FATAL_APP_EXIT`，`ucrtbase.dll+0xa527e`
  = `abort()+0x4e`（`mov ecx,7; int 0x29`）→ 即 **abort()**，但 fastfail **不经过 VEH/SEH**。
- 试了：HKCU WER LocalDumps（没产生 dump；HKLM 无权限）；
  hook `ucrtbase!abort` 导出入口（没命中 → 不是走导出进去的？）；
- **有效招法**：把 ucrtbase!abort 的 `int 0x29`（CD 29, abort+0x4e）原位改成 `int 3`（CC），
  断点异常走正常分发 → 我们的 ServerCrashVeh 收到 code=80000003 → 写 `RE/out/srv_bt.log`（同步 fopen）。
  - InitServerHooks 里：找 abort 前 0x70 字节内的 `B9 07 00 00 00 CD 29` 模式 → VirtualProtect → p[i+5]=0xCC。
  - 命中过一次（但**不稳定**，多次运行只有部分能拿到 srv_bt.log）。
- srv_bt.log 里捕获的栈：`ucrtbase!terminate`（+0x1e）、`_execute_onexit_table`、
  `__dyn_tls_dtor`、`dllmain_crt_process_detach`、`dllmain_dispatch`、`_DllMainCRTStartup` +
  Payload 的若干帧（0x631c3 / 0x63575 / 0x63695 / 0x636dc …）。
  → 看起来是 **进程退出（DLL_PROCESS_DETACH / atexit / TLS 析构）阶段 → std::terminate → abort**。
  → 也就是 match_started 之后**有人让进程 exit/退出**，在退出清理里 abort。
- 试了 `std::set_terminate(ServerTerminateHandler)`（写 what()+RtlCaptureStackBackTrace 帧）→
  加了以后连续几次没有 srv_bt.log（可能 terminate handler 没走到 / 又走了别的路）——待查。
- 加了 `RtlLookupFunctionEntry + RtlVirtualUnwind` 展开（SRV-UNWIND 行）→ 还没拿到过（上面那种不稳定）。

## 关键代码位置

- `ProjectReboundMainDLL/Core/Entry.cpp`：VEH、VehFreeDetour（含泄漏修复）、`-autoopen` worker。
- `ProjectReboundMainDLL/Hooking/ClientHooks.cpp`：`gHeadlessFlowRequest`、`HeadlessFlowTick()`（游戏线程）。
- `ProjectReboundMainDLL/Hooking/HookCore.cpp`：`ServerCrashVeh`、`ServerBtReadStack`、abort hook、
  int3 补丁、`ServerTerminateHandler`、`InitServerHooks` 尾部。
- 日志：`RE/out/client_probe.log`（headless: 行）、`RE/out/srv_bt.log`（breakpoint 栈）、
  `RE/out/ds_clean_stdout.log`、`ds_clean_history_*.log`、`ds_autorestart.log`。
- 工具：`RE/out/headless_run.ps1`（-SkipBuild 可选）。

## 注意 / 坑

- `headless_run.ps1` 会 kill 所有 CommandLine 含 `ds_autorestart|tail_from_now` 的 powershell —— **驱动命令行别带这些字样**，
  否则会把自己（调用方）杀掉（exit -1）。
- `-autoopen` 的 worker 只要 set 标志；**任何 UE 调用必须游戏线程且防重入**（我们踩过两次递归：ExecuteConsoleCommand、GetPlayerController）。
- `ServerLog` 是异步的（队列 + worker）→ 崩溃瞬间不能用于取证；用 `fopen/fprintf/fflush` 同步写文件
  （`srv_bt.log`）。
- 曾把 HKCU LocalDumps 注册表项写了（`HKCU\Software\Microsoft\Windows\Windows Error Reporting\LocalDumps\ProjectBoundarySteam-Win64-Shipping.exe`
  → DumpFolder `RE\out\werdumps`, DumpType 2），没见效果；留着无害。
- 时间线证据：client_msg_trace 里 261779453 `ClientBeKilled` 后 PC 的 Client RPC（InstigatedAnyDamage 等）在
  261779562 还有；之后到 ServerQuickRespawn(261782875) 没收到 `ClientRestart` 等；
  respawn 后 `OnRep_Pawn` 到了、`AcknowledgedPawn`(客户端内存) 仍 0 → 客户端没执行 ClientRestart_Implementation。
  （这是更早一局 22:40 的观察，见上文）

## 00:20 新增：抓到 exit 的调用者

- 加 hook：`ucrtbase!exit` / `_exit` / `kernel32!ExitProcess` → `LogBacktraceSync` 写 srv_bt.log。
- 结果（srv_bt.log）：
  ```
  [SRV-EXIT]     ... G+40d4010 7ffda40cdda7 7ffda4e59c5c
  [SRV-EXITPROC] ... G+40d4010 7ffda40cdda7 7ffda4e59c5c
  ```
- `G+40d4010` = 游戏 exe `0x40d3ea8..0x40d4019` (FUN_1440d3ea8) 里调 exit 的指令；旁边 0x40d401c(18B) `entry()` —
  这就是 MSVC CRT 的 `__scrt_common_main_seh` / `invoke_main` 的 main() 返回 → exit 路径。
- 结论：**match_started 之后游戏的主循环 main() 返回了**（GIsRequestingExit / 主动退出 / UE fatal 之类）→ 主线程走 CRT
  退出清理（dllmain_crt_process_detach → __dyn_tls_dtor → … → std::terminate → abort）。
  之前看到的 terminate/abort 只是**退出的副作用**，不是根因。
- 试过把 HeadlessFlowTick 里 `ServerConfirmRoleSelection` 换成客户端侧 `ConfirmRoleSelection(FName)` — 结果一样（DS 照样死）。
- 对比手点流程 vs 无头流程 match_started 前的 SRV-RPC：
  - 手点流程多：`ClientRefreshRolePreOrderingInventory` x6、`ClientRefreshRoleEquippingInventory` x1
  - 其余相同：ClientRestart / ClientSetCameraMode x2 / ClientSetRotation / ClientRestartAtStartSpot / ClientMatchHasStarted
- 下一步：查「是谁让 main 返回」——UE4 里多半是 GIsRequestingExit 被置（RequestExit / FatalError / 游戏自己的退出逻辑），
  可考虑 hook `FPlatformMisc::RequestExit` 或在 GEngine/GameInstance 退出路径上找调用者；也看 PBGameState_BP
  ubergraph（`RE/out/src_pdata` 反编译）里 match_started 后本该做什么（手点流程是 ClientStartRoleSelection）。

## 00:35 — 等 ClientSelectRole 修正后，match_started 前 RPC 序列与手点流程一致

- `HeadlessFlowTick` 现在等 `gHeadlessSawRoleSelect`（客户端 hook 看到 `ClientSelectRole`/`StartRoleSelection` 事件）才发确认
  （`headless: saw role-select event` 日志）。
- 修正后 headless DS 的 SRV-RPC 列表和手点流程**逐项一致**：
  `ClientRefreshRolePreOrderingInventory` x6 / `ClientRefreshRoleEquippingInventory` / `ClientRestart` /
  `ClientSetCameraMode` x2 / `ClientSetRotation` / `ClientRestartAtStartSpot` / `ClientMatchHasStarted` /
  `ClientSelectRole` / `ClientGotoState`。
- 仍然：match_started 后 7s 左右 DS exit（main return），没有 `ClientStartRoleSelection`（手点流程有）。

## 00:30 — AV 在 exit 之后（清理阶段）

- ServerCrashVeh 的 AV 分支改为同步写 srv_bt.log 后捕获到：
  `[SRV-VEH] AV addr=80000001e rip=7ffd81a5a248` → payload rva 0xa248 →
  PDB: `std::_Tree_val<...>::_Insert_node`（某个 std::map/json 插入，map 内存已坏）。
- 日志顺序是 [SRV-EXIT] → [SRV-EXITPROC] → [SRV-VEH] AV：AV 发生在 exit 之后 = 退出清理的副作用，**不是根因**。
- 结论仍是：match_started 后有人让主循环结束（main 返回 → exit）。

## 01:00 — 精确时间轴：exit 跟在「进入 RoleSelection」后面（不是定时器）

- `SyncLog` 加毫秒时间戳；`[SYNC] before/after TickFlush.call <MatchSubState>/<RoundState> roleRemain=.. didProc=..`。
- 含 5s 延迟的 run：00:48:22 DS 起 → 00:49:32.030 match_started → WaitingToStart ×2 → 00:49:32.044 RoleSelection
  roleRemain=20 → 00:49:32.046 exit。不带延迟的 run：00:46:28 起 → 00:47:32.697 match_started → .714 RoleSelection → .716 exit。
  → 延迟只把整条时间线推后；**exit 始终紧跟 RoleSelection 进入**（~2 个 tick），不是固定 65s 定时。
- 正常 run 的 `[TICKHB]`（1s）在 match_started 后没出现是因为 `ServerLog` 异步队列随进程死丢失——不是没 tick。
  `[SYNC]` 同步写证明 match_started 后还跑了 4 个 TickFlush。
- **服务器 ProcessEvent ring（256 条、过滤 SMSystem.SMInstance.Tick）在 exit hook 时 dump**（`[SRV-EVENTS]`）：
  RoleSelection 后每 tick 重复一遍 spawn 序列：
  `GameModeBase.InitStartSpot → PBCharacter_BP.ReceivePossessed → NotifyBePossessedByLocalPlayer → PlayerController.ClientRestart
   → ClientSetCameraMode → ClientSetRotation → anim BlueprintInitializeAnimation ... BeginPlay ... BlueprintPostEvaluateAnimation`
  （4 个 tick，每 tick ~64 个事件）→ 然后 EXIT。这个重复 spawn 循环在手点流程也有（ClientRestart ×155 /
  ClientSetCameraMode ×151 / ClientReadyAtStartSpot ×792），**不是异常**。
- 客户端在 match_started 那一刻收到：ClientSetHUD / ClientVoiceHandshakeComplete / ClientEnableNetworkVoice /
  ClientCapBandwidth / ClientGotoState / ClientUpdateLevelStreamingStatus（和 PostLogin 序列一样）。
  但 PostLogin hook 同步打点只有一次（连接时）→ 不是第二次登录，应是 BP 直接调的。
- 试过把 delay 加在 headless（`gHeadlessRoleSelectAt`，`ClientHooks.cpp`，5s）；还有其他同步诊断代码：
  `SyncLog`（ServerLogicHooks.cpp，时间戳）、TICKHB（200ms，日志异步会丢）、`[SRV-EVENTS]` ring
  （ServerEventHooks.cpp: gSrvEventRing[256][112], gSrvEventRingPos, DumpSrvEventRing; HookCore.cpp 的
  LogBacktraceSync 在写 SRV-EXIT 后调 DumpSrvEventRing），PostLogin 进入/返回的 SYNC 行。
- **坑**：driver 命令行带 ds_autorestart 之类关键词会被 headless_run.ps1 的 kill 循环连坐；被杀了以后**旧脚本
  还会继续跑** → 可能两个 client / 两个 guardian 交错（00:45 那次出现 2 个 client）。修法：另起一次清理
  （kill guardian/cmdline-match + 所有 ProjectBoundary 进程）再单独跑脚本。

## 01:10 — 抓到 RequestExit 的调用链（hook FWindowsPlatformMisc::RequestExit）

- 由 exe 里 UTF-16 字符串 `Win RequestExit`（RVA 0x4b7fbd0）的 3 个 lea 引用（xrefs.tsv）定位到函数：
  - **0x19efee0 = FWindowsPlatformMisc::RequestExit(bool Force)**（68B：Force? TerminateProcess : PostQuitMessage(0)）
  - **0x19eff30 = FWindowsPlatformMisc::RequestExitWithStatus(bool,uint8)**
  - 0x19eed95 = 另一些 Windows 处理
- Hook RequestExit 后 srv_bt.log 得到 `[SRV-REQEXIT]` 返回地址链（G+RVA）：
  `163f017 → 1631e04 → 31dcd41 → 3340560 → [payload detour] → 2ff16ac → 3502cdf → 33a769a → 33a5fcb →
   908ac6 → 33e051d → 93155f → d993f0 → d8abec → 33501c6 → 32686dc → 86c204 → 872d2c → 872daa → 874044 → 87cc14 → 40d3fae`（后面 ntdll）。
- 直接调用 RequestExit(0) 的函数 = **0x163efd0(param_1, float param_2)**：
  `cVar1 = FUN_1433266f0(); if (cVar1 && param_2 <= 0.0) RequestExit(0); else 处理...`
  它的 caller **0x1631dd4**: `if (vfunc(0x6b0) < 1 && !vfunc(0x9d8)) FUN_14163efd0();` → 像「没有玩家了 → 退出倒计时」。
  再上层 0x31dcd00 → 0x33403e0（内部 `call [rax+0x540]` vcall 回到这条链）→ 0x2ff1620 ... 直到 0x86ba40/0x8729c0（engine loop 附近）
  → 疑似 UE 的「最后玩家离开/等待超时 → 请求退出」官方逻辑。
- 在 TickFlush 的 SYNC 行加了 `conns=<NetDriver->ClientConnections.Num()> players=<gs->PlayerArray.Num()>`：
  RoleSelection 那两行是 `conns=0 players=2`；但 conns 在 match_started **之前**就是 0/1 交替（可能一帧里两次 TickFlush
  调用来自不同 NetDriver，或读数不可靠）→ 不能据此断定断线。
- ReqExitDetour 里也打 `NumPlayersJoined` = 1。
- 相关代码：HookCore.cpp `gReqExitHook/gReqExitStatusHook`、`ReqExitDetour/ReqExitStatusDetour`（BaseAddress+0x19efee0 / +0x19eff30）。
- 下一步：确认 vfunc(0x6b0) 是不是玩家数（hook 0x1631dd4/0x163efd0 打 this/参数），或直接查「为什么进 RoleSelection 时玩家/连接没了」。

## 01:15 — 退出链的参数：p2=600（startup）与 p2=0（RoleSelection 后）

- hook `0x163efd0` 打 p1/p2/vtable：每个 DS 生命周期只被调 **2 次**：
  - **p2=600.000**，01:05:03.317（启动时）：call chain `G+1644056 → G+36bebae → G+367c06e → G+3666e28 → G+3684897 → G+32686c3 → G+86c204`
    其中 `0x1644040`: `FUN_14163efd0(param_1, *(float*)((char*)param_1 + 0x3fc))`
    → +0x3fc = **APBGameMode::WaitingFirstPlayersToJoinBeforeShutdownServer**（值 600，10 分钟）。
  - **p2=0.000**，01:06:15.760（match_started 01:06:15.755 → WaitingToStart → RoleSelection 后）→ RequestExit(0)。
    上一调用者是 0x1631dd4（经 vtable 从 0x31dcd00 调过来）。
  - 两次间隔 ~72 秒。
- TickFlush 的 SYNC 行里加了 `waitJoin=` 读同一字段：一直 **600**（直到最后一 tick 没变）→ **p2=0 不是这个字段倒计时归零**，
  是 0x1631dd4 那条路径直接传的 0。
- p1（APBGameMode 实例）首 qword = vtable，vtRva=0x498a628（在 exe 里）。slot 0x6b0 → 0x3282b50 (func 0x3282aa0 内),
  slot 0x9d8 → 0x162bcf0：`if (vfunc(0x6d0)==0) return 0; if (param_1[0x81] != g145c75e50) return 0; return 1;`
  （可能对应 SDK 的 `ReadyToExit_WaitingToStart` 一类）。
- `0x1631dd4`: `if (vfunc(0x6b0)() < 1 && vfunc(0x9d8)() == 0) FUN_14163efd0(this, 0);`
  然后 0x163efd0: `if (FUN_1433266f0() && p2<=0) RequestExit(0)`。
- 这次改的 `gExitChainHook`/`ExitChainDetour`/`SafeReadPtr` 在 HookCore.cpp；SYNC 行多了 waitJoin。
- 待查：vfunc(0x6b0) / 0x9d8 到底检查什么；或者「为什么进 RoleSelection 就满足这个退出条件」。

## 01:17 — 重大进展：吞掉 RequestExit → 状态机跑到 InProgress

- `ReqExitDetour` / `ReqExitStatusDetour` 改成**不调原函数（swallow）** → 游戏继续跑。
- 状态机完整推进（SYNC 日志，60 次/秒）：
  - RoleSelection roleRemain 20→…→0（~20s）
  - CountdownToStart 4→0（~4s）
  - **InProgress**（~302 次 TickFlush ≈ 5s）
  - WaitingPostRound（~256 次 ≈ 4s）
  - → 之后一串 `[SRV-VEH] AV`（addr=3d0 rip=7ff6f5de28c0 ...；addr=8 rip=7ff6f61c5cc5 ...）
    + 多次 `[SRV-REQEXIT]`（不同链：G+8740a7 / G+19ea3aa …
    ）、`[SRV-EXIT]` → DS 死 → 01:15:27 guardian 重启。
- 也就是说：之前 match_started 后进 RoleSelection 就 RequestExit 的那个「无玩家 → 退出」判定，可以被吞掉；
  流程能一直到 InProgress。
- 客户端 trace 在 match_started 时刻收到 6 条 SetHUD burst 后又**完全没有事件**（01:14:48 之后）→ RPC 没到客户端
  （和此前死亡后 Client RPC 不到的现象一致）。
- InProgress 只 ~5s 就 WaitingPostRound —— 待查原因（可能没人确认 in-match 角色 / 没人活着 / 没 spawn）。
- 下一步：看 InProgress → WaitingPostRound 的原因；客户端为何收不到后续 RPC；把死亡/QuickRespawn 跑出来。

## 01:22 — 连接断在 WaitingToStart→RoleSelection 的那 11ms

- SYNC 行加 NetDriverName：`drv=GameNetDriver conns=1` @01:19:06.882（WaitingToStart）
  → 11ms 后 `drv=GameNetDriver conns=0 players=0` @01:19:06.893（RoleSelection roleRemain=20）。
  （之前 conns 0/1 交替 = 两个 NetDriver：GameNetDriver 与 IpNetDriver_2147478128；不是读数坏）
- RoundState 变化时同步 dump 256 条 ProcessEvent ring，RoleSelection 进入时最后的事件：
  `ClientMatchHasStarted → PBGameMode_Rush_BP_C.K2_OnSetRoundState → GetViewTarget → GetComponentByClass →
   IsRoundInProgress → K2_TurnOffHelmet → PBCharacter_BP.ReceiveEndPlay → ActorComponent.ReceiveEndPlay... →
   BPCharacter_BP.ReceiveDestroyed → ... → AnimInstance.BlueprintPostEvaluateAnimation`
  → 进 RoleSelection 时角色被销毁（同时 players=0, conns=0）；**没有** `ClientStartRoleSelection`（手点流程有）。
- 也就是说：状态机到 RoleSelection 后（吞掉 RequestExit 后还能继续到 InProgress→WaitingPostRound），
  但玩家连接已经没了，所以后面全是没玩家的空转 + 之后 AV。
- 新增日志：SYNC 行 `drv=`、State 变化时 `[SYNC] roundstate-> X` + `DumpSrvEventRing()`。
- 代码里 RequestExit 仍处于 swallow 状态（实验）。

## 01:30 — 客户端是 ConnectionLost → HostHasLeftTheGame → 回菜单

- 客户端加了 200ms 的 world state 日志（`[CLI-PROBE] state world=<name> gm=<name>`）+ world 变化时 dump 客户端 ProcessEvent ring（`char gCliEvRing[128][112]`, `gCliEvPos`）。
- 世界变化次序：Menu2DUIOri_v7 → Warehouse（open）→ **Menu2DUIOri_v7（ServerConfirmRoleSelection 发出后）**。
- 回菜单前的事件 ring（倒数）：
  `... InGameOption_V2_C.Tick → Engine.GameInstance.HandleNetworkError → … → HostHasLeftTheGame_C.Construct →
   UMG Destruct/OnRemovedFromFocusPath → PlayerHUD_BP_C.ReceiveEndPlay → PlayerController_BP_C.ReceiveEndPlay →
   Warehouse_C.ReceiveEndPlay → ...`
- 在 `ProcessEventHookClient` 里读 `HandleNetworkError` 的 Parms：**FailureType=3（ENetworkFailure::ConnectionLost）, bIsServer=0**。
- → 客户端是被网络错误处理（ConnectionLost）带回菜单的（不是正常 travel）。
- 与服务器侧对齐：进 RoleSelection 那 11ms 里 GameNetDriver conns 1→0、players 2→0 → 客户端 ConnectionLost。
- 问题变成：**服务器为什么把连接丢了/为何 ConnectionLost**（发生在 K2_OnSetRoundState 清角色期间）。

## 01:32 — closesocket 没被调用（连接不是正常 socket close）

- 给 winsock capture 加了 `closesocket` hook（`ClosesocketHook`，记录 RtlCaptureStackBackTrace 的 G+RVA 到 srv_bt.log 的 `[NET-CLOSE]`）。
  `[NET-CAP] installed hooks=7`（之前 6）→ hook 装上。
- 整个 headless 会话 **一条 `[NET-CLOSE]` 都没有** → 11ms 内 conns 1→0 / players 2→0 不是通过 closesocket 关的；
  连接对象可能被直接销毁/清空（或走了别的路径）。正常 socket close 这条线排除掉。

## 07:45 — RoleSelection 期间的事件：每 tick「重置循环」

- 把 RoleSelection 状态变化时的 256 条 ring 折叠：**每 tick 重复同一串**：
  `… ClientSetCameraMode → ClientRestartAtStartSpot → ClientMatchHasStarted → PBGameMode_Rush_BP.K2_OnSetRoundState →
   Controller.GetViewTarget → Actor.GetComponentByClass → PBGameState.IsRoundInProgress → PBCharacter_BP.K2_TurnOffHelmet →
   ReceiveEndPlay → …ReceiveDestroyed → (ActorComponent EndPlay ×n) → MustSpectate ×2 → K2_UpdateTeamMemberInfo →
   NotifyUnequip → K2_OnHandsUndeploying → NotifyBeKilled → PlayerController_BP.ReceiveEndPlay → ChatComponent.ReceiveEndPlay →
   (new char anim/BeginPlay) → K2_InventorySpawned → ClientRefreshRoleEquippingInventory → ClientSetCameraMode → …`
  → 每 tick：杀角色 → PC ReceiveEndPlay → 又 spawn 新角色 → 再 ClientMatchHasStarted／K2_OnSetRoundState …
- 对比手点流程（match_started 之后 SRV-RPC）：`ClientStartRoleSelection`×1、`ClientSelectRole`×1、
  `ClientReadyAtStartSpot`×792、`ClientRestart`×155、`ClientRestartAtStartSpot`×2（**没有**重复的 ClientMatchHasStarted）。
  无头流程 match 后只有 `ClientReadyAtStartSpot`×5、`ClientSetRotation`×5，**没有 ClientStartRoleSelection**。
- 256 条 ring 里没有 PostLogin/StartingNewPlayer 相关事件（那 6 条 burst 的来源还没解释）；
  没有 Travel（最后一次 ClientTravelInternal 是 22:41 手点流程的）；服务器日志也没有异常行。
- 仍待解：为什么进 RoleSelection 的那一瞬 GameNetDriver 的连接没了（conns 1→0、players 2→0），客户端 ConnectionLost。

## 07:50 — 客户端 socket 层没有任何错误/关闭迹象 → 更可能是 UE 逻辑置 Closed

- 客户端也装了 winsock capture（InitClientHook → InstallWinsockCapture()），并在 recv/WSARecv 失败（r<=0 / r!=0）时
  把错误码写到 client_probe.log。
- 整个 run 没有 `[NET-CAP] recv FAIL`、`wsarecv FAIL`、`wsarecv ZERO recvd`。
- 也给 server 的 winsock entries 加了 `shutdown` hook（`ShutdownHook`, `[NET-SHUT]`）→ 0 条。
- → 客户端 ServerConnection->State==USOCK_Closed 不是 socket 层错误 / 优雅关闭；更可能是 UE 逻辑里直接
  `UNetConnection::Close()` 或直接把 `State` 置 USOCK_Closed
  （例：DataChannel.cpp `UControlChannel::QueueMessage` 队列溢出会直接 State=USOCK_Closed；
   NetConnection.cpp "Channel 0 create failed"/channel 0 closed 也会置）。
- 另外确认：客户端那 6 条 burst（ClientSetHUD…）在服务器 match 后的 [SRV-RPC] 日志里**没有**
  （server 只发了 ClientReadyAtStartSpot×5 / ClientSetRotation×5）→ 更像客户端自己 BP 的「离开游戏」清理流程调的，
  不是 PostLogin。

## 08:00 — connection 内存 diff：对象被 UNetConnection::CleanUp 清掉

- 在 SYNC 里加 `DumpConnBytes`（`[SYNC] conndump BEFORE/AFTER 0xx:` 64 行×16 字节，0x400）：
  match_started 后每 tick dump BEFORE；conns>0→0 的那 tick dump AFTER。
- diff BEFORE(07:41:24.147, conns=1, WaitingToStart) vs AFTER：
  - 0x68（SDK: PackageMap）清零、0x98（OwningActor）清零、0x58 Driver(0x58?)…等多个指针清零
    → 与 `UNetConnection::CleanUp()` 的行为一致（PackageMap=NULL；DestroyOwningActor 把 OwningActor 置 null）。
  - 0x1c8: 03→04（不确定是什么字段；EConnectionState 只有 0..3，所以不是 State）。
- UE 源码：`UNetDriver::TickDispatch` 里 `if (ClientConnections[i]->State == USOCK_Closed) ClientConnections[i]->CleanUp();`
  → `CleanUp` 是对 **State 已经 Closed** 的连接做的。
- 所以链条：State 被置 USOCK_Closed → TickDispatch CleanUp（清连接）→ conns=0、players 也清了 (DestroyOwningActor→OnNetCleanup→PC/PS)。
- 谁置的 Closed？候选：`UNetConnection::Close()`（Set State=Closed）、"Channel 0 create failed" (NetConnection.cpp:2774)、
  channel 0 closed (3633)、DataChannel 控制通道队列溢出 (1693)。Node: Close() 不关 socket（socket 关在别的路径）。
- 注意：dump 只在 match_started 之后每 tick 做（DidProcStartMatch 条件）；AFTER 因两个 NetDriver 共享 prev/cur 有误触发，
  但 BEFORE 那一份是掉线前最后一 tick 的。

## 08:05 — 抓到 closesocket 的调用栈（connection close 的路径）

- 这次 run 的 srv_bt.log 里出现了（之前 runs 没捕到）：
  `[NET-CLOSE] sock=18ec: G+1e2f709 G+91c91a G+366c99e G+368386b G+367ad58 G+366731a G+3684897 G+32686c3 G+86c204 …`
  它出现在 `07:46:07.644`（conns=1 的最后 tick）与 `[SYNC] after HandleServerMatchStarted`(07:46:07.689) 之间。
- 解析（caller → callee 链，innermost → outermost）：
  `1e2f6f0`(52B, closesocket 封装: if [p+0x28]!=-1 → closesocket, 置 -1)
  ← `91c885`(159B) ← `366c93e`(195B, 从某个数组里移除对象, vcall 0x390/0x2c0/0x2c8...)
  ← `3683847`(127B) ← `367a8d0`(4528B) ← `36664d0`(3868B) ← `3684657`(1224B) ← `32684f4`(1269B) ← `86ba40`(4200B)
- 直调点：`367ad53: call 0x3683830`（前面 `mov rdx,[r12+0x280]` = APlayerState.PawnPrivate, rcx=rsi;
  然后 `mov byte ptr [rsi+0x8a8],0`）。36664d0/3684657/32684f4/86ba40 也在 600s timeout 与 RequestExit 的链上见过。
- 之前一些 run 没捕到 NET-CLOSE（不稳定/可能走了别的路径），这次带 NET-CLOSE 的 run 里 conns 掉线与它同刻。
- 目前只能确认：match_started 那刻 **有 closesocket 被 game-mode 层的 close 路径调用**（经过 367a8d0→3683830→366c93e→91c885）。
- 另外：connection dump 的 AFTER 触发改成「DidProcStartMatch 后第一次 curConns==0 就 dump」后，AFTER 是 IpNetDriver 的 0-conns tick
  触发的（时机仍在 match_started 那刻，但 BEFORE 的 0x1000 dump 内容几乎一致、只差 28 个 4 字节字段；没找到 3→1 的 State 字段）。
- dump 已扩到 0x1000（256 行）。

## 08:25 — match_started 时发生 ServerTravel：Browse 重载 /Game/Maps/EA/Domination/Warehouse/Warehouse

- 用字符串常量认出 36664d0 = **UEngine::Browse**（strings: "Servers can't open network URLs", "Error initializing the network driver."）。
- hook UEngine::Browse（BaseAddress+0x36664d0）→ `[SRV-BROWSE]` 栈 + `[BROWSE-URL]` 把 FURL 里的 FString 读出来：
  ```
  [BROWSE-URL] ...: [P0:unreal] [P5:/Game/Maps/EA/Domination/Warehouse/Warehouse]
  ```
  → **重载当前 Warehouse 地图**（ServerTravel 型 travel：ServerTravel 设置 NextURL → 下一 tick TickWorldTravel → Browse → LoadMap）。
- 时间位置：NET-CLOSE(367ad58链) 在 07:46:07.644(conns=1)→.689(after HandleServerMatchStarted) 之间，同刻 Browse 被调。
- **手点流程里没有这个 travel**：只有 1 次 OnPostLogin（idx 2200），match_started 前后 ROOM-DIAG 的 GameState 对象名同为 _2147478578。
  → 无头流程多了一次「match_started 时重载 Warehouse」的 ServerTravel；LoadMap 把连接关了（closesocket），客户端 ConnectionLost。
- 调用栈（Browse hook 后的）：`[SRV-BROWSE] … G+3684897 G+32686c3 G+86c204 G+872d2c …`（即 3684657→32684f4→86ba40 的虚调用链）;
  3684897 处是 `call qword ptr [rbx+0x450]` 之后 `cmp eax,1`。
- 现在问题变成：**为什么无头流程 match_started 时调了 ServerTravel 重载 Warehouse，而手点流程没有**。
  （可能是 BP 里某个条件分支：例如「lobby/房间状态不对 → 重开地图」或某个玩家状态检查失败。）
- 相关 hook：`gBrowseHook`, `BrowseDetour`, `LogMemStrings`（HookCore.cpp）。

## 08:35 — 修正：Browse counter=1（只在启动时）；367a8d0=LoadMap；矛盾待解

- 加 `gBrowseCount`（BrowseDetour 里 InterlockedIncrement，SYNC 行 `bc=N`）：整个 run `bc=1`（启动时那一次），
  到 RoleSelection 也是 1 → **match 时 Browse detour 没被调用**。
- 但 match 时 closesocket 的栈里仍有 366731a（Browse 内）→ 分层：36664d0=UEngine::Browse、367a8d0=UEngine::LoadMap
  （LoadMap 的字符串"Failed to load package"/"Couldn't spawn player: %s"/"Mutator="已核对源码）。
- 也就是说：栈证据像「match 时 Browse→LoadMap」，但 hook 计数没 +1 → **矛盾**。
  可能：RtlCaptureStackBackTrace 在 safetyhook trampoline 之后偶尔给出不准确的帧；或 hook 有蹊跷。
- 之前「match_started 时 Browse 重载 Warehouse」的结论**不再确定**：那次 [BROWSE-URL] 实际上像是 DS 启动时
  `ExecuteConsoleCommand("open Warehouse")`→Browse 的 URL（启动 ring 只有这一条 ExecuteConsoleCommand）。
- 仍然确定的是：match_started 那刻有 closesocket（1e2f709→91c91a→366c93e→368386b→367ad58→366731a→3684897…），
  且该链经过了载入地图（LoadMap）相关的函数。

## 08:16 — closesocket skip 实验 & NumPlayersJoined 在 close 前从 1 变 0

- 给 ClosesocketHook 加了 skip：`if (DidProcStartMatch || canStartMatch || NumPlayersJoined>0) { log [NET-CLOSE-SKIP]; return 0; }`
  → 从未触发（SKIP=0；match 时 NET-CLOSE 照常进）。
- 在 hook 里打 npj/cs/dp：**npj=0 cs=0 dp=0**；而同一地址 `&NumPlayersJoined=7ffd81b3abe4` 的 SYNC 行先前明明 npj=1。
  加了 after TickFlush 行的 npj：`[SYNC] after TickFlush.call npj=1` (.069) → NET-CLOSE npj=0 (.07-.123)
  → **NumPlayersJoined 在这段里从 1 变成 0**。
- 搜全项目：NumPlayersJoined 只有 RoundManager.cpp:63 `int NumPlayersJoined = 0;`、ServerLogicHooks PostLogin 里 `++`，**没有任何清零赋值**。
  → 谜：同一地址值变了（可能被内存覆盖 / 或读数时机），待查。
- 另：LoadMap 计数器 `lm=1`、Browse `bc=1` 整个进程不变 → match 时 LoadMap/Browse 都没被调
  （之前栈里 367ad58/366731a 的帧是 RtlCaptureStackBackTrace 给出的假帧）。
- 这次的实验代码（都是临时诊断，可回滚）：
  - LoadMap hook `gLoadMapHook`/`LoadMapDetour`/`gLoadMapCount`（HookCore.cpp），SYNC 行加 `lm=`；
  - SYNC 加 `cs=` `npj=` `npja=`；after 行加 `npj=`；
  - ClosesocketHook 里 skip 条件（LobbyDiagnostics.cpp）+ `[NET-CLOSE]` 行加 npj/cs/dp/addr；
  - `#include "RoundManager.h"` 加进 LobbyDiagnostics.cpp。

## 08:23 — 定位：closesocket 与 npj 变 0 都发生在 `StartMatch()` 调用内部

- 在 TickFlushHook 里加了 npj 探针（`[NPJ] t1..t11` 各步、`u0..u3` around StartMatch）：
  t1..t11 全 =1 → u0(DidProcStartMatch=true)=1 → u1(StartMatch 调用前)=1 →
  **NET-CLOSE sock=... npj=0 cs=0 dp=0**（同一个 hook 读到的）→ u2/u3 没打出来
  → **在 `((APBGameMode*)AuthorityGameMode)->StartMatch()` 调用内部：closesocket 被调、NumPlayersJoined 变 0**。
- 也就是：我们 `StartMatch()` 这一调，游戏里某处就把连接关了、把我们的全局 npj 也抹成 0（怎么抹的未知）。
- 探针函数 `NpjProbe(tag)`（ServerLogicHooks.cpp），探针调用已插入各步。
- 之前「假栈帧」的结论与这条（Real 调用开始就在 StartMatch 里）有冲突，待进一步厘清——
  但 bc/lm 计数确实没变（Browse/LoadMap 没被真正调用）。

## 12:10 — closesocket 的线程 = 进程主线程(mainCRTStartup)；SKIP2 成功但连接仍断

- `NtQueryInformationThread(ThreadQuerySetWin32StartAddress)` 查 NET-CLOSE 线程的起始地址：
  tid=680 → exe+0x40d401c = `entry()`（mainCRTStartup）→ **进程主线程**。
  跑 TickFlushHook 的 game thread 是别的 tid（如 32572），也在 thread list 里。
  （LogThreadStartAddr / LogAllThreads 在 LobbyDiagnostics.cpp，写 thread_start.log；用了 TlHelp32。）
- 新的 skip 判据：ClosesocketHook 里看栈帧 fr[0] 的 RVA 是否 `0x1e2f709`（match 时那条 close 的顶层），
  是则 `[NET-CLOSE-SKIP2]` 并 return 0（不调原 closesocket）。
- 结果：SKIP2 触发 1 次（match 时那条被跳过，之后无 NET-CLOSE），**但 gamedriver conns 还是 0**、
  客户端还是 HandleNetworkError(ConnectionLost) 回菜单；状态机照样
  RoleSelection(12:09:07)→CountdownToStart(12:09:23)→InProgress(12:09:28)→WaitingPostRound(12:09:33)。
- 结论：closesocket 只是清理的一部分——`UNetConnection` 的 State 在这之前已被置 USOCK_Closed（CleanUp 已在发生）。
  跳过 closesocket 不足以保连接。
- 说明：closesocket 发生在主线程（tid 680），同刻 game thread 在 StartMatch 里；两线程交错。
  主线程这条 close 链的栈上帧（LoadMap/Browse）仍与 bc/lm 计数(1) 矛盾；未解。

## 12:17 — 全对象 dump 无 3→1 候选；NetDriver 指针不变；SKIP2 后 conns 在 WaitingToStart 还是 1、RoleSelection 变 0

- conn dump 扩到 sizeof(UNetConnection)=0x1BA8（out 65536）。修了 AFTER 触发的误拍（限定 drv==GameNetDriver 且 curConns==0）。
- 对比 BEFORE/AFTER：48 个 4 字节字段变了（0x1c8 3→4 等），**没找到 3→1 的 State 候选**。
  （不过 BEFORE 的拍摄时机有问题：didProc=1 才能拍 BEFORE → 已经是 match/close 之后的 tick 了。）
- SYNC 行加 `ndp=<NetDriver 指针>`：match 前后 GameNetDriver 的 ndp 不变（如 26bd1230200）→ 不是重建 driver。
- SKIP2 效果的进一步观察：SKIP2 生效后 `didProc=1 WaitingToStart` tick 的 `conns=1` 还在，
  下一 tick（RoleSelection）才变 0 → State=Closed 发生在 WaitingToStart→RoleSelection 之间（之后无新 NET-CLOSE）。
- UE 源码：State 置 Closed 的直接来源除 UNetConnection::Close() 外还有
  UControlChannel::QueueMessage 溢出（DataChannel 1693）、"Channel 0 create failed"(NetConnection 2774)、
  "channel 0 closed"(3633: Channels[0]==nullptr 且 reliable 计数变) 等。SimulatedClient 的 Close 无关。

## 12:22 — 综合：切 RoleSelection 时 GameMode BP 把 PlayerController 销毁了（→ PlayerArray 清空、连接 Closed）

- SYNC（SKIP2 run）：`didProc=1 WaitingToStart` tick：`conns=1 players=2`；
  下一 tick RoleSelection：`conns=0 players=0`（同 tick 全掉）。
- 之前 ring dump 这个窗口里的事件序列（每 tick 循环）：
  `ClientMatchHasStarted → K2_OnSetRoundState → … → K2_TurnOffHelmet → PBCharacter.ReceiveEndPlay → … →
   NotifyBeKilled → PlayerController_BP.ReceiveEndPlay → ChatComponent.ReceiveEndPlay → (new char anim/BeginPlay)
   → K2_InventorySpawned → ClientRefreshRoleEquippingInventory → ClientSetCameraMode → ClientRestartAtStartSpot → …`
- 拼图：**切换到 RoleSelection 时，GameMode_Rush_BP 的 K2_OnSetRoundState 把 PlayerController 销毁** →
  PlayerArray→0、UNetConnection State→Closed→CleanUp → 客户端 ConnectionLost。
  （手点流程同样进 RoleSelection，但没销毁 PC：走的是 ClientStartRoleSelection → ClientSelectRole → …）
- 未解的核心：为什么 headless 流程里 K2_OnSetRoundState 会去销毁 PC（手点流程不会）。
- 附带：conn dump 的 BEFORE 拍摄时机其实已经是 didProc=1/match 之后（didProc=0 才该是 before），所以之前「没找到 3→1」不能完全作数。

## 12:26 — PlayerController ReceiveEndPlay 的调用栈（与 RequestExit 同一尾链）

- 在 ServerEventHooks::ProcessEventHook 里对 `ReceiveEndPlay`+`PlayerController` 事件抓栈（限 30 条，写 endplay_trace.log）。
- 抓到 1 条：
  `[ENDPLAY] Function PlayerController_BP.PlayerController_BP_C.ReceiveEndPlay:
   G+300450b G+36e5c51 G+2ff530a G+2ff2132 G+3340560 7ff9…(payload hook) G+2ff16ac G+3502cdf G+33a769a G+33a5fcb G+908ac6
   G+33e051d G+93155f G+d993f0 G+d8abec G+33501c6 G+32686dc G+86c204 G+872d2c G+872daa G+874044 G+87cc14 G+40d3fae …`
- 帧关系：300450b(0x30044bd,83B) ← 36e5c51(0x36e5c20,60B, 调 vtable 0x220) ← 2ff530a(0x2ff52f7,326B) ←
  2ff2132(0x2ff20f0,420B) ← 3340560(0x33403e0,421B, 同 RequestExit 链的帧) ← …hook… ← 2ff16ac(0x2ff1620) ← 3502cdf ←
  33a769a ← 33a5fcb ← 908ac6 ← 33e051d ← 93155f ← d993f0 ← d8abec ← 33501c6 ← 32686dc ← 86c204 ← …
- 尾段和 08:23 时 RequestExit 的链**相同** → 同一条「大清理/结束」机制（0x33403e0 的 `call [rax+0x540]` 等）。
- 新增：endplay_trace.log（前述抓栈代码在 ServerEventHooks.cpp ProcessEventHook 开头）。

## 12:30 — ENDPLAY 时的 ring：还是那串循环；UIpNetDriver::TickDispatch 在链上

- 给 ENDPLAY 分支加了 DumpSrvEventRing()：5 次 dump 的 ring 尾部还是老循环
  `…ClientMatchHasStarted → K2_OnSetRoundState → GetViewTarget → GetComponentByClass → IsRoundInProgress →
   K2_TurnOffHelmet → PBCharacter.ReceiveEndPlay …`（没有新的 RPC 名冒出来）。
- 字符串识别：`0x931546` 内含 `UIpNetDriver::TickDispatch: Socket->RecvFrom: %i (%s) from %s`
  → EndPlay 的调用栈里经过 **UIpNetDriver::TickDispatch**（网络收包线程/路径）。
  结合栈（TickDispatch…→ BP VM → ReceiveEndPlay）看，是 GameMode_Rush_BP 的 K2_OnSetRoundState BP 代码自己在调
  ReceiveEndPlay 链（销毁角色/PC）。
- 注意：ring 里每 tick 有 ClientMatchHasStarted，但 [SRV-RPC] 异步 ServerLog 里没有 → 海量探针日志可能把异步 ServerLog 挤丢；
  之前「SRV-RPC 列表对比」的结论要打折扣。
- 仍未解：K2_OnSetRoundState 在什么条件下销毁 PC（headless vs 手点流程差异）；需要 BP 字节码或其它手段。

## 12:33 — 试把 k2 反汇编流程搬到 PBGameMode_Rush_BP（未成功，进行中）

- 素材：`RE/out/bp_extract/ProjectBoundary/Content/Online/GameMode/PBGameMode_Rush_BP.{uasset,uexp}`（uasset 7124B）。
- 复刻 v518 补丁：复制为 `PBGameMode_Rush_BP_v518.uasset`，字节 8..9=0x360(864 LegacyUE3Version)，12..13=0x206(518 UE4Version)
  （GameState 的 v518 就是这样改的：原 head 全 0）。
- 跑 `RE/thirdparty/UE-Explorer/UELibDump6.exe <patched.uasset> <out>`：
  能读头：`Names Count:133 Names Offset:193 Exports Count:13 Exports Offset:5340 Imports Count:53 Imports Offset:3856`；
  但**反序列化 BlueprintGeneratedClass 报错**：UDefaultProperty.DeserializeTagUE3 解析枚举值
  `/Game/Online/GameMode/PBGameMode_BP` 失败 → exit 1，没写出 exportsizes。
  （GameState BP 那次能过——可能它没有这种 default property，或者当时用了别的处理。）
- 下一步：改 UELib 跳过/宽容该默认值解析，或用 CUE4Parse 源码自己读 export 表（cue4 src 在 RE/out/cue4）。

## 13:00 — PBGameMode_Rush_BP 字节码已反汇编（自解析 export 表）

- 手写解析 export 表（跳开 UELib 的默认值解析报错）：UE4.27 FObjectExport = 4 FPackageIndex + FName + ObjectFlags(int32)
  + int64 SerialSize + int64 SerialOffset（=7124+uexp偏移）+ 尾随字段。扫出 13 个 export：
  ExecuteUbergraph_PBGameMode_Rush_BP(1359@0), ReceiveEndPlay(143@1359), SetUpScorePointsEvent(58@1502),
  K2_OnSetRoundState(139@1560), ReceiveTick(139@1699), ScorePointByKill(143@1838),
  ActiveAllCapturableZonesInTheWorld(1233@1981), PBGameMode_Rush_BP_C(330@3214),
  Default__PBGameMode_Rush_BP_C(810@3544), InheritableComponentHandler(12@4354),
  DefaultSceneRoot_GEN_VARIABLE(12@4366), SCS_Node(168@4378), SimpleConstructionScript(41@4546)。
  （顺便：这个 uasset names count 133@193, imports 53@3856。）
- 造了 `PBGameMode_Rush_BP.v518.exportsizes.txt`；复制 k2disasm.py → k2disasm_gm.py（UASSET/UEXP/SIZES/BASE=7124,
  names 133, imports 53@3856）。`gm_disasm/` 下出 13 个 .dis.txt。
- **K2_OnSetRoundState 是 stub**：`local final ReceiveEndPlay(2482)` → 进入 ReceiveEndPlay ubergraph 的 0x9B2 偏移。
  ReceiveEndPlay(11235B 文本/125 条)=主 ubergraph（3111B 脚本，含 OnSetRoundState/ReceiveTick 等所有事件体）。
  `gm_disasm/02_ReceiveEndPlay.pos.txt` 带每条语句的 pos。
- 注意：入口偏移 2482 仍在一条语句中间（[2488] 附近才有语句边界）—— 与之前文档说的 stub offset 语义对不上
  语句边界的怪现象一致，解读需小心。

## 13:02 — 反证：跳过 K2_OnSetRoundState 并不能保住连接

- 在 ServerEventHooks::ProcessEventHook 开头对 FullName 含 `K2_OnSetRoundState` 的调用直接 return（不调原函数），
  写 `[SKIP-ONSET]` 日志。
- 结果：SKIP-ONSET 只触发 2 次（该事件不是每 tick 调）；跳过之后状态机照样
  WaitingToStart → RoleSelection（roleRemain 20→…），**conns 仍在同一拍 1→0、players 2→0，客户端照旧
  HandleNetworkError(ConnectionLost)**。
- → 「K2_OnSetRoundState 销毁 PC」的推断不对（至少不是必要条件）。谁销毁 PC / 谁置 State=Closed 仍旧未解。
- 另：GameMode BP 反汇编里 24 个未解析 name index（133–199）代入 GameState names 表对不上（是 widget 名），不是同一张表；
  名字解析问题未解。

## 13:20 — State 字段 0x134 的写监视：抓到的是 FMemory::Free 的堆写（连接对象被 free）

- 用「didProc=0 最后一 tick 的 preSnap 快照 vs drop 后」的 diff 找到 State 字段：**UNetConnection+0x134**，3→1。
  （对应 UE4.27 NetConnection.h 字段顺序 State → bPendingDestroy → Handler → … → PlayerId@0x160，0x134 像 State。）
- NpjProbe 加 `st=` 读 0x134：最后一条 st=3 是 `before TickFlush.call WaitingToJoin/InvalidState … didProc=0 drv=GameNetDriver conns=1`
  这一 tick；`after TickFlush.call` 之后的下一 tick t1 就 st=1 → **State 变 1 发生在这次 GameNetDriver 的 TickFlush.call 里**
  （早于我们调 StartMatch）。
- 页面写监视（VirtualProtect 只读 + VEH + TF 单步恢复只读，ArmStateWatch/DisarmStateWatch）：
  - 在 preSnap 处 arm（TickFlush.call 前）→ 抓到海量 AV（页面其他字段的写，195k 次，handle 了）；
  - 过滤 fa==stateAddr 得唯一一条：`[STATEWATCH-STATE] rip=7ff6d742659d`（RVA 0x1a2659d，函数 0x1a25fe0 内）。
  - 反汇编 0x1a2659d 是 `call 0x18e5490`（rcx=rax=[rbp+0x60]）；0x18e5490 走全局 vtable+0x30 → 像 **FMemory::Free**。
  - → 0x134 的 3→1 很可能是 **Free 写堆元数据**（ptr 落在 conn+0x134 附近）的副作用，不是直接的 State=Closed 赋值。
  - 推断：真正发生的是**连接对象被销毁/free**。
- 自检：arm 后自己写 conn+0x134 → 立刻 `[STATEWATCH-AV]`（机制有效）；写 statewatch.log（另开文件，避免 srv_bt.log 并发 fopen 冲突）。
- 工具注意：`[STATEWATCH-AV]` 日志现在只在 fa==stateAddr 时记；gStateWatchHits 计数；Arm 在 preSnap 处每 didProc=0 tick 都会重新 arm；
  DisarmStateWatch 目前只在 u2 之前（原来写在 after-TickFlush 的已删除）。
- 下一步：hook 0x1a25fe0 抓调用栈，看是谁 free/销毁连接对象。
