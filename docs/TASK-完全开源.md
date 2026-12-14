# 《边境》完全开源 · 任务书

> **硬性目标：交付 100% 原始代码。**
>
> 把这个游戏重建为完全开源工程——全部源码、全部资源、全部数据，可编译、可运行、可修改。
> 不设"做不到就放弃"的前提。下面写的是难度与做法，不是退路。

| 项 | 值 |
|---|---|
| 引擎 | UE **4.27.2** |
| Steam Build | **14530908** |
| exe | `ProjectBoundarySteam-Win64-Shipping.exe`，102,362,112 B（97.6 MB）|
| exe SHA256 | `181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843` |
| 游戏根目录 | `…\boundary-game` |
| Win64 目录 | `…\boundary-game\ProjectBoundary\Binaries\Win64` |

---

## 0. 硬性目标（不允许打折）

**交付物必须是 100% 原始代码。**

| 要求 | 判定 |
|---|---|
| 覆盖全部模块、全部类、全部函数 | 缺一个模块 = 未完成 |
| 每处实现与原版等价 | 行为不一致 = 未完成 |
| 能逐字节对齐的地方必须逐字节对齐 | 能对齐却没对齐 = 未完成 |
| 未完成部分必须在清单中逐条列出 | 隐藏未完成 = 视为编造 |
| **"大部分完成"不算完成** | 只有 100% 才叫完成 |

**任何"这部分做不到所以跳过"的结论，都不构成本任务的完成。**
做不到的部分要写清：做了什么尝试、卡在哪、还需要什么条件。

---

## 1. 已验证的事实（直接采信，省数天）

### 1.1 SDK 与实机一致

```cpp
// ProjectBoundary_classes.hpp:2738
static_assert(offsetof(APBWeapon, PartNetworkConfig) == 0x0003E8, "...");
```

**实机验证**：向 `APBWeapon + 0x3E8` 写入 `FPBWeaponNetworkConfig` → 游戏内 HUD 弹药由 `000` 变为 `062/380`。
**SDK 可直接作为符号地图**；其中有 **19,850 条** `static_assert(offsetof(...))` 可作定位锚点。

SDK 规模：2,717 个头文件（1,025 classes / 162 structs / 766 function shells），
配合 `SDKHelper/`（3 个辅助头）可用 MSVC `/std:c++20 /EHsc /utf-8` **编译零错误**。

### 1.2 pak 结构

| 结论 | 证据 |
|---|---|
| **数据段是明文** | 数据段熵 2.2–6.2（真加密应 7.98）；可直接切出 6.3 万个包 |
| **仅 index 加密** | index 熵恒为 7.98 |
| **index 是自研 TOC 格式** | exe 内字符串 `Failed to decrypt TOC`、`Invalid TOC`、`Invalid block`、`Missing signature` |
| **标准 UE4 路径为死代码** | `LoadIndex` 候选（RVA `0x2f591cd`、`0x2f5a00c`）运行时零触发、无 call 调用者 |
| **AES 入口与 pak 无关** | `AESKeyExpansion`(`0x544c60`) 产出的 2443 个 key 全被 repak 拒绝；`AESEncryptDecrypt`(`0x5409a0`) 从不被调用；11 个 AES-NI、24 个软件 AES 候选均不处理 pak |
| **密钥不在本机** | 1.9 亿候选（连续窗口 6800 万 / 熵筛 1894 万 / imm32 簇 746 / XOR 188 万）全部失败 |
| **包 magic 是大端** | `C1 83 2A 9E`（不是 `9E2A83C1`）—— 早期全部失败的根因 |

**解包实测**：12 个 pak / 31.45 GB → 63,234 个 magic、可解析包 27,560 个；
按 `TotalHeaderSize` 拆分后产出 35,431 个文件 / 20.11 GB。

### 1.3 挂载与签名（实测）

| 实验 | 结果 |
|---|---|
| 官方 `pakchunk5` 复制成 `pakchunk99` | ✅ 被挂载（引擎枚举 Paks 目录）|
| 官方内容但删除 `.sig` | ❌ 不挂载 |
| 我们的 pak + 借用他人 `.sig` | ❌ 不挂载 |
| 我们造的 pak（repak V11、不加密 index）| ❌ 不挂载 |

**结论**：注入通道存在（引擎扫目录），**签名是唯一关卡**。
**时机线索**：pak 的 `CreateFileW` 发生在 **600ms 之后**（旧 Payload 在 600ms 装钩仍抓到全部 12 个 pak 打开）→ 验签可在运行时 hook。

---

## 2. 已定位的 RVA 锚点（可直接在 IDA 下断）

| RVA | 含义 |
|---|---|
| `0x19ee7ab` / `0x19ee98f` | 打开 pak 的调用者（`CreateFileW` 返回地址，命中 25 / 2 次）|
| `0x4f97580` | UTF-16 `"Corrupted index offset in pak file."` |
| `0x4b6e30c` | `"Failed to decrypt TOC"` |
| `0x4b6e350` | `"Failed to decrypt block"` |
| `0x4b6e380` | `"Invalid TOC"` |
| `0x4b6e3b4` | `"Invalid block"` |
| `0x4b6e618` | `"Missing signature"` |
| `0x545f140` | AES 逆 S 盒（invsbox）表 |
| `0x544c60` | `AESKeyExpansion` |
| `0x5409a0` | `AESEncryptDecrypt`（从不被调用）|
| `0x2f591cd` / `0x2f5a00c` | 疑似 `FPakFile::LoadIndex`（死代码）|
| `0x55b28a` / `0x39eabe` | `cmp eax, 0x9E2A83C1` / `0xC1832A9E`（代码立即数）|

---

## 3. 难度评估（必须知道在啃什么）

| 子目标 | 难度 | 状态 |
|---|---|---|
| 类/结构/枚举/字段 | ★☆☆☆☆ | ✅ 已完成（SDK 编译验证）|
| 数据表 | ★☆☆☆☆ | ✅ 已完成（13 个 DataTable JSON）|
| 资源解包 | ★★☆☆☆ | ✅ 已完成（35,431 文件 / 20.11 GB）|
| Native 逻辑（约 1–2 万函数）| ★★★★☆ | 反编译 + 改写 |
| **蓝图逻辑（玩法 90%）** | ★★★★★ | 只有字节码，需**重写为 C++** |
| 资源可编辑化（模型/材质/动画）| ★★★★☆ | 导出 → 编辑器重建 |
| 关卡重建（`.umap`）| ★★★★★ | 几何可导出，光照/导航重做 |
| 组装为可运行工程 | ★★★★★ | UE4.27 源码 + 全模块 + cook |

**合计：十几人团队 2–3 年，个人以十年计。这是排期事实，不是放弃理由。**

---

## 4. 方法

### 4.1 Native 层：matching decompilation（逐字节匹配）

```
写源码 → 用 MSVC 2019（14.29 系）+ 推定编译选项编译
→ 与 exe 对应函数逐字节比对
→ 不一致则调整写法 → 直到完全一致
```

工具：`asm-differ`、`objdiff`、`decomp.me`、permuter
先例：Super Mario 64、塞尔达时之笛、GTA re3/reVC、暗黑 1

### 4.2 蓝图层：字节码 → C++

```
UStruct::Script（Kismet 字节码）
→ 按 UE4.27 操作码表反汇编（Script.h）
→ 重建控制流图（CFG）
→ 重写为等价 C++
```

### 4.3 资源层

```
uasset → UEViewer / FModel 导出 glTF/PNG/动画
→ UE4.27 编辑器导入 → 重连材质
```

### 4.4 关卡与组装

```
关卡几何导出 → 编辑器重建 → 重做光照/导航 → cook
UE4.27 源码 + 全部模块 + Content → 编译 → 运行 → 行为对齐
```

---

## 5. 输出规范（保证"真"）

| 内容 | 可获得证据 | 输出要求 |
|---|---|---|
| 函数逻辑 | 反编译伪代码 + 偏移 | 必须标 `// RVA: 0x...`、`// 来源: 反编译` |
| 字段/类型 | 反射元数据 + static_assert | 标 `// 来源: SDK` |
| 局部变量 | 只剩栈槽 | 标 `// 名称丢失，按语义命名` |
| 蓝图逻辑 | Kismet 字节码 | 标 `// 来源: 字节码重写` |
| 无证据处 | —— | 必须写 `// UNKNOWN`，**禁止编造** |

**宁可留空，不可编造。** 一条假代码会让整份成果不可信。

---

## 6. 分阶段验收

| 阶段 | 标准 |
|---|---|
| A | `symbols.tsv` 覆盖 ≥99% 的 IDA 识别函数 |
| B | 每个函数有对应 `.cpp`，且标 RVA |
| C | ≥100 个函数完成 matching（编译后逐字节一致）|
| D | ≥10 个 BP 类完成"字节码 → C++"重写且行为一致 |
| E | 工程可用 UE4.27 编译通过 |
| F | 可启动、可进对局、行为与原版一致 |

---

## 7. 给接手者

**这是以年计的工程，不是一次交付。**

先做骨架与符号表（A/B），再做 matching（C），再啃蓝图（D），最后组装（E/F）。
每一步都要能在实机验证。验证不了的部分，标 UNKNOWN，继续往下推——
**不要因为一段没还原就停下整个工程。**
