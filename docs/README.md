# 文档导航（boundary-re / docs）

> 唯一文档入口。**先读 [`STATUS.md`](STATUS.md)**（一页纸：现在做到哪、还缺什么、怎么验）。
> 历史材料在 [`archive/`](archive/README.md)：不再更新，只作证据保留。

## 快速入口

| 我想… | 去哪 |
|---|---|
| 知道现状 / 未完成 / 怎么跑验证 | [`STATUS.md`](STATUS.md) |
| 看方向（fwk 框架仓库、两条工具产品线） | [`ROADMAP.md`](ROADMAP.md) |
| 看 K2 重写主线（字节码→C++→UE4.27 / native 真实化） | [`k2/README.md`](k2/README.md) |
| 看支线（pak 签名 / NOVA-01 / metaserver / early-stages） | [`side-lines/README.md`](side-lines/README.md) |
| 看总报告 / 产物清单 / RVA 锚点 | [`reference/`](reference/) |
| 看旧快照、旧阶段、SESSION 流水、草稿 | [`archive/README.md`](archive/README.md) |
| 复现整条链路（pak→反编译→SDK→K2→打包） | [`../REPRODUCE.md`](../REPRODUCE.md) |

## 目录结构

```
docs/
  README.md        本文件（入口）
  STATUS.md        现状一页纸（唯一「当前状态」）
  ROADMAP.md       fwk 方向：框架仓库 + 两条工具产品线
  k2/              主线：K2 字节码→C++ 重写 + native 占位真实化
  side-lines/      支线：pak-signing / nova-01 / metaserver / early-stages
  reference/       项目总报告、产物索引、RVA 锚点
  archive/         历史快照 / 旧阶段 / SESSION 流水 / 草稿（不再更新）
```

## 全部文档一览

### 顶层

| 文件 | 内容 |
|---|---|
| [`STATUS.md`](STATUS.md) | **现状一页纸**（2026-12-18）：已有数字、验证基座、native 28 実装表、未完成与边界、下一步 |
| [`ROADMAP.md`](ROADMAP.md) | **fwk 方向记录**（方向稿；fwk 仓库已建：https://github.com/feimao000/boundary-fwk，骨架）：框架仓库 = 可维护可分发工具的出口；工具一（all-in-one 开源化）/ 工具二（服务端+加载器+制造器）；现有资产归属、毕业门槛、待决问题 |

### k2/ — K2 重写主线（当前主线）

| 文件 | 内容 |
|---|---|
| [`k2/README.md`](k2/README.md) | K2 导航（推荐阅读顺序） |
| [`k2/progress.md`](k2/progress.md) | **主进度日志**（165KB，按时间追加）：E 阶段 8 轮 → F 阶段 21 步 → 深水区 round1–23 → native round1–19 → Agent Teams round24–28 |
| [`k2/native-handoff.md`](k2/native-handoff.md) | native 占位真实化·手接文档：工具（native_lookup / disasm_rva）、方法、假目标陷阱、已完成/剩余清单 |
| [`k2/pc-uppergraph-notes.md`](k2/pc-uppergraph-notes.md) | PlayerController_BP ubergraph 工作笔记（46/46 entry） |
| [`k2/bytecode-reversing.md`](k2/bytecode-reversing.md) | K2 字节码提取打通记录 |
| [`k2/rewrite-summary.md`](k2/rewrite-summary.md) | D 阶段：字节码 → C++ 草稿重写总结 |
| [`k2/sdkcompile-summary.md`](k2/sdkcompile-summary.md) | D→E 桥：SDK 类型映射编译 |
| [`k2/gap-to-opensource.md`](k2/gap-to-opensource.md) | 离「可用的开源边境」还有多少路（缺口表；数字为当时快照）|
| [`k2/task-full-opensource.md`](k2/task-full-opensource.md) | 《边境》完全开源 · 任务书（硬目标 / 判定 / 难度）|
| [`k2/disasm/`](k2/disasm/README.md) | 31 个 K2 反汇编 dump（PBGameState_BP 等）|

### side-lines/ — 支线

| 文件 / 目录 | 内容 |
|---|---|
| [`side-lines/README.md`](side-lines/README.md) | **支线总索引**（五条支线 + 早期阶段说明） |
| [`pak-signing/`](side-lines/pak-signing/) | 支线 1：自制 pak 挂载 / 签名体系 —— `branch-acceptance.md`、`toc-findings.md`、`sig-findings.md`、`key-swap-result.md`、`project-handover.md`、`addendum.md`、`pak-decryption.md`、`branch-package/`（README / PATCHES / SIG_FORMAT / CORRUPTION_TEST / RESULTS / PRISTINE_SHA256 / corruption_paths.tsv）|
| [`nova-01/`](side-lines/nova-01/) | 支线 2：新增武器 NOVA-01 + 编辑器 cook —— `weapon-add-progress.md`、`delivery.md`、`full-experiment-v2.md`、`editor-pipeline.md` |
| [`metaserver/`](side-lines/metaserver/) | 支线 3：本地 metaserver / 联机协议 —— `first-vanilla-match.md`、`mm-protocol-notes.md`、`lobby-protocol.md`、`lobby-beacon-path.md`、`online-rpc-inventory.md`、`mock-vs-brt-loadout.md` |
| [`early-stages/`](side-lines/early-stages/) | 早期 A–F（2026-12-14，与 K2 的 E/F 不是同一编号）：`stage-a-native.md` … `stage-f-metaserver.md`、`d-stage-progress.md`、`c-stage-summary.md`、`d-stage-summary.md` |
| （支线 4 无头客户端 / 支线 5 modtools） | 见 [`side-lines/README.md`](side-lines/README.md)；无头会话流水在 [`archive/sessions/`](archive/sessions/)；modtools 说明在 `modtools/README.md` |

### reference/ — 参考

| 文件 | 内容 |
|---|---|
| [`reference/project-report.md`](reference/project-report.md) | 项目总报告（对象 / 里程碑 / 方法）|
| [`reference/artifacts.md`](reference/artifacts.md) | 产物索引（被排除的衍生数据清单）|
| [`reference/known-rvas.md`](reference/known-rvas.md) | 已知 RVA 锚点（exe 内字符串 / 函数）|

### archive/ — 历史（不再更新）

| 文件 | 原内容 |
|---|---|
| [`archive/README.md`](archive/README.md) | 归档说明 |
| `archive/k2-status-summary.md` | 旧「现状总结与讨论稿」快照（含 round24–28 追加）|
| `archive/mainline-status.md` | 2026-12-13 主线状态（各阶段数字）|
| `archive/goal-global.md` | 早期全局目标与工作纪律 |
| `archive/confirm-draft.txt` | K2 Card_ConfirmPage 字节码反汇编草稿 |
| `archive/sessions/` | SESSION-2026-12-16/17 流水（无头客户端 / 复活链调查）|

## 维护约定

1. **现状只维护 `STATUS.md`**；过程只追加 `k2/progress.md`，不另起「总结」。
2. 每轮代码改动：实现 + smoke 断言 + `k2/progress.md` 新一节 + commit；数字以实测为准，边界必须写明。
3. 新文件名用 kebab-case；不再用 `docs_` / `SESSION-` 前缀（那些已归档到 `archive/`）。
4. 归档区不改内容；引用时注明「历史快照」。
5. 旧数字提醒：`k2/gap-to-opensource.md`、`archive/k2-status-summary.md` 里的实装数（17 等）是当时快照；最新看 `STATUS.md`。
6. **路径**：全部用相对路径 / 环境变量（无写死绝对路径）——约定见 `REPRODUCE.md` §0「路径约定」；
   仓库根 = 工作区根，生成物在 `out/` `work/` `_handoff/` `thirdparty/`（不入库）。
