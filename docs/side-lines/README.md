# 支线索引（side-lines）

> 本目录是**支线**（独立任务线）的文档；主线（K2 重写）在 [`../k2/`](../k2/README.md)。
> 现状看 [`../STATUS.md`](../STATUS.md)；方向看 [`../ROADMAP.md`](../ROADMAP.md)。
> git 上只有 **main** 一条分支（无 stash / 无额外 worktree）。

## 支线 1 · 自制 pak 挂载 / 签名体系（2026-12-13） → [`pak-signing/`](pak-signing/)

- **结论**：pak 数据段明文、index 加密（自研 TOC）；`.sig` = RSA-4096 PKCS#1 v1.5 SHA-1，引擎验签；
  用小的 in-place exe 补丁（无绝对地址、ASLR 免疫）+ **我们自己的 RSA 密钥重签 `.sig`**，游戏接受并实际使用自签 pak。
- **验收**：patched exe + 自签 pakchunk99999 → Map loaded: Warehouse；流式加载；NetDriver Listen 成功。
  损坏版实验：引擎报 `CDO Constructor: Failed to find /Engine/EngineFonts/Roboto` → 证明真的读到我们 pak 的条目。
- **文档**：`pak-signing/branch-acceptance.md`、`toc-findings.md`、`sig-findings.md`、`key-swap-result.md`、
  `project-handover.md`、`addendum.md`、`pak-decryption.md`；分支成果包在 `pak-signing/branch-package/`
  （`README.md`、`PATCHES.md`、`SIG_FORMAT.md`、`CORRUPTION_TEST.md`、`RESULTS.md`、`PRISTINE_SHA256.txt`、`corruption_paths.tsv`）。
- **工具**：`patches/apply_patch.py`、`patches/sign_pak.py`、`tools/pakindex.py` 等。

## 支线 2 · 新增武器 NOVA-01 + 编辑器 cook 流水线（2026-12-14） → [`nova-01/`](nova-01/)

- 数据层已加（DataTable / StringTable / ini）→ 图鉴与干员选枪列表可见、可选中。
- 根因：「未解锁」来自 `PBArmoryManager::HasItem` 查内存 `OwnedItems` 清单 → exe 补丁把 `HasItem` 入口改成
  `mov al,1; ret`（`tools/patch_unlock_hasitem.py`，幂等、带备份）；副作用：所有未解锁物品都算已解锁。
- **状态**：数据层 + UI 解锁已实机验证；**进对局使用新武器我们没有实测**（用户经验：走 BRT 时可在对局使用，只是不能改枪）。
- **文档**：`nova-01/weapon-add-progress.md`、`delivery.md`、`full-experiment-v2.md`、`editor-pipeline.md`
  （UE4.27 编辑器 / cook / 图鉴来源）。

## 支线 3 · 本地 metaserver / 联机协议（2026-12-15 ~ 12-16） → [`metaserver/`](metaserver/)

- `metaserver/`：本地 meta 服务器（Node.js，改写自 ProjectRebound，AGPL-3.0）。
- 协议：`metaserver/mm-protocol-notes.md`（P2 匹配）、`lobby-protocol.md`、`lobby-beacon-path.md`、
  `online-rpc-inventory.md`（69 方法 / 17 服务 × 已实现矩阵）、`mock-vs-brt-loadout.md`。
- **里程碑**：`metaserver/first-vanilla-match.md` —— 原版客户端（无补丁）经完整官方流程进入自建 DS 对局：
  点「困难」→ lobby 发现 → beacon 登录 → 自动 travel 127.0.0.1:7777 → match_started。
- 相关早期文档：`../early-stages/stage-f-metaserver.md`、`stage-e-assetregistry.md`、`stage-d-item-system.md`。

## 支线 4 · 无头客户端自动化 / 复活链调查（2026-12-16 ~ 12-17）

- `-nullrhi -autoopen=127.0.0.1:7777` + `HeadlessFlowTick`，一键脚本 `RE/out/headless_run.ps1`（不入仓）；
  run 到 match_started → RoleSelection → CountdownToStart → InProgress → WaitingPostRound。
- **目标**（低氧死亡后 QuickRespawn 不复活 / 镜头停在死亡态）**未达成**。
- **流水**（已归档）：`../archive/sessions/session-2026-12-16-checkpoint.md`、`-evening`、`-night`、
  `session-2026-12-17-headless.md`、`session-2026-12-17-summary.md`。

## 支线 5 · modtools — Boundary Mod Toolkit（BML 加载器 / BMM 制作器）

- `modtools/core`（exe 补丁状态 / 打包签名 / manifest / mod 部署 / BRT 探测）、`modtools/bml`（Tkinter 加载器）、
  `modtools/bmm`（Tkinter 制作器：打包器 + 新增武器模板）。
- 状态：早期阶段；基本流程验证过，接口/格式可能变。说明见 `modtools/README.md`；PyInstaller 入口脚本已加。
- BRT（teacateet/BoundaryToolbox）是加载器联动对象；见根 `README.md` 致谢表。

## 早期阶段 A–F（2026-12-14，与 K2 的 E/F 不是同一编号） → [`early-stages/`](early-stages/)

| 文件 | 内容 |
|---|---|
| `early-stages/stage-a-native.md` | A：native C++ 逻辑 + 配置（ini 配置解密）|
| `early-stages/stage-b-kismet.md` | B：蓝图字节码 |
| `early-stages/stage-c-sdk-types.md` | C：SDK → UE 类型自动生成 |
| `early-stages/stage-d-item-system.md` | D：物品子系统（UPBDataTableManager）|
| `early-stages/stage-e-assetregistry.md` | E：AssetRegistry |
| `early-stages/stage-f-metaserver.md` | F：本地 meta 服务器门控 |
| `early-stages/d-stage-progress.md` | D 阶段进度（约 100 KB，含大量明细）|
| `early-stages/c-stage-summary.md` / `d-stage-summary.md` | C/D 阶段总结（逐字节 matching / 字节码）|

## 主线（不是支线，但一并列）

- 分析：306,465 函数反编译 + 18,433 命名 + 27,982 matching + SDK 4,397 类 + 3,652 BP 函数解码 + pak 解包 35,431 文件。
- K2：见 [`../k2/README.md`](../k2/README.md) 与 [`../STATUS.md`](../STATUS.md)（E/F 阶段、深水区、native 28 実装、round24–28）。
