# 文档索引

| 文件 | 内容 |
|---|---|
| `PROJECT_REPORT.md` | 项目总报告（对象/里程碑/方法） |
| `MAINLINE_STATUS.md` | 主线状态（函数边界、符号、反编译、命名、SDK、C/D 阶段数字） |
| `TASK-完全开源.md` | "100% 原始代码"任务书（目标与判定标准） |
| `GOAL_GLOBAL.md` | 全局目标与工作纪律 |
| `ARTIFACTS.md` | 产物索引（被排除的衍生数据清单） |
| `docs_STAGE_A_NATIVE.md` | A 阶段：native（函数边界/符号/反编译） |
| `docs_STAGE_B_KISMET.md` | B 阶段：kismet 字节码/蓝图 |
| `docs_STAGE_C_SDK_TYPES.md` | C 阶段：SDK/类型 |
| `docs_STAGE_D_ITEM_SYSTEM.md` | D 阶段：物品系统 |
| `docs_STAGE_E_ASSETREGISTRY.md` | E 阶段：AssetRegistry |
| `docs_STAGE_F_METASERVER.md` | F 阶段：本地 meta 服务器 |
| `docs_D_STAGE_PROGRESS.md` | D 阶段进度 |
| `C_STAGE_SUMMARY.md` / `D_STAGE_SUMMARY.md` | C/D 阶段总结（逐字节 matching / 字节码） |
| `docs_EDITOR_PIPELINE.md` | UE4.27 编辑器路线（cook 链路、坑、图鉴来源） |
| `docs_WEAPON_ADD_PROGRESS.md` | 新增武器全过程（含 NOVA-01、UI 字节码反解、解锁判定链） |
| `ONLINE_RPC_INVENTORY.md` | 官方服务器 RPC 全量盘点（69 方法/17 服务 × 已实现矩阵）与复刻路线 |
| `docs_NOVA-01_交付说明.md` | NOVA-01 最终交付说明（数据改动 + exe 补丁） |
| `docs_branch_acceptance.md` | 分支（自制 pak）验收 |
| `docs_toc_findings.md` / `docs_sig_findings.md` | pak TOC / 签名机制发现 |
| `docs_key_swap_result.md` | 换公钥（验签）实验结果 |
| `docs_FULL_EXPERIMENT_V2.md` | 全量实验 v2 |
| `docs_project_for_gpt.md` / `docs_gpt_addendum.md` | pak 分支任务的上下文交接 |
| `handoff/known-rvas.md` | 已知 RVA 锚点（exe 内字符串/函数） |
| `branch-package/README.md` | 自制 pak 分发包说明 |
| `branch-package/PATCHES.md` | 12 字节 exe 补丁逐条语义与验签链 |
| `branch-package/SIG_FORMAT.md` | `.sig` 格式规范（RSA-4096/PKCS#1/SHA-1） |
| `branch-package/CORRUPTION_TEST.md` | 篡改/损坏测试 |
| `branch-package/RESULTS.md` | 分支包验收结果 |
| `branch-package/PRISTINE_SHA256.txt` | 原版 exe 哈希 |

## K2 重写 / native 马拉松（2026-12-17 ~ 12-18，当前主线）

| 文件 | 内容 |
|---|---|
| `k2-bytecode-reversing.md` | D 阶段 K2 字节码提取打通记录 |
| `k2-rewrite-summary.md` | D 阶段：字节码→C++ 重写总结（offset 修正、33 类草稿、harness）|
| `k2-sdkcompile-summary.md` | D→E 桥：SDK 类型映射编译 |
| `k2-estage-progress.md` | **E/F 阶段主进度**（每轮一节：E1-8 / F1-21 / 深水区 round1-23 / native round1-19）|
| `k2-pc-uppergraph-notes.md` | PlayerController_BP ubergraph 工作笔记（46/46 entry）|
| `k2-native-marathon-handoff.md` | native 占位真实化 手接文档（工具/方法/陷阱/剩余候选地址）|
| `k2-status-summary.md` | 现状总结与讨论稿（17 native 実装、40 TODO、团队任务板）|
| `k2-gap-to-opensource.md` | 离「可用的开源边境」还有多少路（缺口表）|
| `SIDE-LINES.md` | **支线索引**（pak 签名 / NOVA-01 / metaserver / 无头 / modtools …）|
| `fwk-roadmap.md` | **fwk（framework）方向记录**：两条工具产品线（开源化 all-in-one / 服务端+加载器+制造器）、现有资产归属、毕业门槛（方向稿，未开工）|

## 近期快照

- 最新 HEAD：见 git log；总状态 = **K2 E/F 子集 + native 28 実装 + 6624 ConfirmPage 在 `-lpconfirm`+Slate 下跑通（round24–28 Agent Teams 全部整合完毕）**。
- 早期阶段（A–F, 2026-12-14）和上面 docs_STAGE_*.md 不是同一编号体系：
  那些是「物品/meta/AssetRegistry」的 A–F 侦察里程碑；K2 的 E/F 是「UE 工程/收尾」。
