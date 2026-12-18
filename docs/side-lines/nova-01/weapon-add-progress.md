# 新增武器行 · 技术进展

> 目标：让自制 pak 优先于官方 pak，并替换/扩展武器名单（DataTable），最终在游戏内新增武器。
> 对应任务书阶段：E（工程可编译）、F（可运行）之外的自定义目标。

## 一、pak 优先级机制（已解出）

### GetPakOrderFromPakName @ RVA 0x2F55FDD（125 字节）
反编译: `out/src_pdata/FUN_2f55fdd.cpp`

行为（实测字节码）：
1. 构造 UTF-16 字面量 "pakchunk"（长度 9 wchar = 0x12 字节，指向 `UNK_144b61030`）
2. 在 pak 文件名中 Find("pakchunk")（忽略大小写）
3. **找到** → 解析 "pakchunk" 后的连续数字，返回该数字
4. **没找到** → 返回 `0xffffffff`（= -1）

| 我们的 pak 名 | order |
|---|---|
| `pakchunk99999-WindowsClient.pak` | **99999**（最大）|
| `custom.pak` / `!000.pak`（不含 pakchunk）| **-1**（最小）|

### 相关 RVA
| RVA | 含义 |
|---|---|
| 0x2F55FDD | GetPakOrderFromPakName（125 B）|
| 0x2F5598B | FPakPlatformFile::Mount（728 B）|
| 0x2F5BAB0 | "*.pak" 扫描助手（137 B，构造 *.pak 后调 0x2F5BB40）|
| 0x2F62570 | .sig 解析（506 B）|
| 0x2F42F90 | 验签包装（100 B）|

### 待确认
PakList 的排序方向 + FindFileInPakFiles 的遍历方向（决定 -1 是"最优先"还是"最末尾"）。

**最便宜的决定性实验**：把 `pakchunk99999-WindowsClient.pak` 改名成不含 "pakchunk" 的名字，
看里面的 `BP_PBGameMode_Rush_PVE_Hard` 覆盖是否生效。

## 二、DataTable 定位（已完成）

全部位于 **pakchunk0**，路径前缀 `ProjectBoundary/Content/GameData/CSVConfig/Item/`：

| 资产 | uasset | uexp |
|---|---|---|
| DT_WeaponDefinition | 43,277 | 179,303 |
| DT_WeaponDefinition_Release | 43,066 | 179,262 |
| DT_WeaponDefinition_Event | 15,666 | 18,897 |
| DT_WeaponDefinition_Hardcore | 1,490 | 1,078 |
| DT_WeaponPartDefinition | 7,647 | 5,866 |
| DT_WeaponConfigDefinition | 33,306 | 74,793 |
| DT_ItemType | 2,725 | 1,808 |

pak 条目头 53 字节（48 + 1 加密标志 + 4 块大小），已确认。

## 三、表结构（已完成）

### DT_WeaponDefinition = UCompositeDataTable
3 个父表：
- `DT_WeaponDefinition_Release`（基础）
- `DT_WeaponDefinition_Event`（活动）
- `DT_WeaponDefinition_Hardcore`（硬核）

复合表的 uexp（179,303 B）几乎等于 Release（179,262 B）→ **cook 时已把合并结果烘焙进去**，
意味着改复合表本身即可让新行出现，不必依赖运行时合并。

### 行结构体 FPBWeaponDefinitionRow（SDK 精确）
```cpp
struct FPBWeaponDefinitionRow : FTableRowBase {   // size 0x210 (528)
    FPBWeaponDescription   Description;     // 0x008 (0xB8)
    FPBWeaponCustomScope   CustomScope;     // 0x0C0 (0xF0)
    FName                  PropertyConfigID;// 0x1B0 (0x8)
    int32                  Quota;           // 0x1B8 (0x4)
    uint8                  Pad_1BC[0x4];
    TSoftClassPtr<UClass>  WeaponClass;     // 0x1C0 (0x28)
    TSoftObjectPtr<PBWeaponDefaultConfig> DefaultConfig; // 0x1E8 (0x28)
};
```

## 四、FPropertyTag 格式（这次关键发现）

**实测格式（两个资产交叉验证通过）**：

```
[Name  FName 8B]
[Type  FName 8B]
[Size  i32   4B]
[ArrayIndex i32 4B]
[类型附加字段]        StructProperty:+8  ArrayProperty:+8  MapProperty:+16
                      ByteProperty:+8   EnumProperty:+8    BoolProperty:+1
[Value  Size 字节]
[尾部标志 1 字节]     ← 之前所有解析错位就卡在这
```
遇到 `Name == "None"` 即标签区结束。

验证：
- DT_WeaponDefinition_Release：1 个标签（RowStruct），数据起点 **0x25**
- DT_ItemType：2 个标签（ParentTables / RowStruct），数据起点 **0x52**

## 五、未解（下一步）

| 问题 | 状态 |
|---|---|
| 标签区之后的**行表布局** | ❌ 未解 |
| 行是否 tagged（变长）还是 unversioned（定长 0x210）| 🟡 平均 168 B/行，倾向 tagged |
| 行表起点与行数位置 | ❌ 未定位 |
| 首个行名候选 `MZL-NULL`@0x2D 后解析失败（0xAD1）| 需继续 |

## 六、工具

| 工具 | 用途 |
|---|---|
| `tools/datatable_parse.py` | 猜想式解析（穷举起始偏移） |
| `tools/datatable_probe.py` | 两种格式假设 + 诊断 |
| `work/dt_weapon.*` | 复合表原始字节 |
| `work/dtr.*` | Release 表原始字节 |
| `work/itemtype.*` | 小表（用于格式逆向） |

## 七、行格式（这次进展）

### 已确认的整体布局
```
[DataTable 属性标签...][None]
[4 字节 pad = 0]
[int32 行数 N]
[行 1][行 2]...[行 N]
```
`DT_ItemType` 实测：data 起点 0x52 → pad=0、行数=**3**，
行名分别为 `MELEE-KNIFE` / `MELEE-HAMMER` / `EVENT-HAMMER` ✓（与会话里 3 个近战武器吻合）

### 行内结构（用锚点反推）
```
0x5A  rowName = MELEE-KNIFE        (FName 8B)
0x62  Description                  (StructProperty tag)
0x6A    type = StructProperty
0x72    size = 439
0x7A    structName = PBMeleeWeaponDescription
0x82    value  (439 字节, 内含嵌套标签)
...
0x242 None                         (struct 结束)
0x24A Quota                        (IntProperty tag)
0x267 MeleeWeaponClass             (SoftObjectProperty tag)
0x28C None                         (行结束)
0x294 下一行 rowName
```
跨度校验：行 1 = 0x5A..0x294 = 570 字节。

### 关键规律
- **每个标签后跟 1 字节标志**（已在两个资产的顶层标签上交叉验证）
- **StructProperty 的 Size 不覆盖其内容末尾**：Description 的 size=439，
  但实际内容到 0x242 才结束（0x82→0x242 = 448 字节，差 9）
- 这 9 字节 = 最后一个嵌套属性（枚举，FName 8B）的 value + 1 字节标志

### 未解
- StructProperty 内嵌套标签的精确推进规则（已知 Size 与实际跨度不一致）
- 用 3 行小表可继续拟合：需要找到能精确从 0x5A 走到 1808 末尾的规则

### 工具
- `tools/datatable_parse.py` / `tools/datatable_probe.py`（当前为探测版）
- 下一轮应改为"锚点拟合"：用已知行边界反推每类标签的真实推进量

## 八、**重大修正：pak 索引编码条目表偏移是变长的**

### 问题
`tools/pakindex.py` 里编码条目表起点原来是**硬编码 0x8A**。
实测发现：该起点 = **头部结束 + 0x44**，而头部长度随 mount point 字符串变化：

| pak | mount point | 头部结束 | 正确起点 | 旧硬编码 0x8A |
|---|---|---|---|---|
| pakchunk0 | `../../../` | 0x2E | **0x72** | ✗ 错（整体偏移 2 个条目）|
| pakchunk1002/1/2 | `../../../ProjectBoundary/Content/` | 0x46 | **0x8A** | ✓ 恰好正确 |

### 后果（诚实记录）
- **pakchunk0 的所有提取都错位了 2 个条目** → 路径与内容不匹配
- 之前分析的所有 DataTable 其实是**别的资产**的内容
- Kismet 语料（466 资产）中来自 pakchunk0 的部分，**路径归属是错的**；
  内容本身真实且内部自洽（字节码 vs 自身导入表交叉验证仍成立），但"哪个资产"错了

### 修复
```python
self.entries_off = o + 0x44     # o = 头部解析结束位置
```

### 验证
| pak | 抽查资产名匹配 |
|---|---|
| pakchunk0 | **6/6** |
| pakchunk1002 | 3/3 实质匹配（另 3 条是 `_C` 类名后缀，非错位）|
| pakchunk1 | 4/4 实质匹配（同上）|
| pakchunk2 | 部分资产首导出是 `BodySetup` 等子对象，属正常 |

## 九、正确的 DataTable 数据（修正后）

| 资产 | uasset | uexp | 说明 |
|---|---|---|---|
| **DT_WeaponDefinition** | **33,306** | **74,793** | **真正的武器表，46 行** |
| DT_WeaponPartDefinition | 43,277 | 179,303 | 武器配件表 |
| DT_WeaponConfigDefinition | 84,907 | 594,910 | 武器配置 |
| DT_ItemType | 1,576,690 | 2,306,383 | 物品类型（大表）|

### DT_WeaponDefinition 结构（实测）
```
0x00..0x55  属性标签: ParentTables(ArrayProperty size=16) / RowStruct(ObjectProperty size=4)
0x56        pad = 0
0x5A        rowCount = 46
0x5E        首行 rowName = 'GSW-AR'
0x66        首标签 name = 'Description'
0x6E          type = 'StructProperty'
0x76          size = 340
0x7E          structName = 'PBWeaponDescription'
0x86          value ...
```

行结构体（SDK）: `FPBWeaponDefinitionRow` size 0x210，
字段 Description(0x8)/CustomScope(0xC0)/PropertyConfigID(0x1B0)/Quota(0x1B8)/
WeaponClass(0x1C0)/DefaultConfig(0x1E8)。

### 仍未解
- Description(StructProperty) 内容（340 字节）的**内部框架**：
  按嵌套 tag 解析会跑飞，说明结构体内部不是纯 tag 流（可能含 unversioned 段）
- 下一步：用 SDK 里 `FPBItemDescription` 的字段列表 + 已知值做对齐

## 十、Description 结构体内部（这次突破）

### 关键：结构体内容确实是 tag 流

在 `DT_WeaponDefinition` 首行 `GSW-AR` 的 `Description`（340 字节 @0x86）里，
按 FName 扫描出完整的属性序列：

| 值内偏移 | 属性名 | 类型 |
|---|---|---|
| +0x011 | **SubType** | EnumProperty |
| +0x019 | EnumProperty | — |
| +0x029 | `EPBWeaponSubType` | 枚举名 |
| +0x032 | `EPBWeaponSubType::AR` | 枚举值（= AR，与该行 `GSW-AR` 吻合）|
| +0x03A | **DisplayName** | TextProperty |
| +0x07C | **Description** | TextProperty |
| +0x0C5 | **LargeTexture** | SoftObjectProperty |
| +0x0EA | **MediumTexture** | SoftObjectProperty |
| +0x103 | `None` | 嵌套结束符 |
| +0x10F | **SmallTexture** | SoftObjectProperty |
| +0x12C | `5012003` | 字符串值 |
| +0x134 | **ItemType** | EnumProperty |

**与 SDK 的 `FPBItemDescription` + `FPBWeaponDescription` 字段完全对应**:
DisplayName / Description / LargeTexture / MediumTexture / SmallTexture / ItemType / SubType ✓

### 新发现：结构体开头有 17 字节全零前缀
```
0x86..0x96 = 17 个 0x00
0x97 = 'SubType' 标签起点
```
17 = 1 + 16，疑似 `bHasPropertyGuid(1) + PropertyGuid(16)` 或结构体的
unversioned 标记 + 保留字段。**语义 // UNKNOWN**，但长度确定。

### 标签内部还有 1 字节位置差异
`SubType`(EnumProperty) 的枚举值 `EPBWeaponSubType::AR` 前有 1 字节，
说明 EnumProperty 的 1 字节标志在 **值之前**，而顶层标签的标志在 **值之后**。
需要下一轮用更多样本确认规律。

## 十一、下一步
1. 用首行的属性锚点拟合出精确的标签推进规则（含 17 字节前缀与 enum 的 1 字节）
2. 用同一规则解析全部 46 行，验证能精确走到 uexp 末尾
3. 成功后即可实现"复制一行 + 改名 + 改值"的写入器

## 十二、**DataTable 格式完全解出（阶段②完成）**

### 最终格式
```
文件: [属性标签...][None] [int32 pad=0] [int32 rowCount] [row...] [尾部 4 字节混入下一文件魔数]
row : [FName rowName][tag...][None]
tag : [FName name][FName type][i32 size][i32 arrayIndex]
      [类型附加]
      [1 字节 bHasGuid]
      [16 字节 Guid]  ← 实测 StructProperty 即使 bHasGuid=0 也带 16 字节
      [value size 字节]
类型附加:
  StructProperty  +8  (structName FName)
  EnumProperty    +8  (enumName FName)
  ByteProperty    +8  (enumName FName)
  ArrayProperty   +8  (innerType FName)
  MapProperty     +16 (inner + value type FName)
  BoolProperty    +1  (值内联，size=0)
```

### 验证结果
| 表 | 行数 | 解析 |
|---|---|---|
| **DT_WeaponDefinition** | **46** | ✅ 精确到 0x12425，剩余 4 字节是下一文件魔数 |
| DT_WeaponPartDefinition | 257 | ✅ 剩余 4 |
| DT_ItemType | 40,462 | ✅ 剩余 4 |
| DT_WeaponConfigDefinition | — | ❌ 0x17E 处 name index 非法（疑似含 BoolProperty 变体）|

### 42 行武器数据（样例）
| 行 | PropertyConfigID | Quota |
|---|---|---|
| GSW-AR | 5001001 | 5 |
| GSW-DMR | 5001002 | 5 |
| GSW-IDW | 5001003 | 2 |

每行固定 6 个标签：Description / CustomScope / PropertyConfigID / Quota / WeaponClass / DefaultConfig
—— 与 SDK 的 `FPBWeaponDefinitionRow` 字段**一一对应** ✓

行跨度 0x5E..0x12425 精确平铺（46 行共 74,695 字节），单行 1,318–1,721 字节。

### 工具
`tools/datatable.py` — 可复用解析器（`load(uasset, uexp)` → `dt.rows`）

## 十三、写入器方案（阶段③，下一步）

### 关键技巧：不改名字表
新增行的行名用 `FName(已有索引, num=1)`，显示为 `<原名>_0`。
**无需修改 .uasset 的名字表**（那会移动所有偏移，风险极高）。

### 写入三步
1. **复制一行**（选最小行，1,318 字节）追加到 `rows_end`
2. **改写行内字段**：
   - rowName → `FName(已有索引, 1)`
   - `PropertyConfigID` → 新 ID 对应的 FName（同样复用已有索引 + num）
   - `Quota` / Description 内数值按需改
3. **修补两处长度**：
   - uexp 头部 `rowCount` +1
   - .uasset 导出表的 `SerialSize` +新增行字节数

### 自检
写完后用 `tools/datatable.py` 重新解析，确认行数 +1 且能精确走到末尾。

## 十四、写入器完成 + 打包签名闭环（阶段③④进展）

### 写入器实测通过
`tools/datatable_write.py`

| 测试 | 结果 |
|---|---|
| 等长改值（GSW-AR 的 Quota 5→9）| ✅ 回读确认 = 9 |
| 新增行（复制首行，46→47 行）| ✅ 回读 47 行，精确到 0x12ADE，剩余 0 |
| 改 PropertyConfigID | ✅ FName(211,1) → 显示 `5001001_0`（不碰名字表）|
| uasset SerialSize 同步 +1,721 | ✅ 33306 不变，导出 SerialSize 74789→76510 |

### 新武器行
```
行名:         GSW-AR_0
PropertyConfigID: 5001001_0
Quota:        9
其余字段:      复制自 GSW-AR
```

### 打包 + 签名闭环
```
repak pack work/pakstage work/mod_weapon_V11.pak --version V11 --mount-point "../../../"
  → 110,604 字节，2 个文件
  → ProjectBoundary/Content/GameData/CSVConfig/Item/DT_WeaponDefinition.{uasset,uexp}

sign_pak.py → mod_weapon_V11.sig (536 字节, 2 blocks)
verify_sig.py → VERDICT: PASS
  structure OK / pak-integrity OK / signature-math OK
```

### 回读验证（从 pak 内部）
用 `tools/pakindex.py` 重新打开自制的 pak：
```
条目数=2
  .../DT_WeaponDefinition.uasset off=0      size=33306
  .../DT_WeaponDefinition.uexp   off=33359  size=76510
行数=47  结束=0x12ADE  剩余=0   ✅
```

### 部署
已放入 `work/game/ProjectBoundary/Content/Paks/`：
- `pakchunk1000-WindowsClient.pak` (110,604)
- `pakchunk1000-WindowsClient.sig` (536)

测试环境的 exe 已是补丁版（SHA256 `021CF462D980659F...` = `patched_final10.exe`），
原版备份 `exe-pristine-local.bak` 哈希 `181C49FFB522B3EB...` 与任务书一致。

### 实机验证：**未完成**
以 `-log -stdout -server -nullrhi -nosplash -NoWindow -map=Warehouse` 启动，
进程运行 6 分钟、CPU 376s、内存 1.1 GB，但 **stdout 日志 0 字节、无 UE 主日志**。

可能原因：
1. 31.45 GB 的 12 个官方 pak 挂载耗时超过观察窗口
2. `Start-Process` 的 stdout 重定向无法捕获 UE 控制台输出
3. 需要 Steam 客户端配合（Steam 在运行，但游戏可能等待别的条件）

**下一步**：改用 `-FullStdOutLogOutput` + 更长窗口 + 直接查 `Saved/Logs` 下的主日志；
或手动启动确认。

## 十五、实机 A/B 结果（重要，含一次系统死机）

### 启动方式（已跑通）
```
exe: work\game\ProjectBoundary\Binaries\Win64\ProjectBoundarySteam-Win64-Shipping.exe
args: -log -stdout -server -nullrhi -nosplash -NoWindow -map=Warehouse
cwd : Binaries\Win64
前提: 需把真实游戏的 dxgi.dll / Payload.dll / steam_appid.txt 复制进 Binaries
      （否则 stdout 为空、无心跳日志）
```

### A 侧（我们的正确 pak）——健康
```
[SERVER] Server is now listening.
[BRT-LEVEL] bound world driver to collections=2
[HEARTBEAT] PlayerCount = 0     ← 每 ~2s 持续
```
日志 61 行，100 秒内不退出、稳定运行。

### B 侧（把我们 pak 里 DT 的 rowCount 改成 0x7FFFFFFF）——崩溃/死机
- 第 1 次：进程在到达 listening 前退出
- 第 2 次：**整台机器死机**（实测"刚才死机了"）

原因判断：引擎按 rowCount 去读 21 亿行 → 内存爆炸，
这**只可能发生在引擎真的打开并解析了我们 pak 里的 DT** 的前提下。

### 结论（证据强度：强，但非直接读取日志）
**自制 pak 的优先级覆盖成立**，游戏确实读取了我们 pak 中的 `DT_WeaponDefinition`。
- 支撑：A 稳定 / B 崩溃 的对照，以及 B 的失败模式（巨量行数）只能由"读到了我们的表"解释
- 局限：没有直接的"已加载我们的资产"日志行

### 安全教训
不要把 rowCount 改成天文数字——会拖死整机。
后续 A/B 应改用**无爆炸风险**的单字段扰动（例如把某个 Quota 改大、或把某行的
PropertyConfigID 改成不存在的值），并限制运行时间。

### 当前状态
- `work/game/.../Paks/pakchunk1000-WindowsClient.pak` 已恢复为**正确版**
  （SHA256 `9616F80AAF5FD8CC...`）
- 无残留游戏进程

## 十六、跨表依赖发现 + 完整 mod（这次）

### BoolProperty 解析修复
`FPropertyTag` 里 BoolProperty 的 `BoolVal` 是 **1 字节内联在标签中**（不是 FName）。
修复 `tools/datatable.py` 后，**四张表全部解析通过**：

| 表 | 行数 | 剩余 |
|---|---|---|
| DT_WeaponDefinition | 46 | 4 |
| DT_WeaponPartDefinition | 257 | 4 |
| DT_WeaponConfigDefinition | **48** | 4 |
| DT_ItemType | 40,462 | 4 |

（尾部 4 字节是下一个文件魔数 `C1 83 2A 9E`，非本表数据）

### 关键依赖：新武器必须同步登记配置表
`DT_WeaponConfigDefinition` 的行名就是武器 ID（`5001001`…），交叉对账结果：

- 武器表 46 行的 `PropertyConfigID` → **全部**能在配置表找到（0 缺失）
- 配置表多出 4 行：`RCV-GSW-IAR` / `RCV-GSW-BR` / 两个 `_HC`（只有配置、无武器定义）

**不变量：每个武器的 PropertyConfigID 必须有对应配置行。**

### 完整 mod（双表）
| 表 | 原行数 | 新行数 | 新增行 |
|---|---|---|---|
| DT_WeaponDefinition | 46 | **47** | `GSW-AR_0`（ID `5001001_0`，Quota 9）|
| DT_WeaponConfigDefinition | 48 | **49** | `5001001_0`（复制 `5001001`）|

交叉校验：新武器的 `PropertyConfigID = 5001001_0` **存在于**配置表 ✓

### 打包 + 部署
```
mod_full.pak   4 个文件（两张表的 uasset+uexp）
mod_full.sig   580 字节 / 13 blocks / verify_sig VERDICT: PASS
部署为 pakchunk1000-WindowsClient.{pak,sig}
```
从 pak 内回读：武器 47 行（末行 `GSW-AR_0`）、配置 49 行（末行 `5001001_0`），**均剩 0**。

### 仍未完成
客户端内"新武器在武器列表可见"的**直接观察**。
需要启动客户端进对局确认（服务器模式看不到 UI）。

## 十七、图鉴数据源确认 + 客户端不读我们的包（关键结论）

### 图鉴来源 = DT_WeaponDefinitionRedirection（角色武器映射表）
实测该表 **828 行**，行名格式 `<角色>_<武器ID>`，字段 `WeaponDefinitionID`：

| 角色 | 行数 | 基础武器 |
|---|---|---|
| PEACE / PROBE / SNIPER / FORT / SPIKE / FIXER | 各 92 | **各 46 把**（+46 个 HC 变体）|
| SPIDER | 92 | — |
| BILL / RECON-HC / ASSAULT-HC / SUPPORT-HC | 各 46 | — |

**PEACE 的 46 把基础武器与截图完全一致**（GSW-AMR、GSW-AR、GSW-CARKIT…）。
`PEACE_GSW-AR` → `WeaponDefinitionID = 'GSW-AR'`。

→ 猜想正确：**武器是按角色配置的**，新增武器必须在这张表里给每个角色加行。

### 完整注册链（已全部实现）
| 表 | 路径 | 新增 |
|---|---|---|
| DT_WeaponDefinition | CSVConfig/Item/ | `GSW-AR_0`（配额 9）|
| DT_WeaponConfigDefinition | CSVConfig/Item/ | `5001001_0` |
| DT_ItemType | CSVConfig/Item/ | `GSW-AR_0`（Type=Weapon）|
| DT_RawItemType | CSVConfig/Item/ | `GSW-AR_0` |
| DT_WeaponDefinitionRedirection | CSVConfig/ItemIDRedirection/ | 6 角色 × `ROLE_GSW-AR_0 → GSW-AR_0` |

产物 `work/mod_v5.pak`（10 文件 / 4.96 MB），签名 `verify_sig` **PASS**，
解析器回读全部正确。

### **但客户端不生效**
| 测试 | 改动 | 客户端表现 |
|---|---|---|
| 1 | DT_ItemType 把 `GSW-SMG` 类型改成 WeaponPart | ❌ GSW-SMG 仍在 |
| 2 | DT_WeaponDefinition 删掉 `GSW-SMG` 整行 | ❌ GSW-SMG 仍在 |
| 3 | 5 表全量 + 角色映射 | ❌ `GSW-AR_0` 不出现 |

pak 命名试过三种：`pakchunk1000` / `pakchunk99999` / `aaa`（order=-1），**全部无效**。
客户端确实持有该 pak 文件句柄（写锁探测通过），但内容不生效。

### 服务器读（对照证据）
空 uexp 探测包 → 服务器 **未到达 `Server is now listening`**（仅 18 行日志），
换成正常内容后正常。说明**服务器读我们的 pak，客户端不读**。

与分支包 README 的已知限制一致：「只测试了专用服务器；客户端渲染链路待验」。

### 下一步
查客户端为什么不用自制 pak：
1. 客户端是否有额外验签/白名单（补丁只覆盖了服务器命中的分支）
2. `FPakFile+0x249` 读取门在客户端路径是否被置 1
3. 是否只接受 `pakchunkN` 且 N 在某个清单内

## 十八、**重大突破：找到正确的表，新增武器成功**（这次）

### 关键发现：游戏读父表，不读复合表
`DT_WeaponDefinition` 是 **CompositeDataTable**，有 3 个父表：

| 资产 | 行数 |
|---|---|
| DT_WeaponDefinition（复合）| 46 |
| **DT_WeaponDefinition_Release** | **22** ← 游戏实际读取 |
| DT_WeaponDefinition_Hardcore | 22 |
| DT_WeaponDefinition_Event | 2 |

22 + 22 + 2 = 46 —— 复合表是 cook 时的合并产物，运行时引擎读**父表**。

**验证（决定性）**：
- 改复合表（删行/加行/换类）→ **全部无效**
- 改 **Release 父表**删掉 `GSW-SMG` → **图鉴里它消失了** ✅
- 改 Release 父表新增 `GSW-AR_0` + 重定向表加 6 角色映射 → **图鉴出现两把 GSW-AR** ✅

### 新增武器链路（已验证）
1. `DT_WeaponDefinition_Release` 加行（用 `FName(已有索引, num=1)` 避免改名字表）
2. `DT_WeaponDefinitionRedirection` 给每个角色加 `<ROLE>_<新枪>` 映射
3. 打包 → 签名 → 图鉴出现新条目

### 剩余问题：两把枪"身份重合"
两把都是 `GSW-AR`（同一显示名 / 同一 PropertyConfigID / 同一 WeaponClass），
引擎视为同一把枪的两个引用。要做**真正独立的新枪**，必须给出全新 ID/名字。

### 名字表格式（新解，未完全破解）
`.uasset` 名字表：`[int32 长度][ASCII 字符串][4 字节 未知值]`
- 已尝试并排除：djb2(shl5+xor)、djb2(add)、crc32、fnv1/fnv1a、大小写折叠变体 —— **全部不匹配**
- 该 4 字节语义 **// UNKNOWN**
- 名字表尾 0x25F 到导入表 0x8022 之间还有其它数据，插入新名字需整体移位

### 字符串表（已完全掌握）
`StringTable/Localization/Item/Weapon/Weapon.{uasset,uexp}`
格式：`[int32 长度][ASCII 键或值]` 成对出现，**明文**。
等长改名已验证：`GSW-AR` → `NOVA-1` / `NEON-X`，游戏内显示立即变化。

### 已排除的"数值来源"
| 位置 | 结论 |
|---|---|
| DT_WeaponConfigDefinition（398 字段，35/300）| ❌ 游戏显示 30/120，不匹配 |
| DA_WeaponDefault_GSW-AR（DataAsset）| ❌ 只有配件/皮肤映射 |
| WP_GSW_AR 蓝图 | ❌ 名字表里无 AmmoPerClip |
| 显示名 | ✅ 字符串表 |

### 下一阶段
1. 试往名字表追加名字（4 字节填任意值，看引擎是否校验）
2. 克隆现有资产做新枪的美术（等长改名，如 `WP_GSW_AR` → `WP_NOVA01`，都是 9 字符）
3. 给新枪配独立字符串表键、独立 PropertyConfigID

---

## 十九、**最终解：完整新增武器流程（已实机验证成功，t4，2026-12-14）**

### 真正的根因：`DT_ItemType` 的“角色前缀行”

之前一直以为“新增行在游戏里查不到”（改已有行生效、新增行不生效），实际是被这一环误导：

- `GetItemDescription(WeaponScope 条目)` 会查 `DT_ItemType` 的同名行（`<ROLE>_<ID>`）→ 查不到 → 返回默认空 `FPBItemDescription`
- 界面于是显示 `{ItemName}` / 0 / 未解锁 / 无模型 / 数值全 0
- 我们当时只往 `DT_ItemType` 加了**裸 `<ID>`** 行，**没加 `<ROLE>_<ID>` 行**

佐证：
- t3 用隐藏槽 `RU-KP9`：`PEACE_RU-KP9` 在 `DT_ItemType` 本来就存在 → 成功
- exp_r 把已有 redirection 行 `PEACE_GSW-CDP` 改指向 NOVA-01 → 该 ItemType 行存在 → 显示正常

**结论：新增行本身没问题**（DataTable RowMap 能查到）。t4 之前的所有“新增行查不到”推论作废。

### 完整流程（已实机验证）

| 步骤 | 表 / 文件 | 操作 |
|---|---|---|
| 1 | `DT_WeaponDefinition_Release`（复合表父表）| 新增行 `<ID>`（复制 `GSW-AR`），设 `Description.DisplayName` / `Description.Description` = FText 字符串表 key、`Quota`、`PropertyConfigID`、`WeaponClass`、`DefaultConfig` |
| 2 | StringTable `.../Weapon/Weapon` | 新增 `ITEM_WEAPON_<ID>.NAME` / `.DESCRIPTION` |
| 3 | `DT_WeaponDefinitionRedirection` | 每个角色新增 `<ROLE>_<ID> → <ID>` |
| 4 | `DT_CharacterDefinition_EarlyAccess` | 每个角色 `CustomScope.WeaponScope` 追加 `<ROLE>_<ID>`（**必须是带角色前缀的重定向行名**）|
| 5 | **`DT_ItemType`** | 新增 `<ID>` 行 **+ 每个角色 `<ROLE>_<ID>` 行**（复制 `<ROLE>_GSW-AR`，Type=0x0606）**← 关键** |
| 6 | `DT_RawItemType` | 新增 `<ID>` 行（复制 `GSW-AR`）|
| 7 | `DefaultEngine.ini` `[/Script/ProjectBoundary.PBDataTableManager]` | `+DefaultWeaponDefinitionTableIDScope=<ID>`（图鉴枚举列表）|

### 打包

cook（`-cookall`）→ 取 `Saved\Cooked` 的：`DT_WeaponDefinition_Release`、`DT_CharacterDefinition_EarlyAccess`、`DT_WeaponDefinition`（复合）、`DT_CharacterDefinition`（复合）、`DT_ItemType`、`DT_RawItemType`、`DT_WeaponDefinitionRedirection`、`StringTable .../Weapon/Weapon` + `Config\DefaultEngine.ini`
→ `repak pack --version V11 --mount-point "../../../"` → `sign_pak.py` → `pakchunk1000-WindowsClient.pak/.sig`

### 验证（t4 实机）

- 干员选枪界面：`NOVA-01`（Quota 9），名字/数据/模型均正常 ✅
- 图鉴：20 把，`NOVA-01` 显示正常 ✅
- 原有 19 把不受影响 ✅

### 其它发现

- **图鉴武器列表 = ini 的 `DefaultWeaponDefinitionTableIDScope`**（19 把），不是表里推出来的
- **隐藏/废案武器**：`RU-KP9`（显示名 VAP-9）、`RU-PTRD`、`RU-TP82` —— 不在任何 WeaponScope、不在 ini 列表，可当空槽位（t3 借用 RU-KP9 也成功）
- `-log -stdout` 在 Shipping 版基本没输出（只有 LogMemory）
- 存档 `Saved\SaveGames\<steamid>.sav` 是 `GVAS` → `PBPersistentUser_BP_C.Armorys.PBArmory.OwnedItems`（PBItem），无武器解锁字段
- meta 服务器（BoundaryMetaServer）没有“武器解锁/激活”RPC；`QueryAssets` 全量下发 48 武器 + 257 配件

### 未验证

- 装备/进对局：服务器 `setRoleLoadout` 会查服务器 DB 的 `Unlocks` 表（NOVA-01 可能缺记录）

### t5：把废案武器放出来（同样验证可行）

三把废案/隐藏武器：`RU-KP9`（显示名 VAP-9）、`RU-PTRD`（PTRD）、`RU-TP82`（TP82）

- 它们的 `DT_WeaponDefinition_Release` 行、角色前缀 `DT_ItemType` 行（6 角色 × 3）、`DT_RawItemType` 行、
  重定向行、字符串表键、蓝图资产（`WP_KP9` / `WP_RU_PTRD` / `WP_TP82`）**全部本来就存在**
- 只缺：① 6 角色 `WeaponScope` 里的 `<ROLE>_<ID>` 条目；② ini `DefaultWeaponDefinitionTableIDScope` 里的 ID
- 加上这两处后即可显示（t5 已部署：图鉴 19 + NOVA-01 + 3 = 23 把；选枪列表各角色 +4 项）

## 二十、NOVA-01 “未解锁”排查（未解决，2026-12-14）

现象：t4/t5 部署后 `NOVA-01` 在选枪列表条目上带 🔒、右上角显示“未解锁 / 未解锁”，
但 3 把隐藏武器（VAP-9=RU-KP9、PTRD、TP82）在同环境下是**解锁**的。

已试（均无效，仍锁）：

| 尝试 | 结果 |
|---|---|
| 本地存档 `OwnedItems` 加 7 条 NOVA-01 物品（`<ROLE>_NOVA-01` ×6 + `NOVA-01`）| ❌ |
| `DT_RawItemType` 的 `RedirectionItemArray` 改成 NOVA-01 的 6 个角色变体（t6）| ❌（但这是数据正确性必须修的）|
| `DT_Progression_Weapon` 复制 GSW-AR 的 33 行 → `NOVA-01_*`（t7）| ❌ |
| 清空本地存档让它重生（旧档 `work\savegames_backup_before_clean`，新档 1.4KB 空）| ❌ |

已确认：

- 服务器 `Unlocks` 表本来就有 NOVA-01（48 条），不是服务器解锁问题
- 本地存档 `OwnedItems` ≈ `DT_ItemType` 全表（40459/40462 重合），不是“拥有列表”
- `DT_ProgressionItem` 里角色前缀行只有 3 个角色有 (PEACE/PROBE/FORT)，隐藏武器为 0 行也照样解锁 → 排除

NOVA-01 仍缺、隐藏武器都有的数据（按判断：解锁应与皮肤/配件/涂装无关）：

- `DT_WeaponPartSlotPaintingScope` 行
- `DT_WeaponSuitDefinition` 皮肤（`SkinKP9Original` 等）
- `DT_WeaponPartDefinition` 配件
- `DT_WeaponPartRedirection` / `DT_WeaponPartSlotPaintingRedirection`
- `DT_WeaponDefinition_Hardcore` 的 HC 行
- `DT_PartnerItemDefinition`（`RU-KP9_Original_PTTwitch`）

当前部署：t7（`work\mod_weapon_t7.pak` + sig，pakchunk1000）。
备份：旧存档 `work\savegames_backup_before_clean\`；存档改动前备份 `work\save_backup_pre_unlock_nova.sav`。

## 二十一、UI 字节码反解（进行中）

### 磁盘字节码格式（已解出，关键）

`UStruct::SerializeExpr`（Engine/Source/Runtime/CoreUObject/Private/UObject/Class.cpp:2142）
通过 `FPropertyProxyArchive`（PropertyProxyArchive.h）重写 Script 后写盘，与编辑器内存里的格式不同：

- `FField*` / `FProperty*` 操作数 → `FFieldPath`：`int32 路径长度` + N×`FName`(int32 索引 + int32 编号,8B) + `int32 owner 包索引`(4B)
- `UObject*` / `UClass*` / `UStruct*` 操作数 → `int32 FPackageIndex`(4B)
- `FName` 操作数 → 8B（索引+编号）
- 其余按 `UObject/ScriptSerialization.h` 的 `SerializeExpr` 结构

这是旧 4 字节指针解码器在中途 0xFF 错位的根因。

新解码器：`tools/kismet_ondisk.py`；在 `out/kismet_5.json` 的 1799 个函数上 **精确解出 1757 个（97.7%）**。
（`*_ExecuteUbergraph_*` 函数头有 4 字节前缀，跳过即可。）

### 锁显示的 BP 链路（`out/kismet_5.json` refs 扫描）

- `UMG_Item_Inventory::ExecuteUbergraph` / `UMG_Item_WeaponPart::ExecuteUbergraph`
  → 读 `bIsLocked` 控制 `Image_Locked` 的 `SetVisibility`
- `UMG_ItemDetailWidget::ExecuteUbergraph` → `bIsLocked` true 时调 **`DisplayLockStyle`**
  （`DisplayLockStyle` 已解码：隐藏 Equipped 框、显示 Locked 框、调 `SetLockText`）
- `SetLockText` 已解码（172 条指令）：按 `ItemID` 查表（DT_CharacterDefinition / DT_MeleeWeaponDefinition 等），
  用 `ProgressionID` 的 `Split("Level")` 生成“player level N”/“operator level N”/“reward”等解锁条件文本；
  找不到时写 `System_ShowRoom_Locked.Status`（“未解锁”）
- `Card_InGameOption::SetEquipedItemInfo` / `SetLockStyle` 也读 `bIsLocked`

**结论：`bIsLocked` 是 `PBItemCSTM_Base` 的 C++ 字段，BP 只读不写。**
写它的是 native 函数（`UMG_ItemCSTM_Inventory/Weapon` 的 `ExecuteUbergraph` 调用了 `UpdateItemDetail` / `Setup`）。

### 卡点 / 下一步

- native 符号映射不可靠：`symbols.tsv` 里 `UpdateItemDetail` 的 native RVA `0x1812E80` 反编译出来是静态初始化函数，
  不是它；FNameNativePtrPair 表没能从 exe 里直接定位到（字符串引用是 RIP 相对，非绝对指针）
- 下一步：继续找 `PBItemCSTM_Base::UpdateItemDetail`/`RefreshItem` 的真实 native 地址（或换个思路：
  从 BP `ExecuteUbergraph` 里对 `UpdateItemDetail` 的调用处拿 UFunction 包索引，再反查 UFunction 的 Func 指针）

### Round 4/5 追加

- 解开 `UMG_ItemDetailWidget::ExecuteUbergraph`（186B，偏移 4 起）：
  `if (bIsLocked) DisplayLockStyle(); else if (bIsEquipped) DisplayEquippedStyle(); else HideItemStateDisplay();`
  再按 `ItemSubType`/`ItemIntroduction` 设可见性
- `DT_ProgressionItem[PEACE_GSW-AR]`：Type=`EPBProgressionType::CharacterLevel`(FName idx 28)，ProgressionID=`PEACE_Level13`
  → `DT_Progression[PEACE_Level13]`：QuestID=`PEACE-LevelUp13`，Type=CharacterLevel，PreProgressionIDArray
- `UMG_ItemDetailWidget` 的 names 里确实引用了 `/Game/GameData/CSVConfig/Quest/DT_ProgressionItem`（SetLockText 用）
- 元数据服务器 `index.js`：`GetPlayerArchiveV2` 返回硬编码 `PlayerLevel: 0` + 每角色 loadout；
  它的 Unlocks 是“按杀敌数解锁”的自写逻辑（reconcileUnlocks），与客户端锁判定无关
- 当前 Content 下 650 张表里，含 `GSW-AR` 字样但不含 `NOVA-01` 的有 21 张（多为名字表噪音/未补的配件、皮肤、商店表）
- 仍未拿到 native `UpdateItemDetail` 地址；exe 里 `UpdateItemDetail` 仅在 .rdata 名字区出现 1 次（0x4a7ea08），
  .text 无 RIP 引用、无 8 字节指针引用

### Round 6 突破：bIsLocked 的真实判定

- 之前算错 RVA 导致找不到引用；`UpdateItemDetail` 字符串 RVA=0x4a7f408(VA 0x144a7f408)，
  在 .rdata 的 `FNameNativePtrPair` 表里找到两组 {name, FNativeFuncPtr}：
  - 0x4a82f00 起的表：`RefreshItem→0x18106F0`、`ToRange→0x1810A50`、`UnlockItem→0x1810AD0`、**`UpdateItemDetail→0x1810AF0`**
  - 0x4b00310 起的表：`EditSlot/PreviewSlot/RefreshSlot` + `UpdateItemDetail→0x180F700`（另一个类）
- `0x1810AF0` 反汇编 = exec thunk：`mov rax,[rcx]; jmp [rax+0x4b0]`（按对象虚表槽 0x4b0 调用）
- 在 .rdata 找 vtable：唯一一个 slot 0x4b0 函数引用偏移 0x26a 的候选是
  **vtable @ 0x4daca18**（0x490=EditItem? 0x498/0x4a8/0x4b0：0x2d1a870/0x2d19900/0x2cb7390/0x2cd9e70）
- 顺着 `PBItemCSTM_Base::UpdateItemDetail` 的调用链，在 src_pdata 里找到几个"刷新控件字段"的函数
  （0x172adb0/0x172adf0/0x172ae80/0x172b290…），它们都做同一件事：
  ```
  cVar1 = HasItem(manager, &this->ItemId)        // FUN_1416cdda0
  this->bIsLocked = (cVar1 == 0)                 // 0x26a
  ```
  （0x172adf0/0x172ae80 还顺便算 bIsEquipped）
- `HasItem`（FUN_1416cdda0，110B）：
  1) 开头有两个全局数组比较；`if (!bVar5) return 1;`（可疑的兜底分支）
  2) `HasSelectedRole(FName, 0)` 角色快捷分支
  3) 遍历 `ArmoryManager->Armorys.OwnedItems`（manager+0x40 数据指针，+0x48 数量）找 ItemId → 找到返回 1
  → 所以 **bIsLocked = 物品不在 Armorys.OwnedItems 里**
- 排除项里“本地存档 OwnedItems”的旧结论需要重新审视：之前往存档塞了 NOVA-01 的 7 条没生效
  （对比 pre 存档 6238513B → 加后 6239466B，OwnedItems 数组 0x5F1224→0x5F16DD，结构上看像是改对了）
  可能是①存档没被读（被覆盖/路径）②OwnedItems 的来源不是存档（默认来源没找到）
  ③HasItem 开头那个全局分支
- 还查了：游戏 paks 里没有 `PBArmoryDefaultConfig` 命名的资产；`PBPersistentUser_BP` 只有 2.8KB/2KB
  （装不下 40480 条 OwnedItems）；exe 里没有 `/Game/` 硬编码路径；DefaultConfig(manager+0x58) 怎么赋值未知
- 注意：`UMG_ItemCSTM_Weapon` 等 BP 的 ItemId 来自 WeaponScope（`PEACE_GSW-AR` 这种角色前缀名），
  DT_ItemType 里 bare 与角色前缀行都有，存档里也都存在（`PEACE_GSW-AR` True）

### 下一步（Round 7+）

- 决定性实验：把存档里 `OwnedItems` 的 `PEACE_GSW-AR` 删掉（或整表清空）→ 看 GSW-AR 是否变锁
  （若变锁 → 存档就是来源，那之前失败的原因要查；若不变 → OwnedItems 来自别处）
- 或找一个 **测试用假物品** 验证 OwnedItems 的来源

### Round 8/9 追加

- 做了“等长替换”实验：把旧存档 OwnedItems 里的 `PEACE_GSW-CDP`(13字符) 原地替换为 `PEACE_NOVA-01`(13字符)，
  恢复该存档启动游戏 → **GSW-CDP 仍解锁，NOVA-01 仍锁** → 存档里的 OwnedItems 不决定锁定
  - 注意：这个实验有个前提假设——widget 的 ItemId 是 `PEACE_xxx` 角色前缀名。如果其实是 **裸名**（`GSW-CDP`），
    那么实验其实没测到（`GSW-CDP` 那条没被改）。**下一轮要先确认 ItemId 到底是哪种**。
- `HasItem` 里那两个全局 TArray 的初始化函数（0x622810 / 0x6227a0）填的是
  `"Mock"`/`"LogicServer"` 与 `"Origin"`/`"127.0.0.1:7777"` 这种**服务器/命令行配置字符串**（语义仍不明）
- pak 索引里有些 uasset 条目的 size 是垃圾值（如 0x60000000），逐个读会卡死；扫描时要跳过 size>20MB 的条目
- 全 pak 扫描（uasset 与 <30MB uexp）没有任何文件包含 `PBArmoryDefaultConfig` / `PBDefaultWeaponArmory` 字符串
  → `ArmoryManager::DefaultConfig` 大概率不是磁盘资产（可能为空/未用）
- `PBPersistentUser` 的字段：`ArmorySaved`(0x48, FPBArmorySaved{OwnedItems,UnlockPoint,UsedUnlockPoint,Coin})、
  `Armorys`(0x68, FPBArmory)，`PBPersistentUser_BP` 只有 2827+2085 字节（不含名字表）
- `FPBDefaultWeaponArmory` / `FPBDefaultWeaponPartArmory` = {ItemId, TArray<FName> OwnedItems}（未找到用它的表/资产）

### Round 2 追加（2026-12-14）

- 验证 t8/t9 打包后的 `DT_ProgressionItem`：`PEACE_NOVA-01`（ProgressionID=PEACE_Level13）与
  `PEACE_GSW-AR`（改成 PEACE_Level99）确实在 pak 里 → 实机结果（无变化）可信，**DT_ProgressionItem 不是锁的来源**
- 反查 native 符号：exe 里 `UpdateItemDetail` 等 UFUNCTION 名只出现在 **FName 池**（一串相邻名字 + 指针），
  .text 里没有对它的 RIP 相对引用（对 `EditItem`/`OnEquipItemComplete` 等同样扫也无引用）→
  `FNameNativePtrPair` 注册表不是用 `char*` 字面量直接引用的，`symbols.tsv` 的映射不可靠
- PE 结构：ImageBase=0x140000000，.text va=0x1000 rawp=0x600，.rdata va=0x4178000 rawp=0x4177600 等

### Round 3

- 解码 `UMG_ItemCSTM_Weapon::ExecuteUbergraph`（912B/116 条指令）：
  `UpdateItemDetail()` → `Setup(UMG_Item_Weapon, CharacterOwnedQuota, ItemQuota)` →
  `bIsEquipped` 控 `Border_Equipped`；`bHaveNewFlag` 控 `Image_NewFlag`；Hover/Preview/Equip/Edit 事件；
  **BP 全程没有读写 bIsLocked**（锁图标在 `UMG_Item_Inventory::ExecuteUbergraph` 里显示）
- 解码 `UMG_Item_Inventory::Setup`：只是 `UMG_Widget_ProgressBar.Setup(MaxQuota, Quota)`（配额条）
- `FPBWeaponConfigRow` 无武器 ID 回指字段（只是数值配置）；`FPBWeaponDefinitionRow` 无解锁字段
- → **bIsLocked 的赋值完全在 native `PBItemCSTM_Base::UpdateItemDetail` 里**

## 二十二、最终解决方案（exe 补丁，已实机验证）

### 验证

- 把 `PBArmoryManager::HasItem`（实现 `0x1416cdda0`，文件偏移 `0x16CD3A0`）入口改成
  `mov al,1; ret`（`b0 01 c3`）后启动游戏：**NOVA-01 显示为已解锁**（已确认）
- 说明判定链 `bIsLocked = !HasItem(ItemId)` 正确，唯一问题就是那个默认 OwnedItems 清单里没有 NOVA-01

### 交付

- 已给游戏本体 exe 打补丁（`ProjectBoundarySteam-Win64-Shipping.exe`，字节 `0x16CD3A0` 处 `b0 01 c3`）
- 原版备份：`work\exe_backup_shipping_original.exe`（以及 exe 同目录 `ProjectBoundarySteam-Win64-Shipping.exe.orig`）
- 可复现脚本：`tools\patch_unlock_hasitem.py [exe路径]`（幂等，会校验入口字节并另存 .orig 备份）
- 副作用：所有“未解锁”物品（皮肤/涂装等）也会被判断为已解锁
- 存档已恢复为原版（`work\save_backup_pre_unlock_nova.sav`）

### 事实链汇总（最终）

1. BP 只读 `bIsLocked`（`UMG_ItemDetailWidget::ExecuteUbergraph` → `DisplayLockStyle`）
2. 写 `bIsLocked` 的是 native 的控件刷新函数（`0x172adb0` 等，所有 ItemCSTM 子类一致）：
   `bIsLocked = !FUN_1416cdda0(manager, &ItemId)`
3. `FUN_1416cdda0`（HasItem）遍历 `ArmoryManager->Armorys.OwnedItems`（manager+0x40/0x48）
4. 清档后 OwnedItems 仍有约 40480 条默认项（≈ 全部 ItemType 行 + 角色行 + 少量杂项），但总是不含 NOVA-01；
   改存档/改表均无效，来源未找到（`DefaultConfig` 非磁盘资产、无 ini、无 exe 硬编码）
5. 打 HasItem 补丁后 NOVA-01 解锁 ✅

## 二十三、新武器不能改装配件（实测，2026-12-15，暂缓）

现象：NOVA-01、NOVA-02 以及放出来的三把废案武器（RU-KP9/VAP-9、RU-PTRD、RU-TP82）
都能选中/解锁，但**都不能安装配件**；原版 19 把正常。

初步分析（未验证）：

- 新增武器的 `DT_WeaponPartSlotPaintingScope` 行已加（抄源武器），但它只管涂装槽；
  配件兼容性更可能来自 `DT_WeaponPartDefinition`（每个配件声明适配的武器）/
  `DT_WeaponPartRedirection` / `DT_WeaponSuitDefinition`，新武器在这些表里没有条目
- 废案武器这三把的原始数据本来就全（含配件），却被同样的症状影响 →
  支持"配件按 ini 的 `DefaultWeaponDefinitionTableIDScope` 列表**索引**匹配"的假设：
  我们把新武器**追加在列表尾部**（19+1+3+1=24 把），若配件表里存的是
  "适配前 19 把"的整数索引，追加条目自然没有任何配件；原版 19 把索引不受影响
- 验证路径：解 `DT_WeaponPartDefinition` 某行，看武器引用是 FName 字符串还是整数索引；
  若是索引，尝试把新武器插进对应位置（或改配件表条目）

状态：暂缓，优先推进服务器复刻主线（见 docs/side-lines/metaserver/online-rpc-inventory.md）。
