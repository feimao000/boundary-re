# tools/native — native 还原工具与覆盖表（task-11）

这些脚本在 RE 工作区（`<RE_ROOT>/out`，不进仓）上运行；本目录是**归档/可复现副本**（含产物快照）。
路径约定见 `_paths.py`（与 `tools/assets/_paths.py`、REPRODUCE.md §0 一致，**无个人绝对路径**）：
仓库根由脚本位置推导（`tools/native/../..`，或脚本在 `RE/out/native_work` 时取同级 `boundary-re`）；
`RE_ROOT` 默认取 `<repo>/../RE`（若存在 `RE/out`），可用环境变量 `RE_ROOT` / `RE_OUT` / `PB_NATIVE_WORK` /
`PB_SRC_DIR` / `PB_GAME_EXE` 覆盖。数据依赖：`functions_pdata.tsv`、`src_index.tsv`、`src_pdata/`、
`ghidra_names.tsv`、`functions_named.tsv`、`symbols_verified.tsv`、`sdk_schema.json`、`option_chains.tsv`。

| 文件 | 作用 |
|---|---|
| `ninfo.py` | native 分析核心：`--rows <regex>` 列 `symbols_verified` 行 + thunk 的 capstone call/jmp（标 helper）；`--dis <rva> [n]`；`--full <rva>` 拼 `.pdata` 分片的 decompile；`--at/--src`。注意 `functions_pdata` 是 `.pdata` 分片（一个函数可多片），`--dis`/`--full` 才到真实函数尾。 |
| `extract_chains.py` | 从 `FUN_175a470/177daf0/175c030/177cff0/175c640/177d4d0` 抽 FName 字面量→`UProjectBoundaryUserSettings` 字段 offset 链 → `option_chains.tsv`（172 项）。 |
| `gen_options_cpp.py` | 由 `option_chains.tsv` 生成 `ue/Source/ProjectBoundary/PBRecompNativeOptions.cpp`（39 float / 20 bool / 28-27 enum 的 Get/Set 链 + `UPBOptions::GetBoolOption/GetEnumOption/SetFloatOption/SetBoolOption/SetEnumOption`）。 |
| `build_tracker.py` | 全量覆盖表：306,465 `.pdata` 分片 → 8,257 语义候选（`tracker.tsv`）；输出 `implemented_natives.tsv`、`next_batch.tsv`（PB P0/P1 pending 1,015）、`coverage_summary.md`。 |
| `classify_getters.py` | round32：把 PB thunk-only pending（334 distinct rva）用 capstone 分类（field/compare/multi_read/complex）并映射 `sdk_schema` + `PBGenerated` 字段 → `getter_plan.tsv`。 |
| `gen_getter_batch.py` | round32：从 `getter_plan.tsv` 选 52 个可核实 getter → `getter_batch.tsv`、`getter_decls.txt`、`PBRecompNativeGettersBatch.cpp`（52 个实现）。 |
| `apply_getter_decls.py` | round32：幂等插入 52 条声明到 `PBGenerated.h` 的 21 个 class（`// ---- PBRecomp native getters (task-11 r32) ----` 标记块；无字段改动）。 |
| `gen_getter_selftest.py` | round32：向 `PBRecompNativeGettersBatch.cpp` 追加 `PBRecompNativeGettersBatchSelfTest`（52 个 getter 逐一 NewObject→设字段→比对）。 |
| `apply_r33_decls.py` | round33：向 `PBGenerated.h` 4 个 class 幂等插入 5 条声明（`// ---- PBRecomp native round33 (task-11) ----` 块）。`PBRecompNativeRound33.cpp` 是这 5 个实现 + `PBRecompNativeRound33SelfTest` 的快照。 |
| `apply_r34_decls.py` | round34：向 `PBGenerated.h` 7 个 class 幂等插入 plain 字段（`CurrentCaughtData`/FVector 字段等）+ 17 条声明（`// ---- PBRecomp native round34 (task-11) ----` 块）。`PBRecompNativeRound34.cpp` 是 17 个实现 + `PBRecompNativeRound34SelfTest`（18 checks）的快照。 |
| `analyze_complex.py` | round36：对 `getter_plan.tsv` 的 154 个 `kind=complex` 行分类（vdispatch 37 / real-logic 100 / 机械可转写 17）。`python analyze_complex.py summary|dump <rva...>`。 |
| `gen_complex_batch.py` | round36：complex 机械批次生成器（TArray 按值返回 / FTransform·struct 返回 / 立即数标志 setter）；输出 `complex_batch.tsv`、`complex_pb_edits.json`、`complex_decls.txt`、`complex_skipped.tsv`、`PBRecompNativeComplexBatch.cpp`（16 实现 + selftest 15 checks）。`--write-src` 写入 repo source。`complex_skipped.tsv` 是 137 个未转写行 + 原因（37 vdispatch、100 real-logic）。 |
| `apply_complex_decls.py` | round36：按 `complex_pb_edits.json` 向 `PBGenerated.h` 10 个 class 幂等插入标记块 `// ---- PBRecomp native complex-batch1 (task-11 r36) ----`（5 plain 字段 + 16 声明），保留文件 LF/CRLF 行尾。`complex_decls.txt` 为其可读版。 |
| `tracker.tsv` | 列：`rva name class module kind status priority called_by_recompiled_bp evidence impl src note`。状态 `implemented / boundary / pending / engine-provided`。 |
| `next_batch.tsv` | ProjectBoundary 的 P0/P1 pending 子集（按优先级排序），下一轮直接按此切。 |
| `option_chains.tsv` / `implemented_natives.tsv` / `coverage_summary.md` | 提取结果 / 已实现清单 / 汇总。 |

## 本轮（round30）结论摘要

- 26 TODO(F)+3 TODO(E) 全部清掉（`PBRecompNativeExt2.cpp`）；真还原 + 显式边界见 `RE/out/team/native.md` §1/§4。
- 语义候选口径：`ghidra_names` 20,598 中 18,714 个是 UFUNCTION exec thunk / TLS 类 getter（适配层），去重后 1,884 个；
  加 exec thunk 真实 callee 5,126（不在 ghidra_names 的）+ thunk-only 字段 getter 1,254 → **8,257**。
  PB* 1,755（implemented 41 / boundary 10 / pending 1,704）；engine/plugin 6,490（UE4.27 已有，无需重编译还原）。
- round32 后已实现 97 条（PB 93）见 `implemented_natives.tsv`；`ToShow`（BP event 派发）、`SetLayerVisibility` 共用 0x1584730、
  DNC 两 getter（ICF 0x17D7040/0x17D7470）在 native.md 注明。

## round32（52 getter 批）结果

- 334 个 PB thunk-only 里：field 140（可映射 54；缺 schema/字段 77；FName 碰撞 11 排除）、compare 28（可映射 12；本轮做 8 个单字段）、
  multi_read 12、complex 154（OnRep/Client/Server/Set 等真实逻辑体，非 getter）。
- 本轮实现 52 = field 42 + compare 8 + heuristic 2；声明由 `apply_getter_decls.py` 插到 `PBGenerated.h` 21 个 class（先与 bp-a 对齐）。
- smoke `-world -lp`：`WORLD native-round32 getters-batch tested=52 failed=0 (want failed 0)`；UBT exit 0（`build_native_r32d.log`）。
- tracker：8,257 语义候选；implemented 97 / boundary 18 / pending 1,652 / engine-provided 6,490；PB 1,755 = implemented 93 / boundary 10 / pending 1,652（P0 45 / P1 975 / P2 632）；`next_batch.tsv` 1,020 行。

## 已知坑

- `symbols_verified` 的 `native_rva` 常是 helper（0x1BC15D0/0x1BAE500/0x1BADA00/0x1BADD70/0x1BAE710/0x1B6A4D0/0x1BD5980）；
  真体看 thunk 尾部 call/jmp。`ninfo.HELPERS`/`GENERIC` 是已核实的 helper。
- MSVC ICF：相同字段 getter 合并（0x17D7040 = `[this+0x140]` 同时服务 `PBDamageNormalComponent::GetAirTightness`
  与 `PBFlippingBook::GetItemCount`；symbols 里按 FName 归属到 `PBCharacter.GetAirTightness` 是误配，真正的是 0x17BA400）。
- 同名函数多个（如 `ExitRange` 4 个 thunk：0x17D1B00→0x16C9DE0 manager 侧 / 0x18424A0→0x15AE450 widget 侧；
  0x17CEB70/0x183D050 是 TLS 类 getter thunk）。
- `build_tracker.py` 的 callee 命名取 thunk 首个非 helper 目标，个别可能是辅助 helper（切前先 `ninfo.py --dis` 确认）。
