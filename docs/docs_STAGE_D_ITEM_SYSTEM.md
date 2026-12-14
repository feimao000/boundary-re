# 阶段 D：物品子系统（2026-12-14）

## 一、UPBDataTableManager —— 游戏的表管理器

SDK 定义（`ProjectBoundary_classes.hpp`）显示它持有**全部表的软引用**，全部标注
`UPROPERTY(Edit, Config, Protected)`：

| 属性 | 类型 | 用途 |
|---|---|---|
| `ItemTypeMappingDataTable` | UDataTable | 物品类型表（DT_ItemType）|
| `RawItemTypeDataTable` | UDataTable | 原始物品类型表（DT_RawItemType）|
| `CharacterDefinitionDataTable` | UCompositeDataTable | 角色定义 |
| `WeaponDefinitionDataTable` | UCompositeDataTable | 武器定义 |
| `WeaponConfigDataTable` | UDataTable | 武器数值配置 |
| ...还有 20+ 张表 | | |

关键接口：
```cpp
FPBItemDescription GetItemDescription(const FName& ItemId);
```
**返回值类型（不是指针）** → 查不到时返回默认构造的空结构，**不会返回 null**。
所以 UI 不会因为"查不到"而崩溃，但显示名会为空。

## 二、表的实际结构（实测）

| 表 | 行名 | 行数 | 字段 |
|---|---|---|---|
| `DT_WeaponDefinition_Release` | 武器 ID（`GSW-AR`）| 22（+我们加的 1）| Description / CustomScope / Quota / PropertyConfigID |
| `DT_RawItemType` | 武器 ID（`GSW-AR`, `GSW-AR-HC`）| 438 | `RedirectionItemArray`(数组) + `Type`(枚举) |
| `DT_ItemType` | **详细物品 ID**（`GSW-AR_Original_PTMicro`）| 40,462 | `Type`(枚举) |
| `DT_WeaponConfigDefinition` | **PropertyConfigID**（`5001001`…`5001048`）| 48 | 398 个字段 |
| `DT_WeaponDefinitionRedirection` | `<角色>_<武器ID>`（`PEACE_GSW-AR`）| 828 | `WeaponDefinitionID` |

**注意**：`DT_WeaponConfigDefinition` 的行名是 **PropertyConfigID** 而非武器 ID
→ 多把武器可以共用同一行配置（NOVA-01 复用 5001001 = 与 GSW-AR 数值完全相同）。

`DT_ItemType` 的 40,462 行 ≈ 438 基础物品 × ~92 个皮肤/变体
（`GSW-AR` 精确匹配 1 行，前缀匹配 1,602 行）。

## 三、加武器需要的完整登记清单

| # | 表 | 需要的行 | 之前实验状态 |
|---|---|---|---|
| 1 | `DT_WeaponDefinition_Release` | `NOVA-01` | ✅ 已加 |
| 2 | `DT_WeaponConfigDefinition` | 可复用 `5001001` | ✅ 复用 |
| 3 | **`DT_RawItemType`** | `NOVA-01` | ❌ **从未加** |
| 4 | **`DT_ItemType`** | `NOVA-01`（详细 ID）| ❌ **从未加** |
| 5 | `DT_WeaponDefinitionRedirection` | `<角色>_NOVA-01` | ✅ 已加 |
| 6 | `DT_CharacterDefinition_EarlyAccess` | WeaponScope 加 NOVA-01 | ✅ 已加 |

**第 3、4 两处是历史上所有实验的共同缺口。**

## 四、推断（待实测）

`GetItemDescription(ItemId)` 的逻辑大概率是：
1. 查 `DT_ItemType` → 拿到 `Type`（EPBItemType）
2. 查 `DT_RawItemType` → 拿到 `RedirectionItemArray`
3. 组装成 `FPBItemDescription` 返回

若 ItemId 不在表里 → 返回默认空结构 → `DisplayName` 为空
→ UI 按钮可能显示空白，或在后续判断中被过滤。

**下一步实测**：把 3、4 补齐后，重新 cook + 部署 + 游戏内验证。

## 五、未完成项

- [ ] `GetItemDescription` 的原生实现反汇编（符号表给的 0x1BD5980，但 0x17D7220 反编译出来是 FName 相关 thunk，符号映射可能不准）
- [ ] `RedirectionItemArray` 的元素格式（读到 18 个元素，每个指向 DT_RawItemType 自身，格式待确认）
- [ ] UI 按钮的确切跳过条件（`InitWeaponList` 的 457 条字节码有解码错位，需要修正 Kismet opcode 宽度表）
