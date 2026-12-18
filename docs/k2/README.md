# K2 重写主线（K2 bytecode → C++ in UE 4.27）

> 从「只读字节码」到「可编译、可 smoke 的重编译子集」。当前状态看 [`../STATUS.md`](../STATUS.md)。
> 这条线就是 `k2/progress.md` 的内容；其它文件是专题/导航。

## 推荐阅读顺序

1. **字节码提取** → [`bytecode-reversing.md`](bytecode-reversing.md)（K2 磁盘字节码怎么读出来）
2. **字节码 → C++ 草稿** → [`rewrite-summary.md`](rewrite-summary.md)（D 阶段）
3. **SDK 类型映射 → 可编译** → [`sdkcompile-summary.md`](sdkcompile-summary.md)（D→E 桥）
4. **E/F 阶段 → 深水区 → native → 团队整合** → [`progress.md`](progress.md)（主进度日志，按时间追加）
5. **native 真实化怎么接手** → [`native-handoff.md`](native-handoff.md)（工具 / 方法 / 陷阱 / 候选地址）
6. **缺什么** → [`gap-to-opensource.md`](gap-to-opensource.md)；**任务书** → [`task-full-opensource.md`](task-full-opensource.md)

## 主进度日志的节点

`progress.md` 用 `##` 标题导航（82 节）：

- E 阶段 8 轮（8 个 SDK BP 类进 UE4.27 工程）
- F 阶段 21 步（stub 类 → 深水区 8 类 → PlayerController_BP 46/46 entry → `-lp` 真 LocalPlayer 链 → 6624 Slate 边界）
- native 占位真实化 round 1–19（17 个実装）
- Agent Teams round 24–28（FName 家族 / StartKillCamera / OnConfirm / PromptManager / 6624 跑通）

## 文件表

| 文件 | 内容 |
|---|---|
| [`progress.md`](progress.md) | **主进度日志**（约 165 KB）：每轮一节，含证据地址、实测输出、诚实边界 |
| [`native-handoff.md`](native-handoff.md) | native 占位真实化·手接文档：工具、方法、`native_rva` 假目标陷阱、完成/剩余清单 |
| [`pc-uppergraph-notes.md`](pc-uppergraph-notes.md) | PlayerController_BP ubergraph 工作笔记（46/46 entry、偏移规律）|
| [`bytecode-reversing.md`](bytecode-reversing.md) | K2 字节码提取打通记录 |
| [`rewrite-summary.md`](rewrite-summary.md) | D 阶段：字节码 → C++ 重写总结 |
| [`sdkcompile-summary.md`](sdkcompile-summary.md) | D→E 桥：SDK 类型映射编译 |
| [`gap-to-opensource.md`](gap-to-opensource.md) | 缺口分析（「可用的开源边境」还差什么；数字是当时快照）|
| [`task-full-opensource.md`](task-full-opensource.md) | 《边境》完全开源 · 任务书（硬目标 / 判定 / 难度 / 输出规范）|
| [`disasm/`](disasm/README.md) | PBGameState_BP 的 K2 反汇编 dump（28 个 UFunction + ExecuteUbergraph 主图 + summary，含提取/反汇编步骤）|

## 相关代码 / 工程

- 重编译工程：`ue/Source/ProjectBoundary/`（`PBGenerated.h`、`PBRecomp*.cpp/.h`、`PBRecompSmokeCommandlet.*`）
- 复现环境 / 命令：`../REPRODUCE.md`；现状里的「验证基座」一节（`../STATUS.md`）
- 反编译语料 / SDK / 提取工具：`tools/`、`ghidra/`（大件派生数据不在仓库内，见 `../reference/artifacts.md`）
