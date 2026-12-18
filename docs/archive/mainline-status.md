# 主线状态 · Boundary 反编译还原 (2026-12-13)

> 目标：《边境》(Boundary, UE 4.27.2, Steam Build 14530908) 逆向还原。
> "100% 原始代码"是**目标**而非硬性验收线；当前阶段产物是"完整骨架 + 全部函数边界"。

## 1. 当前进度一览

| 层 | 状态 | 数据 |
|---|---|---|
| 函数边界（权威）| ✅ 完成 | **306,465** 个函数（`.pdata` RUNTIME_FUNCTION 表）|
| 符号表 | ✅ 完成 | **19,213** 条 类::方法，其中 17,777 条带 native RVA |
| 反编译 | ✅ **完成** | **306,465 / 306,465（100%）**，703.6 MB，0 空文件 |
| 交叉引用 | ✅ 完成 | **871,733** 条 RIP 相对引用 |
| 命名映射 | ✅ **M2 完成** | **18,433 个函数**已带真实符号名 re-export（`out/src_named/`）；符号源：thunk_rva 唯一地址 18,714 条 |
| SDK 语料 | ✅ 可用 | Dumper-7 完整 SDK：2,717 文件 / 53.4 MB（1,025 classes.hpp、766 functions.cpp）|
| C 阶段（逐字节 matching）| ✅ **已收尾** | **27,982 个字节级 MATCH**（3 大固定形状 27,337 个 100% 命中）；覆盖率 47.9%–69.0%（口径敏感）；产物 `out/c_matches.tsv` + `docs/side-lines/early-stages/c-stage-summary.md` |
| D 阶段（蓝图字节码）| ✅ **已收尾** | 3,652 函数；DP 解码 **3,575 (97.9%)**（其中 3,492 直接解码）；18,401 个真实名字；**双重验证**（UE4 签名吻合 + 导入表 75% 命中）；产物 `out/kismet_pseudocode.txt` |

## 2. 产物清单（out/）

| 文件 | 规模 | 格式 | 含义 |
|---|---|---|---|
| `functions_pdata.tsv` | 9.6 MB | `start_rva  end_rva  size  unwind_rva` | 306,465 个函数的权威边界 |
| `symbols_verified.tsv` | 2.2 MB | `class  method  name  thunk_rva  native_rva  hop  confidence  source` | 19,213 条符号；native_rva 为空表示只有 thunk |
| `symbol_map.tsv` | 0.2 MB | `class  method  rva  cpp_file` | 已映射到具体 .cpp 的 2,034 条 |
| `xrefs.tsv` | 20.1 MB | `insn_rva  mnemonic  target_rva` | 871,733 条 RIP 相对引用 |
| `src_pdata/` | 306,465 个 .cpp（703.6 MB） | 头两行 `// RVA: 0x… size: …` + `// source: decompiled (Ghidra 12.2), NOT original` | 逐函数反编译 |
| `src_pdata_51859.zip` | 80.1 MB | 同上 | 首批 51,859 个的归档 |
| `src_pdata_full.zip` | 归档中 | 同上 | **全量 306,465 个**的完整归档 |
| `src_index.tsv` | 306,465 行 | `start_rva  size  cpp_file` | RVA→反编译文件索引 |
| `src_named/` | 18,433 个 .cpp | 反编译（含真实符号名，如 `AISystem__AIIgnorePlayers`）| **M2 命名回填产物** |
| `functions_named.tsv` | 18,433 行 | 同 functions_pdata 格式 | 已命名函数的边界子集 |
| `ghidra_names.tsv` | 20,598 条 | `rva  name` | 由 symbols_verified 的 **thunk_rva**（唯一）重建 |
| `index_pakchunk5.bin` / `toc_pakchunk5.bin` | — | — | pak 分析的中间产物（见 docs/side-lines/pak-signing/toc-findings.md）|

## 3. 方法与纪律

1. **函数边界只认 `.pdata`**：编译器生成的 RUNTIME_FUNCTION 表是唯一权威；
   早期的启发式（0x2F55A40 之类）已证明是错的。
2. **符号驱动反编译**：Ghidra `-noanalysis` 导入 + 按 `.pdata` 逐函数反编译，
   避免全量自动分析 OOM。
3. **交叉验证**：19,213 条符号与 SDK 的 13,218 个 UFunction 名交叉比对，覆盖率 96.8%。
4. **不编造**：无证据的代码/字段一律标 `// UNKNOWN`；当前 32 个函数整体为 UNKNOWN。
5. **每个产物可复现**：边界表、xrefs、反编译脚本均留在 `scripts/`、`tools/`。

## 4. 已知坑（踩过的）

| 坑 | 现象 | 规避 |
|---|---|---|
| Ghidra 全量自动分析 | OOM（20GB 堆也不够）| 只用 `-noanalysis` + 逐函数 |
| `minSize` 阈值 | 首批导出漏掉 <256 字节的关键小函数（如 0x2F557C0 挂载）| 已改 minSize=0 续跑 |
| `.pdata` 冷热分裂 | 一个逻辑函数被拆成多段，伪代码跨段 | 反编译时按段拼接 |
| 函数名污染 | Ghidra 自动命名 `FUN_xxx` 与真实边界不一致 | 以 start_rva 为键 |
| 绝对地址补丁 | ASLR 下失效（分支任务踩过）| 只做 RVA 相对 |

## 5. 路线图

- **M1**（✅ 完成）306,465 个函数全部有反编译 .cpp —— 完整骨架
- **M2**（✅ 完成）命名回填：20,598 条符号（thunk_rva 唯一地址）已应用于 18,433 个函数并 re-export；
  注意：symbols_verified 的 `native_rva` 仅 1,884 个唯一地址（9,578 个符号共享 0x1BC15D0 公共分发器），不可用作逐函数命名——必须用 `thunk_rva`
- **M3** C 阶段：选取样本（小函数优先）做逐字节 matching（objdiff），
  验证"反编译可还原到原始二进制等价"
- **M4**（🟡 进行中）D 阶段：3,625 个蓝图函数字节码已提取（`out/kismet_corpus.json`），
  引用统计已出（`out/kismet_refstats.tsv`，5,776 去重名）；
  指令级反汇编对齐 97%，操作数编码（FName/包索引）部分确认

## 6. 与分支任务的关系

分支任务（自制 pak 挂载）已完成并打包（`branch-package-final3.zip`），
 其过程中解出的 pak V11 索引/签名格式知识（`docs/side-lines/pak-signing/branch-package/SIG_FORMAT.md`）对主线有两处直接价值：
1. 资源加载链（FPakPlatformFile → LoadAndVerifySignature → 读取门）的函数语义已实证；
2. 为 M3 提供了"已知语义函数"作为 matching 的对照样本。

## 7. 复现环境

- 分析目标：`_handoff/06-exe/ProjectBoundarySteam-Win64-Shipping.exe`
  （SHA256 `181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843`，102,362,112 B）
- 工具：Ghidra 12.2 + JDK 25、capstone/keystone、lief、pefile、unicorn、rizin、objdiff-cli、MSVC 14.44
- 脚本：`scripts/`（Ghidra 导出、PdataExport.java）、`tools/`（TSV 构建与校验）
