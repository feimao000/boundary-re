# 2026-12-17 无头马拉松 — 总结与阻塞

## 目标

用 `-nullrhi` 无头客户端 + DS 自动化，复现并修复「低氧死亡后 QuickRespawn 不复活 / 镜头停在死亡态」，
验证 AutoOpen→选角→倒计时→进局→低氧死亡→QuickRespawn 全链路。**未达成**。

## 做到了什么

- **无头自动化环境**：`-nullrhi -autoopen=127.0.0.1:7777` + 游戏线程 `HeadlessFlowTick`
  （`ExecuteConsoleCommand("open ...")` → 等 `ClientSelectRole` → `ConfirmRoleSelection(FName("Vodka"))`）。
  一键脚本 `RE/out/headless_run.ps1`。
- 无头流程能走到 **match_started**，并把状态机推进到
  **RoleSelection → CountdownToStart → InProgress → WaitingPostRound**
  （需把 `FWindowsPlatformMisc::RequestExit / RequestExitWithStatus` 吞掉不让它退进程）。
- 做了大量诊断（全部临时，在 DLL 里）：
  - 崩溃栈：把 `ucrtbase!abort` 的 `int 0x29`→`int 0x3` 改掉让 VEH 抓到栈；`abort`/`exit`/`ExitProcess`/`RequestExit` hooks。
  - `[SYNC]` 每 tick 同步日志（时间戳、RoundState、conns、players、bc/lm 计数、npj 探针…）。
  - 服务器 ProcessEvent ring（256 条）在状态变化/ENDPLAY 时 dump。
  - 客户端 world 变化 + ring dump、`HandleNetworkError(FailureType=3 ConnectionLost)` 抓取。
  - `UNetConnection` 对象 0x1BA8 字节 dump（Before/After diff）。
  - `closesocket` 栈 hook（抓到 match 时 close 的栈）；`NtQueryInformationThread` 查线程起始地址；
    `thread_start.log` 线程清单。
  - `UEngine::Browse`/`UEngine::LoadMap` hook+计数（bc=1, lm=1 → 全程只在 DS 启动时被调）。
  - GameMode BP 字节码反汇编：手写解析 export 表 → `k2disasm_gm.py` → `RE/out/gm_disasm/`（13 exports）。
    `K2_OnSetRoundState` = `local final ReceiveEndPlay(2482)` stub（主 ubergraph 在 ReceiveEndPlay 里）。
    （反汇编里 FName 很多没解析出来 → 可读性差。）

## 阻塞

**无头流程在 match_started 后，客户端连接被服务器销毁 → 客户端 ConnectionLost → 回菜单。**

已确认的事实链：

1. 状态进 `RoleSelection` 前的 tick：`GameNetDriver conns=1 players=2`；下一 tick：`conns=0 players=0`（同 tick 掉光）。
2. 同窗口的 ProcessEvent ring 显示循环：
   `ClientMatchHasStarted → K2_OnSetRoundState → GetViewTarget → GetComponentByClass → IsRoundInProgress →
   K2_TurnOffHelmet → PBCharacter.ReceiveEndPlay → … → NotifyBeKilled →
   PlayerController_BP.ReceiveEndPlay → ChatComponent.ReceiveEndPlay → (新角色 BeginPlay/… spawn) → …`
   → 每 tick 循环一次。
3. 客户端收到 `UGameInstance.HandleNetworkError(FailureType=3 = ConnectionLost)` →
   `HostHasLeftTheGame` 弹框 → 回菜单。
4. `UNetConnection` 对象 diff：`PackageMap`/`OwningActor` 清零 → `UNetConnection::CleanUp` 跑过；
   UE 的 `TickDispatch` 只对 `State == USOCK_Closed` 的连接 CleanUp → **State 先被置 Closed**。
5. 抓到了 `[NET-CLOSE]` 的调用栈（tid=680，`mainCRTStartup` 主线程）：
   `1e2f709 → 91c91a → 366c99e → 368386b → 367ad58 → 366731a → 3684897 → 32686c3 → 86c204 → …`
   （按字符串：36664d0=UEngine::Browse、367a8d0=UEngine::LoadMap、931546=UIpNetDriver::TickDispatch；
   但 Browse/LoadMap 的 hook 计数（bc/lm=1）说 match 时它们没被调 → 深层的栈帧可能是 RtlCaptureStackBackTrace 的假帧。）
6. 在 `TickFlushHook` 里逐步 npj 探针定位：`u1`（调 `StartMatch()` 前）=1 → （closesocket 发生、npj=0 的 hook 读）
   → `u2/u3` 打了 =1 → **这些发生在 `StartMatch()` 这个调用内部**；且 closesocket 是另一线程（主线程 tid≠game thread）。
7. SKIP2（按栈签名 `fr[0] RVA==0x1e2f709` 跳过 closesocket）成功触发 1 次 → conns 在 `WaitingToStart` tick 还是 1，
   下一 tick（RoleSelection）仍变 0 → **跳过 closesocket 没用，State 早已 Closed**。
8. 全程 NetDriver 指针（`ndp=`）不变；不是重开 driver。无 srcdiff Travel/第二次 PostLogin 的直接日志。
9. 一度推断：切到 RoleSelection 时 GameMode_Rush_BP 的 ubergraph（K2_OnSetRoundState）销毁了 PlayerController
   → PlayerArray 清空 + conn State Closed → CleanUp → 客户端 ConnectionLost。
   **后被反证**：在 ProcessEventHook 里直接跳过 K2_OnSetRoundState 的调用（不调原函数）后，conns 仍同一拍 1→0，
   客户端照旧 ConnectionLost → 这条推断不成立。

## 13:20 更新（上面的推断被推翻之后）

- `UNetConnection+0x134`（EConnectionState，对应 NetConnection.h 的字段顺序）在 match 前是 3(Open)，之后 1(Closed)。
  用 didProc=0 最后一 tick 的快照 vs 掉线后的差异找到。
- NpjProbe 带 `st=` 读 0x134：最后一条 st=3 是 `before TickFlush.call WaitingToJoin/InvalidState … didProc=0
  drv=GameNetDriver conns=1` 那 tick；`after TickFlush.call` 之后下一 tick 就 st=1
  → 变化发生在该 tick 的 GameNetDriver `TickFlush.call`（引擎原生回调）里，早于我们调 StartMatch。
- 页面写监视（VirtualProtect 只读 + VEH + TF 单步恢复只读）只抓到一条 fa==stateAddr 的 AV：
  `rip=0x1a2659d`（函数 0x1a25fe0 内），该处是 `call 0x18e5490`（vtable+0x30，像 FMemory::Free）
  → 3→1 很可能是 Free 写堆元数据的副作用 → 真正发生的是**连接对象被 free/销毁**。
- hook 0x1a25fe0 抓调用栈：100 条同一个栈
  `G+1a3e940 → 1a36a90 → 1a4fc05 → 1a59f79 → 1a55cf0 → 19f03e7 → 19ea331 → …`，
  对应函数 1a3e6e0 / 1a369d7 / 1a4f7b0 / 1a59e10 / 1a55c7d / 19f03cd / 19ea2c0（看着像引擎线程池 worker 路径，还没认出）。
- 下一步：认这串 caller 是什么 → 谁 free/销毁连接。

## 还差什么

- 为什么 headless 流程里 K2_OnSetRoundState 会销毁 PC（手点流程不会）——需读 GameMode BP 逻辑（字节码已 dump 但 FName 解析
  乱，入口偏移 2482 还在语句中间），或找其它差异。
- 之后才是：低氧死亡 → QuickRespawn 不复活 → 修复 → 全链路验证。**都没有做**。

## 临时诊断 hook（恢复/清理时要回滚）

- HookCore.cpp：abort hook + int3 patch、terminate handler、exit/ExitProcess hook、RequestExit hook(sucked)、
  exit-chain hook(0x163efd0)、Browse hook(0x36664d0)、LoadMap hook(0x367a8d0)+gLoadMapCount/gBrowseCount、LogMemStrings。
- ServerLogicHooks.cpp：SyncLog、NpjProbe 探针、TICKHB、conn dump（DumpConnBytes 0x1BA8）、roundstate dump、
  `[SYNC]` state fields（drv/ndp/conns/players/waitJoin/bc/lm/cs/npj）、waitJoin、PostLogin SYNC；
  WaitJoin fields 读取；`get pb` etc.
- ServerEventHooks.cpp：ProcessEvent ring（gSrvEventRing）、START ring push、ENDPLAY trace（endplay_trace.log）、
  DumpSrvEventRing。
- LobbyDiagnostics.cpp：closesocket hook（含 skip 条件/1e2f709 SKIP2/thread tid logging）、shutdown hook、
  recv FAIL 日志、LogThreadStartAddr/LogAllThreads、thread_start.log、#include RoundManager.h/TlHelp32。
- ClientHooks.cpp：world state 日志、client event ring、worldchange dump、HandleNetworkError log。
- LogManager.cpp WorkerLoop / Backend.cpp heartbeat / ExternalCommandPipe listener / Entry MainThread / HotkeyThread：tids.log。
- 这些都不影响「目标问题」的修复；是调试用的，后面要清掉。
