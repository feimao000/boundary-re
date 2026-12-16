# 里程碑：原版客户端首次经完整官方流程进入自建 DS 对局（2026-12-16）

> 原版客户端（无补丁、官方 Shipping）→ 点击「困难」→ lobby 发现 → beacon 登录 → 自动 travel 7777 → 进入对局。
> DS = 零售 exe + ProjectRebound DLL（三处小改动，见下）。

## 成功链路（实机日志全记录）

```
[客户端] 点击困难（模式卡）
[UDP 47584↔47585] join → ack → roster → 成员同步 135478B     （自研 UDP 大厅，此前已打通）
[客户端] FUN_14172fe00 会话搜索完成回调
[客户端] FUN_14165dca0: 从 SearchResult 取 host+port → SpawnActor(PBLobbyBeaconClient)
[客户端] PBLobbyBeaconClient::ConnectToLobby(FUN_165d8a0) → 连接 host:(gamePort+1) = 127.0.0.1:7778
[DS]     pbBeaconClient=1 → pbLobbyPlayer=1   （beacon 登录成功，Server 创建 LobbyBeaconPlayerState）
[DS]     PBLobbyState started=1                （lobby 开始，倒计时/选人阶段）
[客户端] 自动 travel 127.0.0.1:7777            （无需任何注入）
[DS]     PlayerCount=2 → [SERVER_LIFECYCLE] match_started
```

## 三个必要条件（缺一不可）

### 1. 在 `Listen()` 之后手动调 `APBGameSession::RegisterServer()`
`AGameModeBase::InitGame`（`FUN_143289dc0`）在 `GetNetMode()==NM_Standalone` 时跳过 RegisterServer；
ProjectRebound 用控制台 `open` 加载地图时世界仍是 Standalone，之后才 CreateNetDriver/Listen。
→ 在 `RoundManager.cpp::StartServer()` 的 `listening=true` 之后：
```cpp
getObjectsOfClass(SDK::APBGameSession::StaticClass(), false)  // 找到 PBGameSession
void** vtbl = *(void***)gs;
((void(__fastcall*)(void*))vtbl[218])(gs);                    // RegisterServer = slot 218 (+0x6D0)
```
RegisterServer（`FUN_167de00`）会建 `FOnlineSessionSettings`
（GameSession / TEAMDEATHMATCH / MATCHHOPPER / MATCHTIMEOUT=120 / SESSIONTEMPLATENAME / MAPNAME / GAMEMODE）
并经 `FUN_141670eb0` 创建 LobbyBeacon：Spawn PBLobbyBeaconListener(AOnlineBeaconHost) → InitHost →
Spawn PBLobbyBeaconHost(ALobbyBeaconHost) → FName("LobbySession") 初始化 → 注册 host →
写 APBLobbyState 的 MapName/ModeName FText。

### 2. DS 命令行必须加 `-BeaconPort=7778`
客户端 `ConnectToLobby` 按 **gamePort+1** 计算 beacon 地址（7777→7778）。
游戏默认把 ListenPort 设为 `_wtoi(L"Unknown")+1` = **1**（`FUN_141670eb0` 里直接可见）。
引擎认 `-BeaconPort=`（exe 内有宽字符串），加上后 `ListenPort=7778` 正常监听。

### 3. 客户端 GameState 重试 tick 的 null-this 崩溃需要跳过
beacon 登录后，客户端 `APBGameState` 的 0.5s 重试 tick（`FUN_165e5b0`，读 this+0x258）
会被以 **this==NULL** 调用一次 → 原版直接崩（ACCESS_VIOLATION reading 0x258）。
→ 客户端侧 DLL 对该函数入口 hook：`this==null` 时直接 return（其余照常调用）。
成功当次日志：`gameStateRetry this=0 (NULL -> skipped)`，随后以有效 this 正常循环。

## 观测手段（客户端侧探针，Entry.cpp）
- `FUN_172fe00`（发起会话搜索）、`FUN_14165dca0`（beacon client spawn）、
  `FUN_165d8a0`（ConnectToLobby：attempt + DestSessionId 成败）、`FUN_165e5b0`（GameState 重试 tick）。
- 日志：`RE/out/client_probe.log`；DS 日志：`RE/out/ds_regsrv6_stdout.log`。

## ★ "assignment"之谜解开（2026-12-16 对局实测，BP-EVENT 记录器白捡）
官方的"分配/进局"信号 = **beacon RPC `Lobby.LobbyBeaconClient.ClientJoinGame`**，不是 47584 UDP 上的自定义消息。
实测序列（DS 日志 BP-EVENT）：
```
OnlineBeaconClient.ClientOnConnected        → beacon 连接建立
LobbyBeaconClient.ClientLoginComplete       → beacon 登录完成
LobbyBeaconClient.ClientJoinGame            → ★官方分配信号（DS 原生在 lobby 条件满足后自动发）
PBPlayerController.ClientStartWaitingToJoin → 客户端进入等待进局
PBPlayerState.ClientInitFieldMod            → 配装（field mod）下发
（随后 travel 7777 进对局，IsRoundInProgress 开始 tick）
```
两层通道的最终分工：
- **47584 UDP（自研 protobuf）**= 搜索/发现层：广播、join/ack、roster、成员同步 135478B。到此为止。
- **beacon 7778（UE 复制）**= 房间层：登录、PBLobbyState 复制（MapName/ModeName/倒计时/faststage）、
  LobbyBeaconPlayerState、**ClientJoinGame 分配信号**。
（此前盲 fuzz 7 种 protobuf 全部无效的原因：找错了通道。）
「⚠网络连接断开⚠」横幅 = ClientJoinGame → travel 后 beacon client 断开的 UI 反应；官方如何处理待查。

## 残留问题（进局后）
1. **「⚠网络连接断开⚠」横幅**：travel 进局后 beacon `clients=0`（beacon 只服务大厅阶段，进局断开是设计使然），
   游戏 UI 对 beacon 断开弹横幅。官方服务端环境下进局后 lobby/beacon 的形态（横幅是否出现、如何消除）
   未定数 —— 下一步研究方向。
2. 枪械 UI 小问题（用户判断不重要，暂搁）。
3. `HEARTBEAT PlayerCount=-1` 的短暂异常值（DS 侧 player-count getter，待查）。

## 与官方房间形态的差距（下一步课题）
- 官方：专门的 lobby 服务器承载大厅（独立于对局 DS）；房间生命周期（倒计时→选人→分配→进局→结算→回大厅）
  的状态机细节未逆向完。
- 我们的：DS 自兼 lobby（beacon host 与对局同进程）。单房间已可用；多房间/匹配池/重连等未做。

## BRT 房间的反例（用户实测，仅参考不可照抄，2026-12-16）
BRT 的房间**换角色/换枪的时机**与**自动复活计时**是两条独立计算的线，实测后果：
1. 玩家死亡后按 ESC 换角色，**换到一半就复活了**（复活定时器不等换装完成）；
2. 即使换装完成，复活后仍是**死亡前的装备和角色**（换装结果没有绑定到下一次出生）。

→ 我们服务端的设计红线：**死亡→改配装→复活必须是服务端单一状态机里的事务**
（换装请求在死亡期间挂起 → 绑定到下一次出生 → 复活时原子生效）。绝不能用两个独立计时器。

## 二进制里的官方房间状态机线索（静态已见，待逆向）
- `APBGameMode::MatchSubState`（FName，+0x408，Transient）——对局内子状态机（选人/回合/结算…）
- `PBGameState_BP`（K2 反汇编已出，docs/k2-disasm/）：`K2_StartRoleSelection`(入口1541)、
  `K2_UpdateTeamMemberInfo`(1453)、RoundHasStarted/Ended、StartMatchIntro/CountdownToStart/MatchEnding/
  ShowingMatchResult/WaitingToJoin —— 房间阶段是 **GameState 层的 BP 驱动状态机**
- `APBPlayerState::HasSelectedRole`（native，见 FUN_15a9340 CloseInGameMenu 的调用）——
  「已选角色」是 PlayerState 上的权威位
- `APBGameState::RoundEventsTimerHandles`（+0x468）——回合事件计时器由 GameState 统一持有
  （即"谁持有计时器"这个问题的官方答案：**挂在状态对象上，随状态对象生命周期走**）

## 工程位置
- DS 侧改动：`RE/work/ProjectRebound-src/ProjectReboundMainDLL/Server/RoundManager.cpp`（RegisterServer 补丁）
- 客户端侧改动：`RE/work/ProjectRebound-src/ProjectReboundMainDLL/Core/Entry.cpp`（探针 + null-this guard）
- 构建：`MSBuild Payload.vcxproj /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143`
  （工程写 v145 但机器只有 v143=MSVC 14.44，需覆盖）；产物 `x64/Release/Payload.dll` 经 dxgi 代理注入。
- 静态逆向依据：docs/lobby-beacon-path.md（vtable 定位 / RegisterServer 链 / ConnectToLobby / 端口+1）。
