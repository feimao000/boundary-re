# NOVA-01 新增武器 —— 交付说明

日期：2026-12-14

## 结果

- NOVA-01 数据层已经加入（DT / StringTable / ini），能在图鉴和干员选枪列表里显示并可选中。
- “未解锁”锁定的根因是客户端 native 的 `HasItem` 检查（`bIsLocked = !HasItem(ItemId)`），
  新武器不在客户端内存中的默认 `OwnedItems` 清单里；该清单来源未知，改表/改存档均无效。
- 最终采用**exe 补丁**方案（用户确认）：把 `PBArmoryManager::HasItem` 入口改成永远返回 true。

## 改了什么

### 1. 游戏 exe（已补丁）

文件：`C:\Users\33735\Desktop\边境项目\boundary-game\ProjectBoundary\Binaries\Win64\ProjectBoundarySteam-Win64-Shipping.exe`

- 偏移 `0x16CD3A0` 处 5 字节：原 `48 89 5c 24 08` → 补丁 `b0 01 c3`（`mov al,1; ret`）
- 原版备份：
  - `work\exe_backup_shipping_original.exe`
  - exe 同目录 `ProjectBoundarySteam-Win64-Shipping.exe.orig`
- 复现/恢复脚本：`tools\patch_unlock_hasitem.py`（幂等；校验入口字节；首次运行会另外存一份 `.orig`）

副作用：所有“未解锁”物品（皮肤/涂装等）也会被判定为已解锁。

### 2. 武器数据 pak（pakchunk1000）

`work\mod_weapon_t9.pak` + `.sig`，已部署到
`boundary-game\ProjectBoundary\Content\Paks\pakchunk1000-WindowsClient.pak`(+`.sig`)。

改动（`Source\ProjectBoundary\PBNewWeaponCommandlet.cpp`，运行命令 `-run=PBNewWeapon`）：
- StringTable `.../Localization/Item/Weapon/Weapon`：`ITEM_WEAPON_NOVA-01.NAME/.DESCRIPTION`
- `DT_WeaponDefinition_Release`：NOVA-01 行（复制 GSW-AR，改 FText key 与 Quota）
- `DT_WeaponDefinitionRedirection`：6 角色 `<ROLE>_NOVA-01 → NOVA-01`
- `DT_ItemType`：裸 `NOVA-01` + 6 角色 `<ROLE>_NOVA-01`
- `DT_RawItemType`：裸 `NOVA-01` 行，RedirectionItemArray = 6 个 `<ROLE>_NOVA-01`
- `DT_CharacterDefinition_EarlyAccess` / `DT_CharacterDefinition`：6 角色 `CustomScope.WeaponScope` 加 `<ROLE>_NOVA-01`
- `DT_WeaponPartSlotPaintingScope`：NOVA-01 行
- `DT_Progression_Weapon`：NOVA-01 的 KILL 行（复制 GSW-AR）
- `DT_ProgressionItem`：`PEACE_NOVA-01` 行；**以及一个实验性改动** `PEACE_GSW-AR` 的 ProgressionID 改成 `PEACE_Level99`
- `DefaultEngine.ini`：`DefaultWeaponDefinitionTableIDScope` 加 NOVA-01

> 说明：`DT_ProgressionItem` 的两处改动是当初的排查实验（结论：这张表不控制锁定），
> 不影响解锁结果（锁定由 exe 补丁解决）。保留着没回滚。

## 启动方式

1. 启动 meta 服务器：在 `boundary-game\BoundaryMetaServer` 下 `nodejs\node.exe index.js`
2. 启动游戏：`binaries\Win64\ProjectBoundarySteam-Win64-Shipping.exe -LogicServerURL=http://127.0.0.1:8000`

## 回滚

- exe：把 `.orig` 备份覆盖回去，或运行 `python tools\patch_unlock_hasitem.py` 脚本前先手动拷贝原版。
- 数据：删掉 `pakchunk1000-WindowsClient.pak` / `.sig`（还原成只有原版 pak）。

## 已验证 / 未验证

已验证（用户实机）：
- 补丁后 NOVA-01 在干员界面不再是“未解锁”，可以选中。

未验证：
- 装备到主手后进入对局是否实际能生成/使用（用户当时没测，需要后面确认）。
