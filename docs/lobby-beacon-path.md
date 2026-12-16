# 静态逆向：UPBLobbyManager 的 LobbyBeacon 启动路径（2026-12-16 续）

> 结论全部来自 exe 反编译（`RE/out/src_pdata`）+ SDK 布局 + 直接读 exe 常量，未开游戏。
> 意义：**修正了此前「beacon 死代码/指针永远 null」的说法**——beacon 相关类在 exe 里确有构造/初始化代码，
> 只是诊断日志显示 **Mock 匹配流程里没有走到它**。它和捕获到的自研 UDP 大厅（join/ack/roster/同步）不是同一套东西。

## 1. 两个类名怎么拿到的

`FUN_141670eb0` 里两处 `FUN_141a675c0(&"/Script/ProjectBoundary", &name, ..., size, ...)`（StaticClass 构造器）：

| getter | 类名（exe 内 UTF-16） | 大小 | 基类（SDK） |
|---|---|---|---|
| `FUN_14181ad30` | `PBLobbyBeaconListener` | 0x308 | `AOnlineBeaconHost` |
| `FUN_14181b810` | `PBLobbyBeaconHost` | 0x330 | `ALobbyBeaconHost` |

SDK 里其实有这些类（之前只搜了 spawner 名字没搜到）：
`APBLobbyBeaconClient : ALobbyBeaconClient` 0x3B8、`APBLobbyBeaconHost : ALobbyBeaconHost`（+0x280 `PBLobbyState`）、
`APBLobbyState : ALobbyBeaconState`（+0x408 `MapName` FText、+0x420 `ModeName` FText、+0x448 倒计时…）。

相关 FName 字符串（直接读 exe .rdata 得到）：
`0x14499e860` = `LobbyNetDriver`（宽字符，FName 名）
`0x14499e948` = `LobbyNetDriver`（ANSI 形式）
`0x14499e958` = `LobbySession`（传给 host 初始化）
其它：`MAPNAME` `0x1441c6a70`、`GAMEMODE` `0x144205370`、`SESSIONTEMPLATENAME`、`TeamDeathmatch`、`MATCHHOPPER`、`MATCHTIMEOUT`、`MATCHTIME`。

## 2. `FUN_141670eb0`（= UPBLobbyManager 的「启动 beacon 大厅」）

签名形如 `(UPBLobbyManager* this, FOnlineSessionSettings* settings)`；`this[0x1e]`（bool@0xF0）是防重入/已初始化标志，末尾置 1。

流程（参数/偏移已核对 SDK）：
1. `GetWorld()` = vtable+0x160。
2. 从 settings 取两个键：`FName("MAPNAME")`、`FName("GAMEMODE")` → 两个 FString（`FUN_1408d8410`）。
3. `SpawnActor(PBLobbyBeaconListener)` = `FUN_14334f5e0(world, PBLobbyBeaconListener::StaticClass(), 0, 0, spawnParams)` → 存 `this+0x110`
   （`UPBLobbyManager::PBLobbyBeaconHostListener`）。
4. `*(int32*)(listener+0x250) = _wtoi(L"Unknown") + 1` → `= 1`；0x250 在 `AOnlineBeaconHost` 里是 **ListenPort**（SDK static_assert 证实）。
   调用 listner vtable **+0x658**（bool 返回）→ 等价于 `InitHost()` 的检查。
5. 若上一步为真：`SpawnActor(PBLobbyBeaconHost)` → 存 `this+0x118`；调 `host vtable+0x660`（bool）→ 看起来是
   `Initialize(FName("LobbySession"))` 之类，把 FName 传进去。
6. `listener vtable+0x668(host)`（→ 注册 host 对象，`RegisterHostObject` 形态）；
   `FUN_1430095a0(host, listener+0xe8)`（e8 是 listener 的 NetDriverName → 改名/同步 NetDriverName）；
   `host vtable+0x668(10)`（→ 人数/参数）。
7. `host->PBLobbyState`（host+0x280）非空时：写 `state+0x408 = MapName FText`、`state+0x420 = ModeName FText`
   （SDK：`APBLobbyState::MapName`/`ModeName` 正好是这两个偏移，均为 `Net, RepNotify`）。
8. 末尾还有：`listener` 的 `*(long long*)(listener+0x230)` 取一个对象 → 调其 vtable+0x390(world) → 给它回指 `listener+0x44`，
   并把 `listener+0x238` 置 0（beacon host 的 host-list/consumer 结构）。

## 3. 谁调它：`FUN_167de00`

- **唯一引用**：数据槽 `0x14499e728` → `FUN_167de00`（在 `0x14499aa00..0x14499e7a0` 的 1972 项指针表里；
  表里大量 `0x86aff0` 共用桩 → 是 vtable/函数指针表形态，但**类名还没定**）。
  没有直接 `call` 调用者 → 它是虚函数/回调（或 UE 的 UFunction 指针表项）。
- 它做两件事（按 `FUN_1433266f0()` 结果分支）：
  - **建 `FOnlineSessionSettings`**：`FOnlineSessionSettings` 0xC0 字节；`Set("MATCHHOPPER","TeamDeathmatch")`、
    `Set("MATCHTIMEOUT",120.0)`、`Set("SESSIONTEMPLATENAME","GameSession")`、`Set("MAPNAME",world->GetMapName())`、
    `Set("GAMEMODE",…)`，并置 bPrivate/bAntiCheat 等 flag 位。
  - 调 `IOnlineSession::CreateSession/FindSessions`（虚函数 +0x48/+0x50，参数里带 `GameSession`）之后
    **调 `FUN_141670eb0( UPBLobbyManager*, settings )`**。
- 它通过 `GetGameInstance()->GetSubsystem<UPBLobbyManager>()` 拿 manager：`FUN_142ff9e90`(GetGameInstance) →
  `FUN_14164ff90`（内部 `FUN_14181ae90` = UPBLobbyManager::StaticClass，`UGameInstance::GetSubsystem` 形态）。
- 参数结构（`param_1`）**不是** UPBLobbyManager：它用到 offset 0x224 / 0x330 / 0x248 等，UPBLobbyManager 只有 0x148。
  应是 **GameMode / GameSession / GameInstance 级别的对象**（待定）。→ 待办：按写入偏移反查 SDK 类。

## 4. `FUN_141652d20` / `FUN_1416530e0`（vtable 0x14499bc88 / 0x14499c400）

- 构造函数把 FName `LobbyNetDriver` 写到 `param_1[0x1d]`（0xE8）和 `[0x49]`（0x248）——**UE NetDriverName 的常见位置**。
- `FUN_141652d20` 还读命令行 `-ExpectedTeamID=`（`FUN_1419b65c0`），`_wtoi` 后 `FString::Printf("%d")` 输出（0x145c76090 全局的 vtable+0x80）。
- `FUN_1416530e0` 设置 `param_1[0x44] = &UNK_1441dbef8`（多重继承的次级 vtable 指针形态）。
- 两个函数都**没有任何直接调用者/数据指针**（全 exe 字节搜索 0 命中）→ 很可能由 `UNetDriver` 工厂/反射按名字（`LobbyNetDriver`）创建，
  不是可直接 xref 的调用链。
- 诊断 DLL 自己曾用构造器造过 `IpNetDriver driverName=LobbyNetDriver` 并 `Listen(15000)`（日志里能看到），**这是我们注入的，不是游戏原生的**。

## 5. 修正与未决

- 之前写「beacon 未链接、beacon 指针永远 null」：**需要改成**——beacon 类有静态代码（上面 §2/§3），但
  在 `Service=Mock` 的匹配抓包流程里 `listener/host/client` 实测都是 null（diag 日志），说明**该路径在 Mock 匹配里没被触发**。
- 与自研 UDP 大厅（47584/47585，40B 广播/20B join/14B ack/roster/135478B 同步/6B keepalive）的关系：
  **目前证据看是两套**（beacon 走 UE OnlineBeacon/NetDriver；UDP 帧是 `LE32 长度 + protobuf`）。
  §3 的 `FUN_167de00` 不是那个 UDP 协议的实现。
- 下一步：
  1. 用 `FUN_167de00` 的写入偏移（0x224/0x330/0x248/0x58）反查 SDK 类，认它属于哪张 vtable（进而知道它在哪个 UI/流程被调用）。
  2. 找 `FUN_167de00` 所在的 1972 项指针表起点（0x14499aa00…），看它前面是谁的 vtable，反推虚函数槽位；
  3. 继续从 UDP 协议本身（47584 端口）找 native 处理：此前 sendto 7 个调用点全是 TFTP；`recvfrom` 在 `FUN_141e33e10`
     是 `FSocketBSD` 风格 vtable（`0x4bf65c8/0x4bf65d8` 两个表）。下一步应找 **FSocket::RecvFrom 的调用方**（虚调用，静态难）。

## 5b. 追加（同日）：三个「LobbyNetDriver」构造 + client 侧类

同一天又看到第三个写 `LobbyNetDriver` FName 的构造函数：

- `FUN_141652eb0`（552B，vtable **0x14499b5e0**）
  - 开头 `param_1[0x46] = PBLobbyBeaconClient::StaticClass()` → 离 0x230 是一个 `TSubclassOf<APBLobbyBeaconClient>`
  - 最后 `param_1[0x1d] = FName("LobbyNetDriver")`
  - 还引用 `FUN_14181efc0`（返回 0 走空分支）、`FUN_141bc5070` 等
- ⇒ 目前共 **3 个**构造函数写 `LobbyNetDriver`：`0x14499b5e0`、`0x14499bc88`(FUN_141652d20 读 `-ExpectedTeamID=`)、
  `0x14499c400`(FUN_1416530e0)。SDK 里没有任何 ProjectBoundary.*NetDriver 类 → 这些是**非反射**的 native UNetDriver 子类
  （Dumper-7 从 GObjects 枚举所有 UClass，没出现 = 不是 UCLASS 反射类）。
- `FUN_167c640` / `FUN_167bb20` / `FUN_165c830` 等也会 dyncast 到 `PBLobbyBeaconClient` 类 —— 客户端侧 beacon 也有代码。

配置层面（`RE/work/unpack_cfg/ProjectBoundary/Config/DefaultGame.ini`）：
`[/Script/Lobby.LobbyBeaconState] WaitForPlayersTimeRemaining=10.0`、`[/Script/Engine.GameSession] MaxPlayers=10`
→ Lobby 插件确实是默认启用的（虽然这条只是引擎默认配置）。

**采样口径修正**：diag 的 lobby 转储约 0.5–1s 一次（一份日志约 113 次），不是长时间连续；
`CountClass` 用的是 `UPBLobbyManager::StaticClass()`/`APBLobbyBeaconListener::StaticClass()`（UObject 迭代，口径没问题）。
全量 ds 日志里 beacon 非零的 91 条 **全部** 是我们 diag 自己 `spawning APBLobbyBeaconListener` 实验（12-15 17:46）。
⇒ 「Mock 匹配流程没看到 beacon」仍是观测事实；但**不能**推论「beacon 与主线无关」——只是没在那条流程里被触发。

## 5c. 续：vtable 定位 → `FUN_167de00` = **APBGameSession 的 `RegisterServer()`**（高度可信）

### 做法
- 在指针块 `0x499aa00..0x499e7a0` 里找**删除析构**（函数体 `if (param_2&1) operator_delete(param_1, size)`，
  `func_0x00014096e7a0(param_1,0xNNN)`）→ 每个这样的入口就是一张 vtable 的 slot 0（MSVC lay out）：
  | vtable | 删大小 | 构造器（写 vptr 的 RVA）| 判定 |
  |---|---|---|---|
  | 0x499aa00 | 0x2a8 | FUN_1653c60 | ? |
  | 0x499b078 (+0x499b348 次 vtable) | 0x490 | FUN_16552f0 | ? |
  | 0x499b358 | 0x148 | FUN_16551f0 | ?（0x148=UPBLobbyManager 尺寸，待证）|
  | 0x499b5e0 | 0x330 | FUN_1652eb0 | **APBLobbyBeaconHost**（ctor 在 0x230 写 `ClientBeaconActorClass = PBLobbyBeaconClient` ✓）|
  | 0x499bc88 | 0x3b8 | FUN_1652d20 | **APBLobbyBeaconClient** |
  | 0x499c400 | 0x308 | FUN_16530e0 | **APBLobbyBeaconListener** |
  | 0x499ca88 | 0x460 | FUN_1653200 | **APBLobbyState** |
  | 0x499d0f0 | 0x348 | FUN_1653160 | ? |
  | 0x499d728 | 0x308 | FUN_1651cd0 | ? |
  | 0x499e058 | 0x358 | FUN_1651d00 | **APBGameSession（关键）** |
  - 10 张 vtable 头部模式一致（slot2=0x1bc2bd0, slot4=0x2fefe90, slot8=0x3002c40 …）→ 同族 UObject 布局。
  - 这些 vtable 的 vptr 写入点在代码里能直接搜到（`*param_1=&UNK_14499xxxx`）。
- `FUN_167de00` 位于 `0x499e728` = vtable `0x499e058` 的 **slot 218**（(0x499e728-0x499e058)/8 = 218）。
- 该 vtable 与 SDK 已知的 **AGameSession vtable** `0x145020e28` 对比：231 个槽，只有 14 个被 PB 覆盖：
  `0,104,146,203,204,207,209,213,214,218,225,226,227,229`；派生多 2 个槽(231,232)。
- 按 UE4 **GameSession.h 声明顺序**（网上 4.22 版头文件，函数与 4.27 文档一致）对齐：
  槽 203=RegisterPlayer(3参) ✓ / 204=PostLogin(2参) ✓ / 207=NotifyLogout(FName,UniqueId) /
  209=UnregisterPlayers / 213=KickPlayer / 214=BanPlayer / **218=RegisterServer** /
  225=HandleMatchIsWaitingToStart / 226=HandleMatchHasStarted / 227=HandleMatchHasEnded / 229=OnStartSessionComplete。
  已核对：203 是 3 参、204 是 2 参、225 是 void(this only) —— 对得上。
  ⇒ **`FUN_167de00` = `APBGameSession::RegisterServer()` 的 override**（“Allow a dedicated server a chance
  to register itself with an online service”）。

### 引擎侧怎么到它（UE4.22 GameModeBase.cpp，4.27 同结构）
```
AGameModeBase::InitGame(...):
  GameSession = SpawnActor<AGameSession>(GetGameSessionClass(), ...);
  GameSession->InitOptions(Options);
  if (GetNetMode() != NM_Standalone)
    if (!UOnlineEngineInterface::Get()->DoesSessionExist(World, GameSession->SessionName)
        && !GameSession->ProcessAutoLogin())
       GameSession->RegisterServer();     // → FUN_167de00
```
- `FUN_1433266f0` = **`GetNetMode(World)==NM_DedicatedServer`**（其内部 `FUN_1436cc300`
  返回 1=dedicated / 2=listen / 3=client 的枚举；NetMode 枚举值 1=NM_DedicatedServer ✓）。
  `FUN_167de00` 的 `if (cVar4=='\0')` 分支（非 dedicated）**不调用** `FUN_141670eb0`；
  真正的 beacon 启动只在 **dedicated 分支**（行 327，唯一一次调用）。
- ⇒ 逻辑链：`InitGame → RegisterServer → APBGameSession::RegisterServer → 建 FOnlineSessionSettings
  (GameSession/TEAMDEATHMATCH/MATCHHOPPER/MATCHTIMEOUT/…) → LobbyBeacon Host`。
- 过程中先取 `OnlineSubsystem`（`FUN_1408a64e0` 内部 FName "OnlineSubsystem"）——若取不到会直接 return。

### 和实测的对照（下一步的抓手）
- DS 启动参数是 `-server`，NetMode 应为 dedicated → 按引擎逻辑 `RegisterServer` 应被调用。
  但 diag 全量日志里 beacon 计数一直是 0。
- 可疑的“门槛”（都是 `DoesSessionExist` / `ProcessAutoLogin` / OnlineSubsystem 这几个先决条件）：
  1. `DoesSessionExist(World, "GameSession")` 为 true（Mock/LAN 服务可能已注册过同名 session）→ 跳过 RegisterServer；
  2. `ProcessAutoLogin()` 返回 true（有 `-auth_login=` 之类）；
  3. `UOnlineEngineInterface::Get()` / OnlineSubsystem 指针为 null → `FUN_167de00` 开头就 return（日志里
     `FUN_1408a64e0` 的第一处 `if (lVar8 == 0) goto end`）。
- 下一步静态验证：在 `AGameModeBase::InitGame` 对应函数里核对上述条件在 DS 的实参/分支；或在 diag 里
  给 `FUN_167de00` 打个计数（一次即可，不抓包）。

## 5d. 结案：为什么 beacon 一直是 0 —— **DS 是用 `open` 命令加载地图的，InitGame 时 NetMode 还是 Standalone**

### 找到 `AGameModeBase::InitGame`
`FUN_143289dc0`（RVA 0x3289dc0，585B）——反编译逐句对上了 UE4 的 `AGameModeBase::InitGame`：

```
uVar4 = GetWorld();
FUN_1408891f0(param_1 + 0x44, param_3);              // OptionsString = Options
plVar5 = (*(*this + 0x6a8))(this, ...);             // GetGameSessionClass()  → TSubclassOf<AGameSession>
plVar5 = SpawnActor(GetWorld(), class, ..., spawn);  // FUN_14334f5e0
this[0x4f] = plVar5;                                 // GameSession 字段 (0x278 ✓ SDK)
(*(*gamesession + 0x638))(gamesession, param_3);     // InitOptions(Options)   (slot 199 ✓)
... GameModeInitializedEvent.Broadcast(this) ...
iVar8 = FUN_142ffee60(this);                         // = GetNetMode(this)
if (iVar8 != 0) {
  oei = FUN_1433cc740();                             // UOnlineEngineInterface::Get()
  c = (*(*oei + 0x2f8))(oei, world, *(gs + 0x230));  // DoesSessionExist(World, SessionName)  (SessionName=0x230 ✓)
  if (!c && !(*(*gs + 0x640))())                     // ProcessAutoLogin() (slot 200 = 0x640 ✓)
      (*(*gs + 0x6d0))();                            // RegisterServer()  (slot 218 = 0x6d0 ✓)
}
```
（`FUN_142ffee60` 内部就是 `FUN_1436cc300` 的 NetMode 枚举：0=standalone / 1=dedicated / 2=listen / 3=client，
`return (cRam_145ce2404!=0)+1` 那个全局决定 1 还是 2。）

### 为什么我们实机里从没调用到它
DS 不是引擎正常的 `-server` 开局，而是 **ProjectRebound 的 server DLL 启的**：
`RE/work/ProjectRebound-src/ProjectReboundMainDLL/Server/RoundManager.cpp::StartServer()`：

```
ServerLog("[SERVER] Executing open command");
UKismetSystemLibrary::ExecuteConsoleCommand(World, L"open warehouse?game=BP_PBGameMode_Rush_PVE_Hard_C");
Sleep(8000);                      // 等地图加载
... libReplicate->CreateNetDriver(Engine, World, &"GameNetDriver");
... libReplicate->Listen(NetDriver, World, EJoinMode::Open, 7777);
```
日志原文顺序也印证：`Executing open command` → `Waiting for world to load...` → `Creating NetDriver...`
→ `Calling Listen()...` → `Server is now listening.`（`ds_log_20261216_091424.log`）

**`open` 加载地图时 NetMode 仍是 NM_Standalone（0）** → `AGameModeBase::InitGame` 里
`if (GetNetMode() != NM_Standalone)` 直接为假 → **`RegisterServer()` 被跳过**；等 DLL 后来手动
`CreateNetDriver/Listen` 把世界变成网络服务器时，`InitGame` 早就执行完了。
⇒ 与 diag 观测（GameSession 存在、listener/host 一直 null）完全吻合；不是被 DoesSessionExist/ProcessAutoLogin 挡的。

### 修复方向（最直接的一条）
**在 `Listen()` 之后补调一次 `APBGameSession::RegisterServer()`**（虚函数，vtable slot 218 → `gamesession->vptr[0x6d0]()`，
无参数无返回）。此时 World 是网络服务器（`-server` 下 GetNetMode 应为 1 = dedicated），会走 `FUN_167de00`
的 dedicated 分支 → `FUN_141670eb0` 启动 LobbyBeacon Host。
- 这一步与之前 `UpdateGameServerJoinability(true)` 的反射调用是同一类补救（那次的成功经验）。
- 调用位置：`RoundManager.cpp::StartServer()` 的 `libReplicate->Listen(...)` 之后。
- 需要拿到 GameSession 指针：`world->GameState..?` 或直接用 GameMode 的 `GameSession`(0x278) 字段 / GObjects 找
  `APBGameSession`（diag 里已经能枚举到 `PBGameSession` 对象）。
- 预期：listener 出现 → LobbyBeacon Host 建立 → 看客户端是否因此得到“assignment”。

## 5e. 实机验证：补上 `RegisterServer()` → beacon 真的起来了（2026-12-16 13:35）

改 `ProjectReboundMainDLL/Server/RoundManager.cpp::StartServer()`：在 `listening = true; ServerLog("Server is now listening.")`
之后加一段（`getObjectsOfClass(APBGameSession::StaticClass())` 找到 1 个对象 → `vtable[218](gs)`）。
- 编译：`MSBuild Payload.vcxproj /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143`（工程里写 v145 没有，
  机器上是 14.44=v143）；产物 `x64/Release/Payload.dll`；部署前备份为 `Payload.dll.pre-regsrv.bak`。
- **实机日志**（`RE/out/ds_regsrv_stdout.log`）：
  ```
  [REGISTER-SERVER] found APBGameSession objects=1
  [REGISTER-SERVER] vtable[218]=140701992410624
  [REGISTER-SERVER] APBGameSession::RegisterServer() called
  counts: lobbyMgr=1 pbBeaconListener=1 pbBeaconHost=1 pbBeaconClient=0 pbLobbyState=1 pbLobbyPlayer=0 beaconHostBase=1
  PBLobbyBeaconListener ... ListenPort=1 clients=0
  LobbyState maxPlayers=10 started=0 waitRemaining=0.000000
  ```
  ⇒ 根因判断 100% 正确。**listener/host/state 都创建出来了**。
- 注意：`ListenPort` 默认被游戏设成 **1**（`_wtoi(L"Unknown")+1`）。给 DS 命令行加 **`-BeaconPort=15000`**
  后 `ListenPort=15000`，netstat 确认 `0.0.0.0:15000` UDP 被 DS 绑定（`ds_regsrv2_stdout.log`，当前就运行在这套参数下）。
  那个 `BeaconPort=` 字符串在 exe 里确实存在（宽字符串 0x145023...区）→ 引擎的 `AOnlineBeaconHost::GetPort()` 认它。
- 客户端启动（原版 exe，配置仍是 Mock+LAN），用户点了「困难」：
  - 自定义 UDP 流程重走：join→ack→roster→**135478 成员同步** 又发了一次（`send local=47584 peer=64326 len=135478`）
  - 但 host 侧 `clients=0` / `pbBeaconClient=0` → **客户端没有连到 beacon**；UI 仍「连接超时」。
- 结论：RegisterServer 补上后 LobbyBeacon 主机活了（这是第一块骨头），但客户端还不知道/没有去连它。
  下一步：找客户端「连接 LobbyBeaconHost」的触发/地址来源（`ALobbyBeaconClient` 的 `ServerLoginPlayer` 流程；
  游戏侧 PBLobbyBeaconClient 的 spawn 点，之前找到的引用函数：FUN_167bb20 / FUN_167c640 / FUN_165c830 / FUN_1668c40 …）。
  可能这就是那条缺失的「assignment」消息要做的事（把 host:15000 告诉客户端）。

## 5f. 客户端为什么没连 beacon：找到客户端入口 `FUN_14165dca0`（要吃 FOnlineSessionSearchResult）

- 加 `-BeaconPort=15000` 后重测：DS 绑定 15000 ✓（`ds_regsrv2_stdout.log`），客户端再次走到成员同步（135478）→ 仍「连接超时」。
  DS 的 NET-CAP 里 **没有任何 15000 端口流量**，host `clients=0` / `pbBeaconClient=0` → 客户端根本没发起连接。
- 静态找到客户端侧入口：**`FUN_14165dca0(UPBLobbyManager* this, FOnlineSessionSearchResult* result)`**（0x165dca0, 1844B）
  - 从 result 里取会话信息：`*(result+0xf0)` 的 `[0xe8]` → 取 `SessionInfo`（vtable +0x78 → host FString；+0x30 → int port）
    → `FString::Printf("%s:%d", host, port)` → 存 manager+0x25(0x128)
  - **`SpawnActor(PBLobbyBeaconClient)`**（`FUN_14181b940()` StaticClass → `FUN_14334f5e0`）→ 存 **manager+0x24 (0x120)**
    （= `UPBLobbyManager::PBLobbyBeaconClient` ✓ SDK 偏移）
  - 之后绑 `FUN_141676ed0`（OnConnectionEstablished 类回调）、初始化 client…
  - ⇒ 这就是引擎 `ALobbyBeaconClient::ConnectToLobby(DesiredHost)` 在游戏的对应实现：
    **它需要一个 `FOnlineSessionSearchResult`（DesiredHost）**。
- 调用者：`FUN_141723a40(this?, FOnlineSessionSearchResult*)`（0x1723a40，9582B 反编译）
  - 它在 delegate 里作为回调被绑定：`FUN_14172fe00` 里 `puVar6[4] = FUN_141723a40`；
    这个 FUN_172fe00 还引用了字符串 `&UPBMatchmakingManager::ResetMatchmakingManager`（说明它与 MatchmakingManager 的
    重置/搜索生命周期相关）。
  - 另有 0x1722230 / 1722260 / 172226e 也在引用（Ghidra 把一条长函数拆段）。
- 结论：**客户端从未进入这个回调**（否则一定会建 PBLobbyBeaconClient 并出现 15000 流量）。
  下一步：认这个 delegate 是什么事件（找 `FUN_14172fe00` 的调用者/那个 delegate 成员的宿主），也就是
  「什么时候客户端才会拿 SearchResult 去 ConnectToLobby」——大概率正是那条缺失的 assignment 消息触发的。
- 备选：给客户端也挂 diag（或把客户端 stdout 重定向重开）看 `UPBLobbyManager+0x120` 是否为 null。

## 5g. 继续：那个 delegate 的宿主 = 一个 "发起搜索" 的函数

- `FUN_14172fe00(param_1)`（0x172fe00，1594B）是绑定回调的宿主函数，形态像 **发起一次会话搜索**：
  - `GetWorld()` → `world+0x180`（GameInstance）→ `+0xd0` 取会话对象；
  - 建一个 delegate（回调 `FUN_141724480`）→ `(**(code**)(*plVar4+0x40))(...)`；
  - `FUN_1436562c0(uVar5, param_1+0x38, ..., 0x43960000)`(300.0f) → 组织搜索参数（搜索用）；
  - 之后取 `param_1[0x30]` 的对象，`(**(code**)(*(longlong*)param_1[0x30] + 0x2a8))(obj, auStack_90, &delegate)`
    → 在这里把回调 `FUN_141723a40` 挂了上去（delegate vtable 0x1449bd460）→ **搜索完成后的回调**
    → `FUN_141723a40` → `FUN_14165dca0(manager, SearchResult)` → spawn PBLobbyBeaconClient / 连 beacon。
  - 宿主还有 `param_1+0x30`（一个会话对象）、`+0x38`...、`+0x68`、bool +0x111 等字段。
- `FUN_141704d00`（0x1704d00，33B）是**调用 FUN_14172fe00 的入口**（很小）：
  ```
  if (!this[0x30] && !this[0x111]) { clear(this+0x68); add(this+0x68, arg); FUN_14172fe00(this); }
  ```
  形态像「某个刷新事件（如播放列表/区域列表更新）→ 清缓存 → 重新开始搜索」。
- 结论/待办：
  1. 这个 `param_1+0x30` 的会话对象是什么类（看其 vtable +0x2a8 的方法），以及 `FUN_14172fe00` 在客户端到底有没有被调到；
  2. 若调到了而回调没来 → 搜索接口的完成事件没触发（可能就是那个 135478 的自研 UDP「会话搜索」没有实现 `OnFindSessionsComplete` 语义）；
  3. 若没调到 → 缺的是“开始搜索/FindSessions”的触发（UI 点击困难后走的那套 47584 广播搜索是否等价？）。

## 6. 工具

- `RE/out/va_read.py` — VA→文件偏移 + 宽/ASCII 串读取（PE 段表在脚本里）。
- `RE/out/vtable_scan.py` — 扫 .rdata/.data 里指向给定 RVA 的 qword（函数指针表引用）。
- `RE/out/annotate_vtable.py` — 把一段 qword 表按 `symbols.tsv` 注释成 名字。
- `RE/out/rtti_scan.py` — MSVC RTTI 扫描（只扫到 524 个第三方 lib 的 COL；UE 类无 RTTI，此路不通）。
