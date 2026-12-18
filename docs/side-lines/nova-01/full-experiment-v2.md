# 完整实验：NOVA-01 全链路补齐（2026-12-14 18:39）

## 改动汇总（对比历史所有尝试）

| # | 表/位置 | 本次 | 历史状态 |
|---|---|---|---|
| 1 | DT_WeaponDefinition_Release | 加 NOVA-01 行（复制 GSW-AR）| 已有 |
| 2 | DT_WeaponConfigDefinition | 复用 5001001（PropertyConfigID）| 已有 |
| 3 | **DT_RawItemType** | **加 NOVA-01 行（439 行）** | ❌ **首次** |
| 4 | DT_ItemType | 未加（已有 GSW-AR 的详细 ID）| 未加 |
| 5 | DT_WeaponDefinitionRedirection | 6 角色各一条（834 行）| 已有 |
| 6 | DT_CharacterDefinition_EarlyAccess | 6 角色 WeaponScope +1 | 已有 |
| 7 | StringTable Weapon | ITEM_WEAPON_NOVA-01.NAME | 已有 |
| 8 | meta 服务器 DT_WeaponDefinition.json | 48 把含 NOVA-01 | 已有 |
| 9 | meta 服务器 Unlocks 表 | NOVA-01 1 条 | 已有 |

## 部署

- pak：`pakchunk1000-WindowsClient.pak`（384,290 字节，10 文件 = 5 表 × uasset/uexp）
- 签名：PASS
- 未包含 AssetRegistry.bin（改行不需要，带上可能覆盖游戏 2.3 万条注册表）

## 这次 A-F 阶段结论摘要

| 阶段 | 文档 | 核心结论 |
|---|---|---|
| C | docs/side-lines/early-stages/stage-c-sdk-types.md | SDK 全量转 UE 类型（161枚举/498结构体/745类），DataTable 120/120 可加载 |
| E | docs/side-lines/early-stages/stage-e-assetregistry.md | 改行不需要 registry；新增资产要靠 cook 自动生成的 registry |
| D | docs/side-lines/early-stages/stage-d-item-system.md | 加武器需 6 处登记，DT_RawItemType/DT_ItemType 是历史空白 |
| B | docs/side-lines/early-stages/stage-b-kismet.md | 手工提取字节码不可靠（55%），UB 类资产无法在编辑器加载 |
| A | docs/side-lines/early-stages/stage-a-native.md | ini 配置解密（40+ 表路径）；WeaponClass 挂在武器定义行上 |
| F | docs/side-lines/early-stages/stage-f-metaserver.md | QueryAssets 全量下发；解锁按行序算击杀阈值；装备校验 Unlocks |

## 待验证

启动客户端（先起 meta 服务器），进图鉴看 `NOVA-01` 是否出现。

关键观察点：
1. 有没有 NOVA-01 条目
2. 名字是 NOVA-01 还是显示的 GSW-AR（因为复制了 GSW-AR 的 RowStruct 描述）
3. 能不能装备
