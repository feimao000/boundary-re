# 阶段 A：原生 C++ 逻辑 + 配置（2026-12-14）

## 一、突破口：ini 配置解密成功

之前直接读 pak 里的 `.ini` 得到的是垃圾数据（我们自己写的 pakindex 对 pak 条目解析有误）。
改用 **repak 解包**后，`ProjectBoundary/Config/DefaultEngine.ini` 完全可读（64,091 字节）。

### 游戏的数据表管理器配置（`[/Script/ProjectBoundary.PBDataTableManager]`）

40+ 张表路径全部明文可见，关键 6 张：

```ini
ItemTypeMappingDataTable   = /Game/GameData/CSVConfig/Item/DT_ItemType.DT_ItemType
RawItemTypeDataTable       = /Game/GameData/CSVConfig/Item/DT_RawItemType.DT_RawItemType
CharacterDefinitionDataTable = /Game/GameData/CSVConfig/Item/DT_CharacterDefinition.DT_CharacterDefinition
WeaponDefinitionDataTable  = /Game/GameData/CSVConfig/Item/DT_WeaponDefinition.DT_WeaponDefinition
WeaponConfigDataTable      = /Game/GameData/CSVConfig/Item/DT_WeaponConfigDefinition.DT_WeaponConfigDefinition
```

**验证了 D 阶段的结论**：游戏读的就是这 6 张表，且武器定义读的是**复合表**
`DT_WeaponDefinition`（我们改的 `DT_WeaponDefinition_Release` 是它的父表 ✓）。

## 二、武器蓝图的来源（重大发现）

`FPBWeaponDefinitionRow` 的完整结构（来自 SDK，0x210 字节）：

| 偏移 | 字段 | 类型 |
|---|---|---|
| 0x0008 | Description | FPBWeaponDescription (0xB8) |
| 0x00C0 | CustomScope | FPBWeaponCustomScope (0xF0) |
| 0x01B0 | PropertyConfigID | FName |
| 0x01B8 | Quota | int32 |
| **0x01C0** | **WeaponClass** | **TSoftClassPtr<UClass>** ← 武器蓝图类 |
| **0x01E8** | **DefaultConfig** | **TSoftObjectPtr<UPBWeaponDefaultConfig>** |

**结论**：每行武器定义**直接指向自己的武器蓝图类**。
复制 `GSW-AR` 行创建的 `NOVA-01` 会**连同 WeaponClass 一起复制**（指向 GSW-AR 的蓝图）。
→ 新武器**不需要新蓝图**，复用现有蓝图即可。

### 但 AssetManager 也配置了武器类扫描（`DefaultGame.ini`）

```ini
+PrimaryAssetTypesToScan=(PrimaryAssetType="WeaponClass",
    AssetBaseClass=/Script/ProjectBoundary.PBWeapon,
    bHasBlueprintClasses=True,
    Directories=((Path="/Game/Blueprints/WEAP"),(Path="/Game/Weapons")),
    Rules=(Priority=3, ChunkId=2, bApplyRecursively=True))
```

这条配置的作用是 **cook 时的 chunk 分配**（ChunkId=2）和资产加载，
**不是**图鉴列表的来源（图鉴来自 `DT_CharacterDefinition.WeaponScope`，已由 `InitWeaponList` 字节码证实）。

## 三、"合法武器"判定链（完整）

```
玩家进入图鉴
  ↓
InitWeaponList: GetDataTableRowFromName(DT_CharacterDefinition, CharacterID)
  ↓
CustomScope.WeaponScope  ← 该角色能用的武器 ID 数组
  ↓  逐个 WeaponID
GetDataTableRowFromName(DT_WeaponDefinitionRedirection, <角色>_<WeaponID>)
  ↓  → WeaponDefinitionID
GetItemDescription(WeaponID)     ← 查 DT_ItemType / DT_RawItemType
  ↓  → FPBItemDescription（值类型，查不到返回空结构）
Create(ProfileWeaponButtonWidget) → AddChild
  ↓  玩家选择该武器
GetDataTableRowFromName(DT_WeaponDefinition, WeaponID)
  ↓
WeaponClass (TSoftClassPtr) → 加载武器蓝图
DefaultConfig (TSoftObjectPtr) → 加载默认配置资产
PropertyConfigID → DT_WeaponConfigDefinition 行 → 数值
```

## 四、结论：NOVA-01 不显示的最可能原因

| 环节 | 状态 |
|---|---|
| `DT_CharacterDefinition.WeaponScope` 有 NOVA-01 | ✅ 已加 |
| `DT_WeaponDefinitionRedirection` 有 `<角色>_NOVA-01` | ✅ 已加 |
| `DT_WeaponDefinition` 有 NOVA-01 行（含 WeaponClass）| ✅ 已加 |
| `DT_WeaponConfigDefinition` 有 5001001 | ✅ 复用 |
| **`DT_RawItemType` 有 NOVA-01** | ❌ **从未加** |
| **`DT_ItemType` 有 NOVA-01** | ❌ **从未加** |

`GetItemDescription("NOVA-01")` 查 `DT_ItemType` / `DT_RawItemType` 查不到
→ 返回默认构造的空 `FPBItemDescription`
→ 按钮的 `DisplayName` / 图标为空
→ **按钮可能出现但是空白的**，用户在密集列表里看不出来

## 五、未完成

- [ ] 反编译 `GetItemDescription` 本体确认它查哪张表、查不到返回什么
      （符号表地址 0x1BD5980 对应的反编译文件不存在，thunk 0x17D7220 反编译出来是 FName 相关，符号映射不准）
- [ ] 确认空白按钮假设（需要用户看游戏截图）
- [ ] `FPBWeaponCustomScope` 的用途（0xF0 字节，配件映射？）
