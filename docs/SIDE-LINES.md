# 支线索引（2026-12-18 整理）

> 说明：git 上只有 **main** 一条分支（无 stash / 无额外 worktree）。
> 所谓「支线」都是历史上做过的独立任务线，产物在 docs/ 与对应目录。
> 主线 = K2 字节码→C++ 重写（E/F 阶段）→ native 占位真实化 → 团队攻关。

## 支线 1 · 自制 pak 挂载 / 签名体系（2026-12-13）

- **结论**：pak 数据段明文、index 加密（自研 TOC）；.sig = RSA-4096 PKCS#1 v1.5 SHA-1，引擎验签；
  用小的 in-place exe 补丁（无绝对地址、ASLR 免疫）+ **我们自己的 RSA 密钥重签 .sig**，游戏接受并实际使用自签 pak。
- **验收**：patched exe + 自签 pakchunk99999（官方 pakchunk1002 副本 + 我们的 .sig）→
  Map loaded: Warehouse；Warehouse_Sequence / Warehouse_Art_OP / Warehouse_MODE_Rush_PVE_Hard 流式加载；NetDriver Listen 成功。
  损坏版实验：引擎报 `CDO Constructor: Failed to find /Engine/EngineFonts/Roboto` → 证明真的读到了我们的 pak 条目。
- **产物**：`docs_branch_acceptance.md`、`docs_toc_findings.md`、`docs_sig_findings.md`、`docs_key_swap_result.md`、
  `docs_project_handover.md`、`branch-package/*`（PATCHES / SIG_FORMAT / CORRUPTION_TEST / RESULTS / PRISTINE_SHA256）、
  `patches/sign_pak.py`、`patches/apply_patch.py`、`tools/` 里的 pak 索引解析工具。

## 支线 2 · 新增武器 NOVA-01 + 编辑器 cook 流水线（2026-12-14）

- 数据层已加（DataTable / StringTable / ini）→ 图鉴与干员选枪列表可见、可选中。
- 根因：客户端 native `PBArmoryManager::HasItem` 的「未解锁」判定（新武器不在内存 OwnedItems 清单）→
  exe 补丁把 `HasItem` 入口改成 `mov al,1; ret`（`tools/patch_unlock_hasitem.py`，幂等、带备份）。
- **状态**：数据层 + UI 解锁已实机验证；**进对局使用新武器未验证**；副作用是所有未解锁物品也算已解锁。
- **产物**：`docs_WEAPON_ADD_PROGRESS.md`、`docs_NOVA-01_交付说明.md`、`docs_FULL_EXPERIMENT_V2.md`、
  `docs_EDITOR_PIPELINE.md`（UE4.27 编辑器 / cook / 图鉴来源）。

## 支线 3 · 本地 metaserver / 联机协议（2026-12-15 ~ 12-16）

- `metaserver/`：本地 meta 服务器（Node.js，改写自 ProjectRebound，AGPL-3.0）。
- 协议逆向：`MM_PROTOCOL_NOTES.md`（P2 匹配协议）、`lobby-protocol.md`、`lobby-beacon-path.md`、
  `ONLINE_RPC_INVENTORY.md`（69 方法 / 17 服务 × 已实现矩阵）。
- **里程碑**：`FIRST-VANILLA-MATCH.md` —— 原版客户端（无补丁）经完整官方流程进入自建 DS 对局：
  点「困难」→ lobby 发现 → beacon 登录 → 自动 travel 127.0.0.1:7777 → match_started。
- 相关：`docs_STAGE_F_METASERVER.md`、`docs_STAGE_E_ASSETREGISTRY.md`、`docs_STAGE_D_ITEM_SYSTEM.md`。

## 支线 4 · 无头客户端自动化 / 复活链调查（2026-12-16 ~ 12-17）

- `-nullrhi -autoopen=127.0.0.1:7777` + `HeadlessFlowTick`（ExecuteConsoleCommand open → ClientSelectRole → ConfirmRoleSelection），
  一键脚本 `RE/out/headless_run.ps1`；run 到 match_started → RoleSelection → CountdownToStart → InProgress → WaitingPostRound。
- **目标**（低氧死亡后 QuickRespawn 不复活 / 镜头停在死亡态）**未达成**；留下大量诊断（hook 栈、ProcessEvent ring、连接 dump …）。
- 相关：`SESSION-2026-12-17-HEADLESS.md`、`SESSION-2026-12-17-SUMMARY.md`、`SESSION-2026-12-16-checkpoint/-EVENING/-NIGHT.md`。

## 支线 5 · modtools — Boundary Mod Toolkit（BML 加载器 / BMM 制作器）

- `modtools/core`（exe 补丁状态 / 打包签名 / manifest / mod 部署 / BRT 探测）、`modtools/bml`（Tkinter 加载器）、
  `modtools/bmm`（Tkinter 制作器：打包器 + 新增武器模板）。
- 状态：早期阶段；基本流程验证过，接口/格式可能变。README 有说明；PyInstaller 入口脚本已加。

## 早期阶段 A–F（2026-12-14，与 K2 的 E/F 不是同一编号）

`docs_STAGE_A_NATIVE.md`（native C++ 逻辑 + 配置）、`docs_STAGE_B_KISMET.md`（蓝图字节码）、
`docs_STAGE_C_SDK_TYPES.md`（SDK → UE 类型生成）、`docs_STAGE_D_ITEM_SYSTEM.md`（物品子系统）、
`docs_STAGE_E_ASSETREGISTRY.md`（AssetRegistry）、`docs_STAGE_F_METASERVER.md`（meta 门控）。

## 主线（不是支线，但一并列）

- 分析：306,465 函数反编译 + 18,433 命名 + 27,982 matching + SDK 4,397 类 + 3,652 BP 函数解码 + pak 解包 35,431 文件。
- K2：E 阶段 8 个 SDK BP 类进 UE4.27 工程；F 阶段 10 个 stub 类 + 深水区 8 类（含 PlayerController_BP 46/46 entry）；
  smoke 4 模式全绿；-lp 真 LocalPlayer 链。
- native 占位真实化：17 个实装（commits ff943a6 … 35af147）→ **28 个**（round24–27 整合 task-1/2/3/4/6 报告：
  FName 家族、GetWeaponSlotPartMap/GetFloatOption、StartKillCamera/SetNormalNavigationConfig、OnConfirm、PromptManager Phase 1）。
- 当前：6 名队员（task-1..6）报告**全部整合完毕**（round24–28；含 pie 的 6624 ConfirmPage 在 `-lpconfirm` + `FSlateApplication::Create()` 下跑通）。task-7 收尾。
