# P2 匹配协议逆向记录（2026-12-15，实机验证）

本文记录从"游戏内点击匹配"到"客户端接受分配"的完整协议链路。
全部结论来自**真实客户端在线实验**（截图/埋点/抓包三方印证），非猜测。

## 实验环境

- 逻辑服：本仓库 metaserver（改造后支持票据/推送）
- DS：零售 exe 无头模式（`-server -nullrhi -pve -port=7777`），本机 127.0.0.1
- 客户端：原版 Shipping + `-LogicServerURL=http://127.0.0.1:8000`（Payload.dll 有/无各测过）

## 已验证的协议链路

### 1. 点击匹配 → StartUnityMatchmaking（gate 6969）

请求（真实字节）：`MatchmakingPayload{MatchmakingRequestorUserId=<steamid>} + GameMode`
（GameMode 实测值 = 播放列表的 Name，如 `Rush_PVE_Hard`）
响应：`StartMatchmakingResponse{StatusCode:0}`（0x18 大小的类，仅此一字段，二进制确认）

### 2. 服务器推送票据（ServerCall 机制！）

**ServerCall = 官方服务器→客户端的推送调用**，MessageId 固定 **-1**，
路径无斜杠无服务前缀。客户端全部 handler 注册表（从二进制枚举）：

```
TestServerCall / UpdateCurrencyServerCall /
StartCreateTicketServerCall / CreateTicketServerCall / DeleteTicketServerCall / QueryTicketServerCall /
ChallengeUpdatedServerCall / UnlockAssetsServerCall /
BeInvitedServerCall / InvitationRejectedServerCall /
MemberJoinedServerCall / MemberLeftServerCall / BeKickedServerCall /
MemberPromotedServerCall / MemberReadyServerCall /
UpdateDataStaticsServerCall /
CreatedChatRoomServerCall / JoinedChatRoomServerCall / LeftChatRoomServerCall / ChatMessageReceivedServerCall
```

Start 之后的推送序列（BRT local-ticket.patch 对照 + 实测客户端有反应）：

1. `WrapMessageAndSerialize(-1, 'StartCreateTicketServerCall', 空字节)`
2. `WrapJSONMessageAndSerialize(-1, 'CreateTicketServerCall', {errorCode:0, ticketId, userIds:[steamid]})`

→ 客户端 UI 从"正在连接服务器"进入"搜索比赛中"，并开始轮询 Query。

### 3. 客户端轮询 QueryUnityMatchmaking

实测两种形态：
- **显式轮询**（带字段）：`{userId(steamid), ticketId(uuid)}` —— 57 字节
- **隐式轮询**（空消息）：0 字节（搜索开始后的首次轮询）

**字段语义注意**：field1=userId(steamid)、field2=ticketId。
BRT 的 matchmaking_ext.proto 命名是反的（ticketId=1/userId=2），
以 ready-room.cjs 的 `LocalTicketRequest{repeated userId=1; string ticketId=2}` 为准。

### 4. 分配下发（found 时）

回空二进制响应后 16ms，JSON 推送：

```
WrapJSONMessageAndSerialize(-1, 'QueryTicketServerCall', {
  errorCode: 0,
  ticketId, userIds: [steamid],
  gameServerIP: "ip:port",       // BRT 拼接 ip:port
  region, packetLoss, latency, qosResults,   // 客户端 JSON 解析表里的字段族
})
```

### 5. 客户端接受分配的证据

- 埋点 `eventtracking.EventTracking/Record` 出现 **`MatchMakingSucceedDuration`**（MatchDuration=0）
- 客户端 UI 从报错变为 **"连接超时"+取消搜索**（从"连不上"推进到了"连接游戏服超时"）
- Payload.dll 在/不在均复现（无 Payload 也接受分配并轮询）

## 当前卡点：join 编排（最后一公里）

客户端接受分配后**没有**向 `gameServerIP` 发起 UE 连接。对照 BRT：

- BRT 的 join 由 **Payload.dll 客户端钩子 + DS 控制通道**编排：
  服务器向 DS 控制端口（动态端口，如 47585）发
  `{v:1, op:'prepare', runId, requestId, nonce, mode, map, clientPort, rpcPort}`，
  DS 回 `ready` 后客户端 commit 加入
- 我们的 DS 是裸零售 exe 启动（未带 BRT 的 spawn-room 凭据），
  其 Payload 控制监听对 prepare 无响应（拒绝未认证会话）
- 用 Payload 的环境复测：错误从"连不上"推进为"连接超时"（join 尝试发生但 DS 不放行）

**下一步选项**：
a) 复刻 BRT 的 DS 启动管线（room-spawn 凭据 + joinIpc room 文件 + 控制握手），点匹配→自动加入
b) 直接采用 BRT 的方式启动 DS（经 BRT.exe 房主流程），我们的服务器只做匹配/档案/社交层
c) 继续逆向客户端 join 的触发条件（K2_OnReciveLogicServerCall 的 BP 逻辑）

## 调试工具（这次沉淀）

- `RE/tools/test_gate_match.py` — 门服协议测试客户端（Start/Query/Stop）
- `RE/tools/udp7777_probe.py` — DS 端口 UDP 探针（验证 travel 尝试）
- `RE/out/poll_client.ps1` — 客户端全端口连接轮询器
- metaserver `/api/debug/gate-push` — 向在线客户端推送任意 ServerCall（黑盒试探）
- metaserver `captures/` — 门服全 RPC 字节抓包

## 追加（同日晚）：assignment 消费函数逆向（0x9ad815）

用 DecompileContaining 强制创建函数后完整反编译 `FUN_1409ad815`
（QueryTicketServerCall 的消费者，引用 errorCode + gameServerIP 两个键）：

1. `FUN_1408d6c80(body, &obj)` 解析 JSON；失败 → `state = -2`
2. 成功 → `state = 1`（匹配成功）
3. `GetNumberField("errorCode")` → 存 manager+0x48
4. `GetStringField("gameServerIP")` → 存 manager+0x28（连接目标字符串）
5. 触发 `MatchMakingSucceedDuration` 埋点（MatchDuration=0）

**实测结论**：我们推送的 JSON（含 errorCode:0 + gameServerIP:"127.0.0.1:7777"）
被客户端完整消费（状态机推进、埋点触发）。join 未发生的原因在 DS 侧准入。

### DS 侧准入机制（BRT 拼图完成）

- DS 进程启动需要环境变量：`BRT_LOCAL_SPAWN_ROOM=<房间名>`、
  `BRT_LOCAL_SPAWN_TOKEN=<64hex>`、`BRT_SHARED_ROOM=1`
  （PARTY.md：仅将这些交给本机专服进程，不给大厅/房客）
- DS 的 Payload 用 token 开启控制通道（动态端口 TCP 监听），只放行
  持同 token 的控制会话
- 逻辑服 join 时向 DS 控制端口发 `{op:'prepare', runId, requestId, nonce,
  mode, map, clientPort, rpcPort}`，DS 回 `ready` 后 commit，然后客户端
  按 `gameServerIP` 加入；DS 侧用 `clientPort` 关联玩家身份并经
  `/api/brt/v1/rooms/<room>/spawn/*`（admit/prepare/menu/leave，Bearer
  token）取玩家出生配装
- 我们的 DS 之前未带这些环境变量 → 控制通道拒绝未认证 prepare → 客户端 join 超时

### 下一步（P2 收官方案）

启动 DS 时注入上述环境变量（token 由逻辑服生成并保存），
metaserver 实现 DS 控制客户端（prepare/commit）+ spawn 配装端点，
即可完成"游戏内点匹配 → 自动加入 DS 对局"的全闭环。
