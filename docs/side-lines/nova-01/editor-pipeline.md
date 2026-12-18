# 《边境》编辑器路线（UE4.27）—— 完整流程与发现

> 这份文档替代之前的二进制硬改路线。核心结论：**cook 链路已验证通过，改资产走编辑器最稳。**

## 一、环境（已就绪）

| 项 | 路径 |
|---|---|
| UE4.27.2 | `%UE427_ROOT%`（默认 `%ProgramFiles%\Epic Games\UE_4.27`）|
| 工程 | `ue/`（仓库内；`.uproject` / `Source` 都在这里）|
| 模块 | `Source/ProjectBoundary`（含 PBTypes.h + PBNewWeaponCommandlet）|
| 编译 | `Engine\Build\BatchFiles\Build.bat ProjectBoundaryEditor Win64 Development <uproject>` |
| cook | `UE4Editor-Cmd.exe <uproject> -run=cook -targetplatform=WindowsNoEditor -cookall -unversioned` |

### 踩过的两个坑（已修）
1. 工程放在 Desktop 下会被判定"网络位置"→ 编译报 `FileLoadException`。**必须放本地短路径**
2. UE4.27 强制要求 .NET Framework SDK → 注册表 `HKLM\SOFTWARE\Microsoft\Microsoft SDKs\NETFXSDK\4.6.2` 需存在 `KitsInstallationFolder`

### 加载 cooked 资产的开关（必须）
`Config/DefaultEngine.ini`：
```ini
[ConsoleVariables]
cook.AllowCookedDataInEditorBuilds=1
s.AllowUnversionedContentInEditor=1
s.EnforcePackageCompatibleVersionCheck=0
```

## 二、cook 还原度验证（关键）

未修改的资产经 cook 后与游戏原版**逐字节一致**：

| 资产 | 结果 |
|---|---|
| DT_WeaponDefinition_Release.uasset / .uexp | ✅ SHA256 完全相同 |
| Weapon.uasset | ✅ 完全相同 |

说明 `PBTypes.h` 里的 USTRUCT 定义精确匹配游戏的 `FPBWeaponDefinitionRow`。

## 三、重要发现：图鉴列表的真正来源

反汇编 `UMG_ProfilePageBase::InitWeaponList`（2,026 字节字节码）得到逻辑：

```
GetDataTableRowFromName(DT_CharacterDefinition, CharacterID)
  → CustomScope.WeaponScope          ← ★ 武器 ID 数组
  → 循环 Array_Length / Array_Get → WeaponID
  → GetDataTableRowFromName(DT_WeaponDefinitionRedirection) → WeaponDefinitionID
  → GetItemDescription → DisplayName → 创建按钮
```

**结论：某个角色在图鉴里能看到哪些枪，由 `DT_CharacterDefinition` 里该角色的 `CustomScope.WeaponScope` 数组决定。**

实测 WeaponScope 长度：PEACE 11 / PROBE 8 / SNIPER 9 / FORT 8 / SPIKE 9 / FIXER 10
—— 这就是图鉴数量（19）远少于武器表（22/23）的原因。

### 复合表陷阱（踩了两次）
| 表 | 实际读的 | 不要改 |
|---|---|---|
| 武器定义 | `DT_WeaponDefinition_Release`（22 行父表）| `DT_WeaponDefinition`（复合表，46 行）|
| 角色定义 | `DT_CharacterDefinition_EarlyAccess`（6 行父表）| `DT_CharacterDefinition`（复合表，编辑器里 0 行）|

## 四、自动化命令行

`PBNewWeaponCommandlet`（`-run=PBNewWeapon`）一次完成：

1. `DT_WeaponDefinition_Release` + 新行（22 → 23）：`NOVA-01`，复制自 `GSW-AR`，Quota=9
2. 字符串表新增 `ITEM_WEAPON_NOVA-01.NAME = NOVA-01`（+ DESCRIPTION）
3. `DT_WeaponDefinitionRedirection` + 6 行（828 → 834）：`<ROLE>_NOVA-01 → NOVA-01`
4. `DT_CharacterDefinition_EarlyAccess` 的 6 个角色 `WeaponScope` 各 +1

**安全护栏**：DataTable 行数为 0 时拒绝保存（曾因复合表 0 行把角色表写坏过）。

日志实测：
```
PEACE  WeaponScope 11 -> 12
PROBE  WeaponScope  8 ->  9
SNIPER WeaponScope  9 -> 10
FORT   WeaponScope  8 ->  9
SPIKE  WeaponScope  9 -> 10
FIXER  WeaponScope 10 -> 11
character rows modified = 6
=== done ST=1 DT=1 REDIR=1 CHAR=1 ===
```

## 五、当前状态（2026-12-14 12:41）

- `work/mod_weapon_final.pak`（171,469 字节，8 文件）已签名并部署为
  `pakchunk1000-WindowsClient.{pak,sig}`
- cooked 验证：武器表 23 行含 NOVA-01、角色表 6 行、两张表的**名字表都含 NOVA-01**
- **游戏未启动**，待验证

## 六、待验证

启动客户端（`-LogicServerURL=http://127.0.0.1:8000`，需先起 meta 服务器），
进图鉴确认 `NOVA-01` 是否出现、是否可选。

若仍不出现，下一层排查方向：
1. `WeaponScope` 里的 ID 是否还需在 `DT_ItemType` / `DT_RawItemType` 登记
2. 是否还有别的门控（如 slot 兼容性、解锁状态）
3. `UMG_ProfileWeaponButtonWidget` 的构造逻辑
