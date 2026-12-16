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

## 6. 工具

- `RE/out/va_read.py` — VA→文件偏移 + 宽/ASCII 串读取（PE 段表在脚本里）。
- `RE/out/vtable_scan.py` — 扫 .rdata/.data 里指向给定 RVA 的 qword（函数指针表引用）。
- `RE/out/annotate_vtable.py` — 把一段 qword 表按 `symbols.tsv` 注释成 名字。
- `RE/out/rtti_scan.py` — MSVC RTTI 扫描（只扫到 524 个第三方 lib 的 COL；UE 类无 RTTI，此路不通）。
