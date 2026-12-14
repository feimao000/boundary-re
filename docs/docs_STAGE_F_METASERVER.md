# 阶段 F：meta 服务器门控（2026-12-14）

## 一、服务器结构

`BoundaryMetaServer`（Node.js，index.js 1,835 行 + boundary-progress.js 583 行）

**关键资产**：`game/definitions/` 下有**全部数据表的 JSON 明文副本**：
| 文件 | 大小 |
|---|---|
| DT_WeaponDefinition.json | 167.7 KB |
| DT_WeaponConfigDefinition.json | 1,132.8 KB |
| DT_ItemType.json | 3,979 KB |
| DT_RawItemType.json | 196.4 KB |
| DT_CharacterDefinition.json | 178.6 KB |

服务器就是从这些 JSON 读取武器/配件列表下发给客户端。

## 二、三处门控的实测结论

### ① QueryAssets（资产清单）—— 无条件限制

```js
for (const id of WEAPON_IDS) {
    ResponseObj.ItemDatas.push({ ItemId: id, Unknown1: 1, Unknown2: 1, Unknown3: 1 });
}
```
`WEAPON_IDS = loadRows('DT_WeaponDefinition.json')` —— **把所有行无条件全量下发**。
日志实证：`[ASSETS] returning 305 items (48 weapons + 257 parts)`

**结论**：这里不校验解锁、不校验等级。加武器只要 JSON 里有行即可。

### ② 解锁（Unlocks）—— 按击杀数自动补

```js
function requiredKills(index) { return Math.max(0, (index - 2) * 2); }

function reconcileUnlocks(steamId64) {
  for (const w of getWeaponList()) {
    if (already.has(w.id)) continue;
    if (kills >= w.requiredKills) INSERT INTO Unlocks ...
  }
}
```
- 阈值**按武器在 JSON 里的行序**计算：前 3 把免费，第 N 把需要 (N-3)×2 击杀
- 每次查询前自动补解锁记录

**结论**：新武器在 JSON 末尾会被算出很高的阈值（第 47 把 = 88 击杀）。
手动往 `Unlocks` 表插入记录可绕过。

### ③ 装备（setRoleLoadout）—— 校验解锁

```js
if (weaponId && weaponId !== 'None') {
    const unlocked = getUnlockedWeaponIds(sid);
    if (!unlocked.includes(weaponId)) → 拒绝
}
```
槽位固定 6 个：
`PrimaryWeapon / SecondaryWeapon / MeleeWeapon / LeftPylon / RightPylon / MobilityModule`

**结论**：要在游戏里装备新武器，必须有 Unlocks 记录。

## 三、playlists

`QueryPlaylists` 返回空（`Buffer.alloc(0)`），没有配置任何播放列表门控。

## 四、F 阶段总结：加武器需要动 meta 服务器吗？

| 门控 | 是否影响"图鉴显示" | 是否影响"能装备" | 加武器需要做什么 |
|---|---|---|---|
| QueryAssets 清单 | ❌ 不影响 | ❌ | 无（自动含新行）|
| 解锁 Unlocks | ❌ 不影响 | ✅ 影响 | 插一条 Unlocks 记录，或让击杀数足够 |
| loadout 槽位 | ❌ 不影响 | ✅ 影响 | 武器要放对槽位 |
| playlists | ❌ | ❌ | 无 |

**关键判断**：**图鉴显示与 meta 服务器无关**。
图鉴只由 `DT_CharacterDefinition.WeaponScope` 决定（客户端读表）。

## 五、服务器侧最容易的验证手段

服务器全部数据是 **JSON + SQLite 明文**，可以直接改：
- 武器清单：`game/definitions/DT_WeaponDefinition.json`（加一行）
- 解锁：`boundary-progress.db` 的 `Unlocks` 表（插记录）
- 装备：`RoleLoadouts` 表（直接写 loadout）

这比改 pak 容易得多，适合做对照实验。
