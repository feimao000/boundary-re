# 全局目标 · Boundary 逆向还原



## 对象



- 游戏:《边境》(Boundary), UE 4.27.2, Steam Build 14530908

- 分析目标: `ProjectBoundarySteam-Win64-Shipping.exe`

  SHA256 `181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843`, 102,362,112 B

- 工作区: `C:\Users\USER\Desktop\Daily\RE`（纯英文路径，所有产物必须在此）



## 总目标



逆向还原游戏二进制与资源，产出尽可能接近"100% 原始代码"的可读源码。

"100%" 是方向性目标，不是单次验收硬指标；每个阶段必须有可验证、可复现的产物。



## 已完成的里程碑



| 阶段 | 结果 |

|---|---|

| M1 全量反编译 | 306,465/306,465 函数（`.pdata` 权威边界），703.6 MB，归档 `out/src_pdata_full.zip`（232.9 MB，完整性已校验）|

| M2 命名回填 | 18,433 个函数带真实 `类::方法` 名（20,598 条符号，来源 thunk_rva）|

| 分支任务 | 自制 pak 挂载：12 字节 exe 补丁 + 自签名 `.sig`，A/B/A 内容级闭环，已打包 `branch-package-final3.zip`；`.sig` 格式与 pak V11 索引完全解出 |

| SDK schema | 4,397 类 / 21,335 属性（`out/sdk_schema.json`）|

| UAsset 解析 | 摘要 / 名字表(FString+u32 hash) / 导入表(28B) / 导出表(stride=104，79/79 验证) / FPropertyTag 格式确认 |



## 进行中：D 阶段（蓝图字节码）

> 2026-12-17 更新：D 阶段进展与证据已汇总 → `docs/k2/rewrite-summary.md`（offset 已解决；31 类 ubergraph C++ 草稿；10 类 stub harness 行为对拍）。下面这段是早期状态，已过时。



- 已定位 Kismet 空函数字节码尾部 `04 0B 53`（EX_Return / EX_Nothing / EX_EndOfScript）

- 待对齐 UFunction 序列化布局 → 提取 `Script` 数组 → 建 Kismet 反汇编器

- 判据: 字节码中 FName 引用 = 8 字节 (index, number) 对，索引指向 uasset 名字表



## 待做



1. D 阶段收尾: UFunction 序列化字段顺序（对照 B 阶段语料的 `UFunction::Serialize`）、非空 ubergraph 字节码、Kismet opcode 表

2. C 阶段: 逐字节 matching（objdiff）验证"反编译可还原到原始二进制等价"



## 工作纪律



1. 一切结论必须来自实测（字节、运行行为、日志），禁止编造；无证据处标 `// UNKNOWN`

2. 函数边界只认 `.pdata`；命名用 `thunk_rva`（`native_rva` 是共享分发器，9,578 符号共享 0x1BC15D0）

3. 补丁只用 in-place / rel32（ASLR 免疫），禁用绝对地址；不动 BRT 监控的函数入口

4. 产物可复现：脚本、TSV、文档全部留在工作区

5. 中文交流；诚实标注已知 / 未知 / 卡点



## 关键文件索引



- `docs/archive/mainline-status.md` — 主线总状态

- `docs/side-lines/early-stages/d-stage-progress.md` — D 阶段全部进展与格式结论

- `out/src_pdata/` — 306,465 个反编译 .cpp

- `out/src_named/` — 18,433 个带符号名反编译

- `out/sdk_schema.json` — SDK 类/属性 schema

- `out/ghidra_names.tsv` — rva→name 符号表

- `tools/uasset_parse.py` — UAsset 摘要/名字/导入解析

- `tools/uasset_exports.py` — 导出表解析

- `work/pak1002_decoded.pkl` — pakchunk1002 的 1,495 条目表

- `branch-package-final3.zip` — 自制 pak 分支成果包


- `docs/k2/progress.md` — E 阶段：PBGameMode_Menu_BP 第一个进 UE4.27 工程 UBT 构建通过（2026-12-17 22:46）。
