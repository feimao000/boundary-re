# 边境社区版 · 中心逻辑服（meta server）

复刻官方 Logic Server 功能语义的服务端，改写自上游 ProjectRebound 的
BoundaryMetaServer（**AGPL-3.0**，见 `LICENSE.txt`；本目录不是 MIT）。
支持**公网部署**（不依赖"全跑在玩家本机"），也保留本地一体化形态。

## 在本机复验

建议用 Node.js 24，在仓库根目录运行。服务需要内置的 `node:sqlite`，Node 22.x 请使用 22.13 或更新的小版本。

```powershell
npm.cmd ci --prefix metaserver --omit=dev --ignore-scripts --no-audit --no-fund
npm.cmd test --prefix metaserver
```

在 Linux 或 macOS 上把 `npm.cmd` 换成 `npm`。[协议回归](test/gate.test.js) 使用临时服务副本、回环端口和内存数据库，覆盖分段读取、连续帧、心跳、固定字节回执、重连、两条连接的状态隔离、地区和模式查询，以及匹配端口的 TCP 连接和 UDP 回执。无需游戏、引擎或装备数据表。运行后会清理测试副本。

门服按连接保存在线状态，重连时从 `InMatching` 开始。请先完成 `/connectServer` 再连接门服：
`QueryPresence` 使用建连时的玩家 ID，优先采用 `BOUNDARY_PLAYER_ID`，否则取最近一次成功登录或手动设置的玩家；没有玩家时返回空 ID。
后续登录不改变已有连接的在线状态。门服协议没有独立的玩家身份字段，多个登录交错发生在建连前时无法区分，不能将此机制当成多账号认证。
档案和账号仍使用原有逻辑。测试未覆盖真实登录、专服对局或武器配装。状态正文截断时，本地实现返回错误码 5 并保留原状态。单帧正文限制为 16 MiB，长度为零或超限时关闭该连接。

手动启动时，在仓库根目录运行下列命令。缺少 `game/definitions/` 时，启动日志会提示部分数据表加载失败，装备列表为空。进度库默认写在 `metaserver/boundary-progress.db`。

```powershell
$env:BOUNDARY_BIND_HOST = '127.0.0.1'
$env:BOUNDARY_PUBLIC_HOST = '127.0.0.1'
node metaserver/index.js
```

## 部署

**见 [`deploy/README.md`](deploy/README.md)**（端口/环境变量/形态 A 纯逻辑服、
形态 B 本机托管 DS、DS 接入、部署自测清单）。下列命令在 `metaserver/` 目录运行。

```bash
npm ci --omit=dev
BOUNDARY_PUBLIC_HOST=你的公网IP node index.js
```

客户端 `-LogicServerURL=http://<服务器>:8000` 即可连入。

## 文件

| 文件 | 说明 |
|---|---|
| `index.js` | HTTP(8000) + RPC 门服(6969, protobuf) + 匹配(9000 TCP/UDP)；房间/DS 池/agent 通道/档案 push-pull/战绩 |
| `boundary-progress.js` | 玩家进度 SQLite 层（`boundary-progress.db`，自动创建） |
| `gate-stream.js` | 按大端长度字段从 TCP 字节流中读取完整帧 |
| `game/proto/`、`game/definitions/` | 协议定义与运行时定义索引（`game/definitions/*.json` 需自备，属游戏数据） |
| `web/` | Web 控制台（战绩/多人联机/开始游戏） |
| `deploy/` | 部署产物：README、env.example、Dockerfile、systemd unit、Windows 启动脚本 |
| `wire.py` | 抓包/调试用协议封装工具 |
| `test/gate.test.js` | 协议回归（临时副本 + 回环端口 + 内存库，`npm test`） |
| `test/e2e-probe.js` | 对**在跑**服务逐路发真实客户端调用面（HTTP 登录/发现 + 门服 23 路 RPC + UDP QoS），全绿 exit 0：`node test/e2e-probe.js` |

本目录全部改动沿用 BoundaryMetaServer 的 **AGPL-3.0** 许可（见 `LICENSE.txt`），不与仓库其余 MIT 部分混同。

## 环境变量（部署相关，完整表见 deploy/README.md）

`BOUNDARY_PUBLIC_HOST`（公网 IP，必配）、`BOUNDARY_GAME_DIR`（本机托管 DS 时）、
`PORT`/`RPC_PORT`/`MATCHMAKING_PORT`、`PR_MATCHSERVER_DB`（账号注册库，可选）。

## 客户端启动

```
ProjectBoundarySteam-Win64-Shipping.exe -LogicServerURL=http://<服务器>:8000
```

## 与官方服务器差距 / 路线

`docs/side-lines/metaserver/online-rpc-inventory.md`：69 个客户端 RPC 实现矩阵 + P1~P4 复刻路线。
