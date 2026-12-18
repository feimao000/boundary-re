# 边境社区版 · 中心逻辑服（meta server）

复刻官方 Logic Server 功能语义的服务端，改写自上游 ProjectRebound 的
BoundaryMetaServer（**AGPL-3.0**，见 `LICENSE.txt`；本目录不是 MIT）。
支持**公网部署**（不依赖"全跑在玩家本机"），也保留本地一体化形态。

## 部署

**见 [`deploy/README.md`](deploy/README.md)**（端口/环境变量/形态 A 纯逻辑服、
形态 B 本机托管 DS、DS 接入、部署自测清单）。快速开始：

```bash
npm ci --omit=dev
BOUNDARY_PUBLIC_HOST=<你的公网IP> node index.js
```

客户端 `-LogicServerURL=http://<服务器>:8000` 即可连入。

## 文件

| 文件 | 说明 |
|---|---|
| `index.js` | HTTP(8000) + RPC 门服(6969, protobuf) + 匹配(9000 TCP/UDP)；房间/DS 池/agent 通道/档案 push-pull/战绩 |
| `boundary-progress.js` | 玩家进度 SQLite 层（`boundary-progress.db`，自动创建） |
| `proto/`、`game/` | 协议定义与运行时定义索引（`game/definitions/*.json` 需自备，属游戏数据） |
| `web/` | Web 控制台（战绩/多人联机/开始游戏） |
| `deploy/` | 部署产物：README、env.example、Dockerfile、systemd unit、Windows 启动脚本 |
| `wire.py` | 抓包/调试用协议封装工具 |

## 环境变量（部署相关，完整表见 deploy/README.md）

`BOUNDARY_PUBLIC_HOST`（公网 IP，必配）、`BOUNDARY_GAME_DIR`（本机托管 DS 时）、
`PORT`/`RPC_PORT`/`MATCHMAKING_PORT`、`PR_MATCHSERVER_DB`（账号注册库，可选）。

## 客户端启动

```
ProjectBoundarySteam-Win64-Shipping.exe -LogicServerURL=http://<服务器>:8000
```

## 与官方服务器差距 / 路线

`docs/side-lines/metaserver/online-rpc-inventory.md`：69 个客户端 RPC 实现矩阵 + P1~P4 复刻路线。
