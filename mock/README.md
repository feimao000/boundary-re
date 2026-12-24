# mock 模式 —— 本地服务端联调（一键测试）

把「重编译的客户端」连到「本地 metaserver」跑完整在线流程：发现 → connectServer → gate 6969 握手
→ 主菜单 RPC 批 → 15s 心跳 → 匹配三件套（Start / Query / Stop）→ 拿到 DS 地址（found）→ 释放。

**给帮测的同学**：跑 `mock\run_mock_test.ps1` 一条命令看 `=== MOCK ONLINE CHAIN: PASS ===` 即可。

---

## 目录

| 文件 | 作用 |
|---|---|
| `run_mock_test.ps1` | 一键联调：起 metaserver → seed DS 池 + 心跳保活 → 跑 online smoke → 解析本次报告 → 停服 → 输出 PASS/FAIL |
| `apply_client_mods.ps1` | **客户端修改自动化**：把仓库 `ue\Source` 的在线栈改动同步到 UE 工程 → 校验标记 → UBT 编译 |
| `ds_keepalive.ps1` | `run_mock_test.ps1` 内部用的 DS 池心跳保活循环（每 8s POST /api/ds/heartbeat） |
| `expected_output.txt` | 期望输出样例（smoke 报告关键行 + metaserver 日志关键行） |
| `.run/` | 运行产物（服务端日志、编辑器 stdout/err）—— 每次运行自动生成，gitignore |

服务端本体在 [`../metaserver/`](../metaserver/README.md)（Node.js，AGPL-3.0，见其 `LICENSE.txt`）。
客户端在线栈源码在 [`../ue/Source/ProjectBoundary/PBOnlineStack.h`](../ue/Source/ProjectBoundary/PBOnlineStack.h) / `.cpp`。

---

## 前置条件

- Windows 10/11 + PowerShell 5.1+
- UE 4.27.2 安装；`UE427_ROOT` 环境变量，或默认路径
  （`C:\Program Files\Epic Games\UE_4.27` 或 `%USERPROFILE%\Epic Games\UE_4.27`）
- 一个带 Content 的 ProjectBoundary UE 工程（默认 `C:\UEProjects\ProjectBoundary`，可用 `-Project` 或
  `PB_UE_PROJECT` 指定）
- Node.js（≥ 22.13，推荐 24）；`metaserver\node_modules` 不在的话先装：
  `npm ci --prefix metaserver --omit=dev --ignore-scripts --no-audit --no-fund`
- 端口 8000 / 6969 / 9000 空闲

> 这个 mock 模式只测「在线流程链路」（登录 → 主菜单 → 匹配 → 票据/DS 分配）；
> 实际进对局/游戏玩法不在本测试范围（那是 PIE / -game 的事）。

---

## 快速开始（两步）

### 1) 应用客户端修改（一次）

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File mock\apply_client_mods.ps1
```

它会：
1. 把 `ue\Source` 同步到 `<Project>\Source`（只写有变化的文件，幂等）
2. 校验在线栈标记（PBOnlineStack.h/.cpp、PBGenerated.h 声明、PB_GameInstance 的 `-LogicServerURL` 接线、
   smoke 的 `-online` 块、Build.cs 的 `Sockets` 模块）
3. 用 UBT 编译 `ProjectBoundaryEditor Win64 Development`

选项：`-Project <UE工程目录>`、`-SkipBuild`（只同步+校验不编译）、`-DryRun`（只看会改哪些文件）。

### 2) 跑一键联调

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File mock\run_mock_test.ps1
```

选项：`-Project <UE工程目录>`、`-KeepServer`（测试完保留 metaserver 继续折腾）、`-TimeoutSec 600`（默认）、
`-Capacity 8`（DS 池容量）、`-HttpPort 8000`。

成功时最后会打印：

```
=== MOCK ONLINE CHAIN: PASS ===
```

失败会打印 `=== MOCK ONLINE CHAIN: FAIL (...) ===` 并列哪项没过，以及 metaserver 日志路径。

---

## 客户端修改是怎么做的（`apply_client_mods.ps1` 自动化了什么）

全部改动已提交在仓库 `ue\Source`（commit `46e846c` + `1baec94`），**不用手工改文件**——
`apply_client_mods.ps1` 从 `ue\Source` 同步到 UE 工程 `Source\ProjectBoundary\` 并编译。

| 文件 | 改动 |
|---|---|
| `PBOnlineStack.h` / `PBOnlineStack.cpp`（新增，~1,200 行）| 在线栈主体：手写 protobuf wire（RequestWrapper/ResponseWrapper）、最小 HTTP/1.1（ISocketSubsystem）、gate 6969 帧协议（4 字节大端长度 + frame）、FRunnable 后台链（发现 → connectServer → 握手 → 主菜单 RPC 批 → 15s QueryPresence 心跳 → 按需 RPC 队列）、`PBRecompOnline::` 接口 |
| `PBGenerated.h`（+105 行）| 5 个在线壳类（`UPBOnlineSessionClient` / `UPBAuthManager` / `UPBPartyManager` / `UPBLobbyManager` / `UPBMatchmakingManager`）补上端口声明（SDK 里它们本来无函数）+ `UPBLogicServerLibrary` 声明 |
| `PBRecompPBGameInstance.cpp/.h` | `PB_GameInstance_C::Init` 接线：补上原本未挂接的 ubergraph 295 → ReceiveInit，解析 `-LogicServerURL` 后启动在线链（`Shutdown` 停链） |
| `PBRecompSmokeCommandlet.cpp` | `-online` smoke 块：等链 ready（http-login + handshake + batch + ≥2 心跳）→ 匹配三件套（走 `UPBMatchmakingManager` 端口 API）→ 等 worker IsFinished → 再采样断言 |
| `ProjectBoundary.Build.cs` | 依赖加 `Sockets` |
| `PBUIRecompGenSimple3.cpp` / `4.cpp` | 补 `#include "PBRecompFLPlaySoundFunction.h"`（unity 分组暴露的 include 缺口，顺手修） |
| `ue\run_smoke.py` | `--mode online`（`-world -lp -online -LogicServerURL=http://127.0.0.1:8000`）——直接跑 `run_smoke.py --mode online` 也行，但注意：**编辑器 exit=1 是既有 Content malformed-tag 基线**，此时 run_smoke 会返回 1 即使断言全过；`run_mock_test.ps1` 改为解析本次报告 `Saved\PBRecompSmoke-<runId>.txt` 的 `ONLINE chain` / `RESULT:` 行来判定 |

**在线链协议流**（`run_mock_test.ps1` 实测走通）：

```
客户端                                       metaserver (127.0.0.1)
GET /                                         → { ipv4, port: 9000 ... }            发现
POST /connectServer {playerId,platform,version} → { endpoint: 127.0.0.1:6969, gateToken(172B) }
TCP 6969: frame(gateToken) 握手回显 (JWT)
主菜单 RPC 批: QueryProgress / QueryAssets(303 items) / GetPlayerArchiveV2 /
               UpdateWeaponArchiveV2 / QueryMatchmakingRegion / QueryPlaylists ...
15s 心跳: QueryPresence
StartUnityMatchmaking → push StartCreateTicketServerCall + CreateTicketServerCall {ticketId}
QueryUnityMatchmaking → push QueryTicketServerCall {gameServerIP}
StopUnityMatchmaking  → ticket released
```

---

## 期望输出（样例见 `expected_output.txt`）

smoke 报告（`<Project>\Saved\PBRecompSmoke-<uuid>.txt`）关键行：

```
ONLINE chain http-login=1 handshake=1 batch=1(count 21) heartbeats=2 matchmaking-trio=1 (want all 1)
RESULT: 0 fail(s)
```

metaserver 日志关键行：

```
=== Client connected ===
[RECV] Start Matchmaking!
[MATCH] ticket=<uuid> user=76561198222833676 mode=Rush_PVE_Normal status=found ds=127.0.0.1:7777
[MATCH] Query user=76561198222833676 ticket=<uuid> -> found ds=127.0.0.1:7777
[MATCH] Stop ticket=<uuid> (released)
```

---

## 已知约束 / 坑（都踩过了）

1. **DS 池 TTL 60s**：metaserver 的 DS 池条目 60 秒过期（`DsPoolTtlMs`）。online smoke 从启动到
   匹配段约 90s，所以必须在测试期间 seed + 心跳保活——`run_mock_test.ps1` 已自动做
   （`POST /api/ds/pool/self {capacity:8}` + 每 8s `POST /api/ds/heartbeat {id:"127.0.0.1:7777"}`）。
   模拟心跳只发 `id` 续期，不上报 `players`，避免把仍有效的匹配票据占位清零。
   若池空：`Start Matchmaking` 仍会回包，但票据状态是 `queued`（**不披露 ticketId**）→
   Query/Stop 命中不了（日志 `no-ticket` / `(unknown)`），`matchmaking-trio` 断言可能仍过但语义没走通。
2. **ticketId 只在 found 的 push 里披露**（`CreateTicketServerCall` / `QueryTicketServerCall` JSON push）。
3. **编辑器 exit=1 是既有 Content malformed-tag 基线**——不是本测试的失败；以报告 `RESULT: 0 fail(s)` 为准。
4. **`-online` 必须带 `-lp`**：`-world` 不带 `-lp` 时 Purge 夹具的 CreateLocalPlayer 会触发
   CommonInput→SlateApplication::Get 断言（既有环境约束）。
5. **响应字段号**：41 路 P3/P4 中 30 路已用 exe 反汇编确证并回填真实响应体；11 路客户端消息表里
   没有对应响应消息 → 保持空正文（UNPROVEN），不影响登录链。
6. **端口占用**：8000/6969/9000 被占则先停旧进程（脚本会在端口被占时报错退出）。
7. 报告文件是**每次运行新生成的唯一 uuid 文件**（`Saved\PBRecompSmoke-<uuid>.txt`）；
   不要拿旧的 `Saved\PBRecompSmoke.txt`（那是无 SmokeRunId 直跑的旧文件）。

---

## 手工拆解（想自己一步步跑时）

```powershell
# 终端 A: 起服务端
$env:BOUNDARY_BIND_HOST='127.0.0.1'; $env:BOUNDARY_PUBLIC_HOST='127.0.0.1'
node metaserver/index.js

# 终端 B: seed DS 池 + 心跳保活（否则 60s 过期）
Invoke-RestMethod -Uri 'http://127.0.0.1:8000/api/ds/pool/self' -Method Post -Body '{"capacity":8}' -ContentType 'application/json'
powershell -File mock\ds_keepalive.ps1 -Id '127.0.0.1:7777' -IntervalSec 8

# 终端 C: 跑 online smoke（或直接用 run_mock_test.ps1）
$env:PB_UE_PROJECT='C:\UEProjects\ProjectBoundary'
$env:UE427_ROOT='C:\Users\<you>\Epic Games\UE_4.27'
python ue\run_smoke.py --mode online --project "$env:PB_UE_PROJECT\ProjectBoundary.uproject"
```

---

## 证据 / 相关提交

- `46e846c` — 客户端在线栈首版（PBOnlineStack + 5 类 + GameInstance 接线 + smoke -online）
- `1baec94` — 联调收口：smoke 采样竞态修复、多帧 Recv 丢 ticketId push 的修复（ReadBuf 持久化 + DrainPushes）、Query/Stop 带参（field1=userId field2=ticketId 按实测 wire 语义）
- `e3f7562` — round42 docs
- `634933d` — 41 路响应字段号确证 30 路 + 响应体回填（exe serializer 反汇编）
- `6e15a24` 等 — metaserver 69/69 路 RPC 全量实现
