# 本地 meta 服务器

改写自上游 ProjectRebound 的本地 meta 服务器实现（**AGPL-3.0**，见 `LICENSE.txt`；不是 MIT）。

## 文件

| 文件 | 说明 |
|---|---|
| `index.js` | HTTP 登录 + TCP RPC（登录/档案/资产/进度/改枪/装备/匹配等） |
| `boundary-progress.js` | 玩家进度 SQLite 层（`boundary-progress.db`） |
| `proto/Request`、`proto/Response` | 协议定义（reverse 提取，供 protobufjs 编解码） |
| `web/` | 控制页（`node index.js` 后浏览器访问） |
| `wire.py` | 抓包/调试用的协议封装工具 |
| `package.json` | 依赖 express / protobufjs / body-parser |

## 运行

```bash
npm install
node index.js
```

## 需要你自备

- `game/definitions/*.json`：由游戏 DataTable 导出的 JSON（本仓库不含，属于游戏数据）；
  导出方式见 `docs/docs_STAGE_F_METASERVER.md` 与 `docs/docs_WEAPON_ADD_PROGRESS.md`。
- `boundary-progress.db` 会自动创建。

## 客户端启动

```
ProjectBoundarySteam-Win64-Shipping.exe -LogicServerURL=http://127.0.0.1:8000
```
