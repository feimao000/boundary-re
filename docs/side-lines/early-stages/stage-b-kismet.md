# 阶段 B：蓝图字节码 —— 结论（2026-12-14）

## 一、做了什么

### 1. UI 资产解包（已完成）
用 repak 从 pak 正确解包 UI 资产：

| pak | UI 条目 |
|---|---|
| pakchunk0 | 7,656 |
| pakchunk2 | 1,960 |
| pakchunk5 | 1,263 |
| pakchunk6 | 478 |

pakchunk5 已解包到 `Content/UI/`，清理坏文件（1 字节）后可用 1,805 个。

**重要教训**：我们自己写的 pakindex 解析 pakchunk5 的路径是错的（会把 `ProjectBoundary/Content/...`
解析成 `UI/...`，且 offset 错位导致解出压缩数据）。**必须用 repak**。

### 2. 字节码解析器（已按官方语义重写）
读 `Engine/Source/Developer/ScriptDisassembler/Private/ScriptDisassembler.cpp`（1,097 行），
提取了**全部操作码的真实序列化规则**，写出 `tools/kismet_disasm3.py`（递归表达式解析器）。

关键修正（之前猜错的）：
| 指令 | 错误假设 | 实际 |
|---|---|---|
| `EX_Let`(0x0F) | 8 字节 FName | **4 字节 FProperty 指针** |
| `EX_LetBool`(0x14) | 8 字节 | **0 字节**（纯两个子表达式）|
| `EX_ObjectConst`(0x20) | 8 字节 | **4 字节** |
| `EX_LetObj`/`EX_LetWeakObjPtr` | 8 字节 | **0 字节** |
| `EX_Context`(0x19) | 8 字节固定 | **子表达式 + skip(4) + ptr(4) + 子表达式** |
| `EX_MetaCast`/`ObjToInterfaceCast` 等 | 8 字节 class | **4 字节 + 子表达式** |
| `EX_TextConst`(0x29) | 简单长度 | 5 种子类型，各有不同结构 |

### 3. 提取器（两个版本）
- `tools/kismet_extract.py`（原有，反向 rfind 策略）
- `tools/kismet_extract_file.py`（新写，直接从解开后的 uasset/uexp 读）

## 二、硬结论：手工从 uexp 定位字节码不可靠

实测三组数据：

| 数据源 | 提取方式 | v3 解析完美率 |
|---|---|---|
| `out/kismet_corpus.json`（pak 直接提取）| 反向 rfind | 2,012/3,652（55%）|
| 同一份语料 | 线性解码 v2 | 2,561/3,652（67%）|
| `out/kismet_ui.json`（工程文件提取）| 正向最长候选 | 235/947（25%）|

**同一个函数在两份提取结果里字节码完全不同** —— 说明 uasset/uexp 配对或偏移计算有问题。

失败原因分布：
- `unknown op 0xFF` 173~561 次 → 0xFF 不是合法操作码，说明读到的是数据而非指令
- `eof` 41~95 次 → 字节码长度不足

## 三、为什么手工定位这么难

UE4.27 里 `UFunction` 的 export 数据顺序是：
```
UStruct::Serialize 部分（SuperStruct / Children / ChildProperties ...）
FunctionFlags (4B)
Script 字节码 [i32 count][bytes]
后续属性
```
`UStruct` 部分的字段在 cooked 包里是**变长**的，所以字节码的偏移不是固定值。
靠"找以 0x53 结尾的合理长度"猜，成功率有限。

**正确做法**必须是引擎级：让 UE 自己反序列化 UFunction（`UFunction::Script` 就是干净的字节码数组）。

## 四、引擎级方案为什么也没走通

写了 `PBKismetDumpCommandlet`（可遍历 UFunction 并导出 `Script`），但：
**cooked 蓝图资产无法在编辑器里加载**
```
FAILED to load /Game/UI/MainMenu/Profile/UMG_ProfilePageBase
```
推测：cooked 蓝图的 `BlueprintGeneratedClass` 重建需要蓝图编译器（编辑数据被剥离）。

## 五、B 阶段的实际收获（已足够支撑后续）

即使没有完整反汇编，`InitWeaponList` 的**字符串引用列表**已足够说明它的逻辑：
```
ClearChildren → GetDataTableRowFromName(DT_CharacterDefinition, CharacterID)
→ CustomScope.WeaponScope 数组 → 循环 → WeaponID
→ GetDataTableRowFromName(DT_WeaponDefinitionRedirection)
→ GetItemDescription → DisplayName → Create(ProfileWeaponButtonWidget) → AddChild
```
**列表里没有 IsEmpty / Equal / Len 之类的条件函数** → 说明 UI 不检查名字是否为空，
只要 WeaponScope 里有 ID 就会建按钮。

这条结论已被 D 阶段采纳。

## 六、待办

- [ ] 字节码定位若要彻底解决，需要运行时 hook（游戏内 dump UFunction::Script）
- [ ] 或修好 BP 资产的编辑器加载（可能是父类反射不完整）
- [ ] 当前 55% 可解析的语料足够做定性分析，不做精确指令级还原
