# 边境社区版 · 中心逻辑服部署指南

中心逻辑服的入口是 [metaserver/index.js](../index.js)。仅做本机通信测试时，参见 [本机复验](../README.md)。

## 架构与端口

| 端口 | 协议 | 用途 | 环境变量 |
|---|---|---|---|
| 8000 | HTTP | 登录(`/connectServer`)、匹配发现(`/`)、房间/DS 池/档案等 `/api/*`、Web 控制台 | `PORT` |
| 6969 | TCP | RPC 门服（protobuf：档案/配装/任务/通知/组队/匹配等） | `RPC_PORT` |
| 9000 | TCP+UDP | 匹配服务器（发现 payload 宣告、QoS 探测、票据） | `MATCHMAKING_PORT` |
| 7777 | UDP | 对局（DS 零售 exe 无头模式）——通常在**另一台 Windows 机器**上 | `BOUNDARY_DS_PORT` |

防火墙需放行：8000/tcp、6969/tcp、9000/tcp+udp（以及 DS 主机的 7777/udp）。

## 环境变量

| 变量 | 默认 | 说明 |
|---|---|---|
| `BOUNDARY_PUBLIC_HOST` | `127.0.0.1` | **必配**（公网部署）：对外宣告的主机名/IP，客户端被引导到这里连 6969/9000 |
| `BOUNDARY_PUBLIC_HTTP_PORT` | =`PORT` | 反代/端口映射时对外宣告的 HTTP 端口 |
| `PORT` / `RPC_PORT` / `MATCHMAKING_PORT` | 8000/6969/9000 | 监听端口 |
| `BOUNDARY_BIND_HOST` | 未设置 | HTTP、门服 TCP 和匹配 TCP/UDP 的监听地址。仅在本机运行时设为 `127.0.0.1`，对外公布的地址仍由 `BOUNDARY_PUBLIC_HOST` 指定 |
| `BOUNDARY_GAME_DIR` | 空 | **仅本机托管 DS 时配置**（Windows+游戏文件）。留空 = 纯逻辑服，`/api/launch-*` 返回 409 |
| `BOUNDARY_DS_HOST` / `BOUNDARY_DS_PORT` | =PUBLIC_HOST/7777 | 兜底 DS 地址（池为空时下发） |
| `BOUNDARY_DS_CAPACITY` | 4 | 本机 DS 容量占位 |
| `BOUNDARY_ROOM_DS_DRYRUN` | 空 | =1 时只打印 DS 命令不真正拉起 |
| `BOUNDARY_PLAYER_ID` | 空 | 一实例一账号模式（固定玩家） |
| `PR_MATCHSERVER_DB` | 相对路径 | MatchServer SQLite（账号注册库）。缺失时降级为"不校验直接放行" |

## 部署形态

### 形态 A：纯逻辑服（Linux VPS，推荐起步）

只跑 Node 服务，对局服务器由玩家的 Windows 机器（或 Windows VPS）担任，
通过 `/api/ds/register` + 心跳注册进 DS 池。下面的命令均从 `metaserver/` 目录运行。

```bash
# 建议 Node.js 24，直接运行需要支持免开关 node:sqlite 的版本（22.x 至少 22.13）
npm ci --omit=dev
BOUNDARY_PUBLIC_HOST=你的公网IP node index.js
```

systemd：见 `boundary-logic.service`（改好路径后放到
`/etc/systemd/system/`，`systemctl enable --now boundary-logic`）。

Docker：见 `Dockerfile`。

```bash
docker build -f deploy/Dockerfile -t boundary-logic .
docker run -d -p 8000:8000 -p 6969:6969 -p 9000:9000/udp -p 9000:9000/tcp \
  -e BOUNDARY_PUBLIC_HOST=你的公网IP --name boundary-logic boundary-logic
```

### 形态 B：全内置（Windows 机器，游戏文件就在本机）

额外设置 `BOUNDARY_GAME_DIR=<游戏根目录>`（如 `..\boundary-game`），即可用 `/api/launch-match`
与房间流程在本机拉起 DS/客户端（原"本地一体化"形态，联机内测方便）。
启动脚本见 `start-logic.cmd`。

### 对局服务器（DS）如何接入

DS = 游戏零售 exe 无头模式（`-server -nullrhi -pve`），只能在 **Windows + 有游戏文件**
的机器上跑。两种接法：

1. **手动/自写 agent**：机器上跑
   `ProjectBoundarySteam-Win64-Shipping.exe -log -server -nullrhi -map=<地图> -mode=<模式> -port=7777 -external=7777 -pve -online=http://<逻辑服>:8000`
   然后向逻辑服注册：
   ```
   POST /api/ds/register   {"id":"ds-1","host":"<本机公网IP>","port":7777,"players":0,"capacity":8}
   POST /api/ds/heartbeat  {"id":"ds-1","players":n}   # 每 30s，60s 无心跳会被池剔除
   ```
2. **房间流程（已内置 agent 协议）**：成员机器跑一个小 agent
   - `POST /api/agent/hello {"steamId64":"..."}` 上线
   - `GET /api/agent/poll?sid=...` 短轮询；房主 `POST /api/rooms/:id/start` 后，
     成员会领到 `{"cmd":"launch","dsAddr":"ip:7777","logic":"http://<逻辑服>"}`，
     agent 用它拉起本地客户端 `-LogicServerURL=<logic> -match=<dsAddr>`

## 验证清单（部署后自测）

```bash
curl http://127.0.0.1:8000/                      # → {"servers":[...ipv4=BOUNDARY_PUBLIC_HOST...]}
curl -X POST http://127.0.0.1:8000/connectServer \
     -H "Content-Type: application/json" \
     -d '{"playerId":"76561198222833676","platform":"steam","version":"1.0"}'
# → endpoint 应为 BOUNDARY_PUBLIC_HOST:6969
curl http://127.0.0.1:8000/api/ds/pool           # → {"pool":[...]}
curl http://127.0.0.1:8000/api/maps              # → 地图白名单
# TCP 连通性
Test-NetConnection <服务器> -Port 6969           # True
```

游戏侧：把客户端 `-LogicServerURL=http://<服务器>:8000` 启动，登录进大厅、
能查档案即中心服已生效；进对局需 DS 就绪（形态 A 需先注册一台 DS）。

## 与官方服务器的差距

见仓库 `docs/side-lines/metaserver/online-rpc-inventory.md`（69 个客户端 RPC 的实现矩阵与 P1~P4 路线）。
本部署指南对应 **P1**：中心服可公网部署。P2=房间登记/发现+匹配会话协议，
P3=商城/生涯/签到等缺失 RPC，P4=专服上报闭环。
