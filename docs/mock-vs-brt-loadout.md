# Mock 服务端 vs BRT 客户端钩子：改枪配件实测（用户 2026-12-16 反馈）

- **Mock（原版客户端 + 我们的 metaserver 应答 profile/loadout RPC）**：靶场 + 改枪配件**生效**。
- **BRT 启动**：改枪配件不生效（旧问题）。
- 解读：Mock 路径下 profile/loadout RPC 走的是完整官方流程，配件数据被正确下发；
  BRT 的 profile-runtime 本地接管 profile，很可能漏了/覆盖了 loadout 这一段。
- 结论：**改枪/装备这类"服务器下发的东西"，走服务端 RPC 比 BRT 的客户端 hook 更靠谱**
  → "服务端优先"的又一个论据。
