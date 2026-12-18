# Boundary 逆向还原 · 项目总报告

## 一、项目对象

- 游戏:《边境》(Boundary), UE 4.27.2, Steam Build 14530908
- 目标 exe: `ProjectBoundarySteam-Win64-Shipping.exe`
- SHA256: `181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843`
- 大小: 102,362,112 B
- 编译器: MSVC 2019 14.29 (PE LinkerVersion 14.29)

## 二、里程碑总览

| 阶段 | 状态 | 关键数字 |
|---|---|---|
| M1 全量反编译 | ✅ | 306,465 函数 / 703.6 MB |
| M2 命名回填 | ✅ | 18,433 函数带真实符号 |
| 分支任务：自制 pak | ✅ | 12 字节补丁 + 自签名 .sig，A/B/A 闭环 |
| SDK schema | ✅ | 4,397 类 / 21,335 属性 |
| D 阶段：蓝图字节码 | ✅ | 3,652 函数，97.9% 反汇编，18,401 真实名字 |
| C 阶段：字节级 matching | ✅ | 27,982 个 MATCH |

## 三、M1 / M2

### M1 全量反编译
- 306,465 个函数（.pdata 权威边界），0 空文件
- 归档 `out/src_pdata_full.zip`（232.9 MB，完整性校验通过）

### M2 命名回填
- 18,433 个函数带 `类::方法` 名
- 符号源: thunk_rva（20,598 条）
- 关键修正: native_rva 只有 1,884 个唯一值（共享分发器）

## 四、分支任务：自制 pak 挂载

- 12 字节 in-place 补丁 + 自签名 .sig
- A/B/A 内容级闭环（干净稳定 / 破坏 15s 死 / 恢复稳定）
- .sig 格式: magic 0x73832DAA + ver 1 + 512B RSA + crcCount + CRC表
- 签名语义: RSA-4096 PKCS#1 v1.5 SHA-1，签 SHA1(CRC表)
- pak V11 索引完全解出（AES-256-ECB）
- 交付: `branch-package-final3.zip`（81.7 MB）

## 五、D 阶段：蓝图字节码

| 指标 | 值 |
|---|---|
| 提取函数 | 3,652（466 资产 / 14 pak）|
| DP 解码 | 3,575（97.9%），其中 3,492 直接解码 |
| 真实名字 | 18,401 |
| 指令总数 | 106,726 |
| 平均语义分 | +43.3 |

### 已确认结构
| 构造 | 格式 |
|---|---|
| 属性引用 | `[u32 flags][u32 nameIndex]`（位掩码 + 索引）|
| 虚函数调用 | `[FName 8B][参数...]` |
| Final 函数 | `[i32 包索引][参数...]` |
| 字符串常量 | 0x1F/0x34 零终止 |
| VM 退出 | 0x03/0x05/0x0A |
| 尾部 | `04 0b 53`（100%）|

### 双重独立验证
1. **语义验证**: `ReceiveRadialDamage` → `DamageReceived/Origin/HitInfo/InstigatedBy`（与 UE4 签名一致）
2. **结构验证**: 20 资产路径引用 75% 命中导入表

## 六、C 阶段：字节级 matching

| 形状 | 数量 | 说明 |
|---|---|---|
| StaticClass | 19,453 | 懒初始化，100% 命中 |
| Reg5 | 4,313 | 5 参数注册，100% |
| Reg7 | 3,571 | 7 参数注册，100% |
| ExecThunk (8/32/64) | 519 | UE exec thunk |
| AllocVtbl / Alloc16Vtbl | 89 | 分配 + vtable |
| ScalarDtor / DeleteThunk | 7 | 析构 |
| 其他 | 30 | — |
| **合计** | **27,982** | |

**覆盖率**: 47.9%（宽松口径）/ 69.0%（严格口径）

### 验证方法
```
cl.exe /O2 /GS- 编译 → dumpbin 提取字节 → 掩码三类重定位 → 逐字节比对
```

## 七、方法论（核心资产）

### 可游戏化的判据（全部弃用）
- "走到末尾"（压缩宽度可刷 100%）
- "名字索引在范围内"
- "允许跳过未知字节"
- "单点对齐"

### 不可游戏化的判据（采用）
- 控制流边界（跳转目标必须落在指令边界）
- 语义分（解析出真实标识符才加分）
- 三重指标同时提升
- 黄金样本回归
- 长度必须相等（字节比对）

## 八、产物清单

| 路径 | 规模 | 说明 |
|---|---|---|
| `out/src_pdata/` | 306,465 文件 | 全量反编译 |
| `out/src_pdata_full.zip` | 232.9 MB | 归档 |
| `out/src_named/` | 18,433 文件 | 命名版 |
| `out/sdk_schema.json` | 3.9 MB | SDK schema |
| `out/ghidra_names.tsv` | 1.0 MB | 符号表 |
| `out/functions_complete.tsv` | 2.1 MB | 完整函数边界 |
| `out/kismet_corpus.json` | 3,652 函数 | Kismet 字节码 |
| `out/kismet_instructions.json` | 3,575 函数 | 指令序列 |
| `out/kismet_pseudocode.txt` | 2.3 MB | 伪代码 |
| `out/c_matches.tsv` | 27,982 条 | 字节级 MATCH |
| `branch-package-final3.zip` | 81.7 MB | 分支交付 |

## 九、未解问题（诚实记录）

| 问题 | 状态 |
|---|---|
| D 阶段 2.1% 函数无法解码 | 累积误差 |
| shift>0 的 83 个函数成因 | 未确认（可能为脚本数组头部）|
| C 阶段 30-50% 函数未匹配 | 需逐数据结构重建 |
| "100% 原始代码" | 方向性目标，未达成 |

## 十、文档体系

| 文件 | 内容 |
|---|---|
| `docs/reference/project-report.md` | 本文件（总报告）|
| `docs/side-lines/early-stages/d-stage-summary.md` | D 阶段一页纸 |
| `docs/side-lines/early-stages/c-stage-summary.md` | C 阶段一页纸 |
| `docs/archive/mainline-status.md` | 主线状态 |
| `docs/side-lines/early-stages/d-stage-progress.md` | D 阶段全部实验记录 |
| `docs/reference/artifacts.md` | 产物索引 |

## 十一、结论

已完成：全量骨架（M1）+ 命名（M2）+ 分支任务（pak）+ SDK schema + D 阶段（97.9%）+ C 阶段（27,982 MATCH）。

所有结论均有实测证据；所有未解项均明确标注；所有产物可复现。
