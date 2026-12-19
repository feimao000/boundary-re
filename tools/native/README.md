# tools/native — native 还原工具与覆盖表（task-11）

这些脚本在 RE 工作区（`RE/out`，不进仓）上运行；本目录是**归档/可复现副本**（含产物快照）。
脚本里的 `OUT = C:\Users\33735\Desktop\Daily\RE\out`、`REPO = C:\Users\33735\Desktop\Daily\boundary-re`
是本机默认路径；换机器时改这两个常量即可。数据依赖：`functions_pdata.tsv`、`src_index.tsv`、`src_pdata/`、
`ghidra_names.tsv`、`functions_named.tsv`、`symbols_verified.tsv`、`sdk_schema.json`、`option_chains.tsv`。

| 文件 | 作用 |
|---|---|
| `ninfo.py` | native 分析核心：`--rows <regex>` 列 `symbols_verified` 行 + thunk 的 capstone call/jmp（标 helper）；`--dis <rva> [n]`；`--full <rva>` 拼 `.pdata` 分片的 decompile；`--at/--src`。注意 `functions_pdata` 是 `.pdata` 分片（一个函数可多片），`--dis`/`--full` 才到真实函数尾。 |
| `extract_chains.py` | 从 `FUN_175a470/177daf0/175c030/177cff0/175c640/177d4d0` 抽 FName 字面量→`UProjectBoundaryUserSettings` 字段 offset 链 → `option_chains.tsv`（172 项）。 |
| `gen_options_cpp.py` | 由 `option_chains.tsv` 生成 `ue/Source/ProjectBoundary/PBRecompNativeOptions.cpp`（39 float / 20 bool / 28-27 enum 的 Get/Set 链 + `UPBOptions::GetBoolOption/GetEnumOption/SetFloatOption/SetBoolOption/SetEnumOption`）。 |
| `build_tracker.py` | 全量覆盖表：306,465 `.pdata` 分片 → 8,257 语义候选（`tracker.tsv`）；输出 `implemented_natives.tsv`、`next_batch.tsv`（PB P0/P1 pending 1,057）、`coverage_summary.md`。 |
| `tracker.tsv` | 列：`rva name class module kind status priority called_by_recompiled_bp evidence impl src note`。状态 `implemented / boundary / pending / engine-provided`。 |
| `next_batch.tsv` | ProjectBoundary 的 P0/P1 pending 子集（按优先级排序），下一轮直接按此切。 |
| `option_chains.tsv` / `implemented_natives.tsv` / `coverage_summary.md` | 提取结果 / 已实现清单 / 汇总。 |

## 本轮（round30）结论摘要

- 26 TODO(F)+3 TODO(E) 全部清掉（`PBRecompNativeExt2.cpp`）；真还原 + 显式边界见 `RE/out/team/native.md` §1/§4。
- 语义候选口径：`ghidra_names` 20,598 中 18,714 个是 UFUNCTION exec thunk / TLS 类 getter（适配层），去重后 1,884 个；
  加 exec thunk 真实 callee 5,126（不在 ghidra_names 的）+ thunk-only 字段 getter 1,254 → **8,257**。
  PB* 1,755（implemented 41 / boundary 10 / pending 1,704）；engine/plugin 6,490（UE4.27 已有，无需重编译还原）。
- 已实现 45 条见 `implemented_natives.tsv`；`ToShow`（BP event 派发）、`SetLayerVisibility` 共用 0x1584730、
  DNC 两 getter（ICF 0x17D7040/0x17D7470）在 native.md 注明。

## 已知坑

- `symbols_verified` 的 `native_rva` 常是 helper（0x1BC15D0/0x1BAE500/0x1BADA00/0x1BADD70/0x1BAE710/0x1B6A4D0/0x1BD5980）；
  真体看 thunk 尾部 call/jmp。`ninfo.HELPERS`/`GENERIC` 是已核实的 helper。
- MSVC ICF：相同字段 getter 合并（0x17D7040 = `[this+0x140]` 同时服务 `PBDamageNormalComponent::GetAirTightness`
  与 `PBFlippingBook::GetItemCount`；symbols 里按 FName 归属到 `PBCharacter.GetAirTightness` 是误配，真正的是 0x17BA400）。
- 同名函数多个（如 `ExitRange` 4 个 thunk：0x17D1B00→0x16C9DE0 manager 侧 / 0x18424A0→0x15AE450 widget 侧；
  0x17CEB70/0x183D050 是 TLS 类 getter thunk）。
- `build_tracker.py` 的 callee 命名取 thunk 首个非 helper 目标，个别可能是辅助 helper（切前先 `ninfo.py --dis` 确认）。
