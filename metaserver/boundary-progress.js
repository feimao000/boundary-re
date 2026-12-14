// ══════════════════════════════════════════════════════════════
//  boundary-progress.js — 战绩 / 解锁 数据层
//  独立于 MatchServer 的数据库，由 Metaserver 和 CMD 控制台共用
// ══════════════════════════════════════════════════════════════
const path = require('path');
const fs = require('fs');
const { DatabaseSync } = require('node:sqlite');

const DB_PATH = process.env.PR_PROGRESS_DB || path.join(__dirname, 'boundary-progress.db');

// ══════════════════════════════════════════════════════════════
//  中文映射（游戏数据里全是英文，这里补齐显示名）
// ══════════════════════════════════════════════════════════════

// 角色代号 -> 中文
const ROLE_ZH = {
  PEACE: '奥兰',       PROBE: '探针',      SNIPER: '利维',
  FORT: '堡垒',        SPIKE: '尖刺',      FIXER: '医生',
  SPIDER: '蜘蛛',      BILL: '斯卡拉姆',
  'SPIDER_HC': '蜘蛛·硬核', 'RECON-HC': '侦察·硬核',
  'ASSAULT-HC': '突击·硬核', 'SUPPORT-HC': '支援·硬核'
};

// 武器类型 -> 中文
const WEAPON_TYPE_ZH = {
  AR: '突击步枪', DMR: '精确射手步枪', HG: '手枪', SMG: '冲锋枪',
  SG: '霰弹枪', MG: '轻机枪', SR: '狙击步枪', PSR: '精确狙击枪',
  AMR: '反器材步枪', FOP: '未来手枪', PCC: '冲锋枪',
  CDP: '手枪', CARKIT: '工具枪', IDW: '手枪', AKM: '突击步枪',
  RPK: '轻机枪', MOSIN: '狙击步枪', SVD: '精确射手步枪',
  APS: '手枪', SAIGA12: '霰弹枪', TP82: '活动武器'
};

// 配件名关键字 -> 中文（按包含匹配）
const PART_ZH = [
  ['ORIGINAL', '原装'],
  ['COMPENSATOR', '补偿器'],
  ['SUPPRESSOR', '消音器'],
  ['FLASHHIDER', '消焰器'],
  ['BRAKE', '枪口制退器'],
  ['CHOKE', '收束器'],
  ['DUCKBILL', '鸭嘴口'],
  ['CARBINE', '卡宾'],
  ['SHORT', '短'],
  ['LONG', '长'],
  ['HEAVY', '重型'],
  ['LIGHT', '轻型'],
  ['STD', '标准'],
  ['TAC', '战术'],
  ['EXT', '扩容'],
  ['DRUM', '弹鼓'],
  ['FAST', '快速'],
  ['FULLAUTO', '全自动'],
  ['SEMI', '半自动'],
  ['MANUAL', '手动'],
  ['REDDOT', '红点瞄具'],
  ['HOLO', '全息瞄具'],
  ['REFLEX', '反射瞄具'],
  ['ACOG', 'ACOG 瞄具'],
  ['IRON', '机械瞄具'],
  ['SCOPE', '瞄准镜'],
  ['SLUG', '独头弹'],
  ['BUCK', '霰弹'],
  ['EXPSLUG', '爆炸弹'],
  ['NITE', '夜视'],
  ['SUIT', '外观'],
  ['NULL', '无']
];

function partZh(en) {
  if (!en) return '';
  const up = String(en).toUpperCase();
  for (const [k, v] of PART_ZH) {
    if (up.indexOf(k) >= 0) return v;
  }
  return '';
}

function roleZh(roleId) {
  return ROLE_ZH[roleId] || roleId;
}

function weaponTypeZh(subType) {
  if (!subType) return '';
  const key = String(subType).replace('EPBWeaponSubType::', '').toUpperCase();
  return WEAPON_TYPE_ZH[key] || key;
}
const WEAPON_DEF = path.join(__dirname, 'game', 'definitions', 'DT_WeaponDefinition.json');
const CHARACTER_DEF = path.join(__dirname, 'game', 'definitions', 'DT_CharacterDefinition.json');
const PART_DEF = path.join(__dirname, 'game', 'definitions', 'DT_WeaponPartDefinition.json');
const CONFIG_DEF = path.join(__dirname, 'game', 'definitions', 'DT_WeaponConfigDefinition.json');

// ── 武器的可换槽位 ──
// SlotId 与游戏 UpdateWeaponArchiveV2 里的 Parts[i].SlotId 一一对应（已用真实抓包验证）
// 每个槽位对应武器定义里 CustomScope 的一个 key
const WEAPON_SLOTS = [
  { id: 1,  key: 'MuzzleScope',           label: '枪口' },
  { id: 2,  key: 'BarrelScope',           label: '枪管' },
  { id: 3,  key: 'HandGuardScope',        label: '护木' },
  { id: 4,  key: 'ReceiverUpperScope',    label: '枪机' },
  { id: 5,  key: 'GripScope',             label: '握把' },
  { id: 6,  key: 'SightOpticalScope',     label: '光学瞄具' },
  { id: 7,  key: 'PointerScope',          label: '激光指示' },
  { id: 8,  key: 'SightIronScope',        label: '机械瞄具' },
  { id: 9,  key: 'AmmoStorageDeviceScope',label: '弹匣' },
  { id: 10, key: 'StockScope',            label: '枪托' }
];

// 兼容旧接口
const SLOT_PREFIX = { 1:'MZL', 2:'BRL', 3:'HGD', 4:'FRM', 5:'GRP', 6:'SGT', 7:'PTR', 8:'SIR', 9:'MAG', 10:'STK' };
const SLOT_LABEL = {};
for (const s of WEAPON_SLOTS) SLOT_LABEL[s.id] = s.label;

let db = null;

function getDb() {
  if (db) return db;
  db = new DatabaseSync(DB_PATH);
  db.exec(`
    CREATE TABLE IF NOT EXISTS PlayerStats (
      SteamId64     TEXT PRIMARY KEY,
      DisplayName   TEXT,
      TotalKills    INTEGER DEFAULT 0,
      TotalDeaths   INTEGER DEFAULT 0,
      MatchesPlayed INTEGER DEFAULT 0,
      MatchesWon    INTEGER DEFAULT 0,
      TotalScore    INTEGER DEFAULT 0,
      FirstSeenAt   INTEGER,
      LastPlayedAt  INTEGER
    );
    CREATE TABLE IF NOT EXISTS MatchRecords (
      MatchId     TEXT PRIMARY KEY,
      SteamId64   TEXT,
      DisplayName TEXT,
      Map         TEXT,
      Mode        TEXT,
      StartedAt   INTEGER,
      EndedAt     INTEGER,
      DurationSec INTEGER,
      Kills       INTEGER DEFAULT 0,
      Deaths      INTEGER DEFAULT 0,
      Score       INTEGER DEFAULT 0,
      Result      TEXT
    );
    CREATE TABLE IF NOT EXISTS Unlocks (
      SteamId64  TEXT,
      WeaponId   TEXT,
      UnlockedAt INTEGER,
      PRIMARY KEY (SteamId64, WeaponId)
    );
    CREATE TABLE IF NOT EXISTS Loadouts (
      SteamId64      TEXT PRIMARY KEY,
      PrimaryWeapon  TEXT DEFAULT 'None',
      SecondaryWeapon TEXT DEFAULT 'None',
      MeleeWeapon    TEXT DEFAULT 'None',
      LeftPylon      TEXT DEFAULT 'None',
      RightPylon     TEXT DEFAULT 'None',
      MobilityModule TEXT DEFAULT 'None',
      UpdatedAt      INTEGER
    );
    -- 改枪配置：每个玩家的每把武器、每个槽位装了什么配件
    CREATE TABLE IF NOT EXISTS WeaponArchives (
      SteamId64  TEXT,
      WeaponId   TEXT,
      SlotId     INTEGER,
      PartId     TEXT,
      OriginKind TEXT,
      OriginPart TEXT,
      UpdatedAt  INTEGER,
      PRIMARY KEY (SteamId64, WeaponId, SlotId)
    );
    -- 改枪原始 blob：客户端上传的 WeaponArchive 子消息原始字节。
    -- 回放 GetPlayerArchiveV2 时原样塞进 WeaponConfig(field 9)，保真度最高。
    CREATE TABLE IF NOT EXISTS WeaponArchiveBlobs (
      SteamId64 TEXT,
      RoleId    TEXT,
      WeaponId  TEXT,
      Blob      BLOB,
      UpdatedAt INTEGER,
      PRIMARY KEY (SteamId64, RoleId, WeaponId)
    );
    -- 按角色的装备（GetPlayerArchiveV2 的 PlayerRoleData 每项对应一个角色）
    CREATE TABLE IF NOT EXISTS RoleLoadouts (
      SteamId64      TEXT,
      RoleId         TEXT,
      PrimaryWeapon  TEXT DEFAULT 'None',
      SecondaryWeapon TEXT DEFAULT 'None',
      MeleeWeapon    TEXT DEFAULT 'None',
      LeftPylon      TEXT DEFAULT 'None',
      RightPylon     TEXT DEFAULT 'None',
      MobilityModule TEXT DEFAULT 'None',
      UpdatedAt      INTEGER,
      PRIMARY KEY (SteamId64, RoleId)
    );
    CREATE INDEX IF NOT EXISTS idx_matches_player ON MatchRecords(SteamId64);
  `);
  return db;
}

// ── 武器清单（从游戏定义读，缓存）──
let weaponCache = null;
function getWeaponList() {
  if (weaponCache) return weaponCache;
  try {
    const j = JSON.parse(fs.readFileSync(WEAPON_DEF, 'utf8'));
    const rows = j[0]['Rows'];
    weaponCache = Object.keys(rows).map((id, idx) => {
      const r = rows[id];
      let name = id;
      try { name = r.Description.DisplayName.SourceString || id; } catch (e) {}
      let subtype = '';
      try { subtype = (r.Description.SubType || '').replace('EPBWeaponSubType::', ''); } catch (e) {}
      return { id, name, subtype, index: idx, requiredKills: requiredKills(idx) };
    });
  } catch (e) {
    weaponCache = [];
  }
  return weaponCache;
}

// 前 3 把免费，之后每把 +2 杀（第 46 把需要 86 杀）
function requiredKills(index) {
  return Math.max(0, (index - 2) * 2);
}

// ── 战绩读写 ──
function getStats(steamId64) {
  const d = getDb();
  let row = d.prepare('SELECT * FROM PlayerStats WHERE SteamId64 = ?').get(String(steamId64));
  const now = Date.now();
  if (!row) {
    d.prepare('INSERT INTO PlayerStats (SteamId64, DisplayName, FirstSeenAt, LastPlayedAt) VALUES (?, ?, ?, ?)')
      .run(String(steamId64), '', now, now);
    row = d.prepare('SELECT * FROM PlayerStats WHERE SteamId64 = ?').get(String(steamId64));
  }
  return row;
}

/**
 * 记录一局战绩（对局结束时调用）
 * @param {string} steamId64
 * @param {object} data { displayName, map, mode, startedAt, endedAt, kills, deaths, score, result }
 */
function recordMatch(steamId64, data) {
  const d = getDb();
  const sid = String(steamId64);
  const now = Date.now();

  getStats(sid); // 确保存在

  const kills = Number(data.kills) || 0;
  const deaths = Number(data.deaths) || 0;
  const score = Number(data.score) || 0;
  const startedAt = Number(data.startedAt) || now;
  const endedAt = Number(data.endedAt) || now;
  const duration = Math.max(0, Math.round((endedAt - startedAt) / 1000));
  const result = data.result || 'unknown';

  const matchId = sid + '-' + endedAt;

  d.prepare(`INSERT OR REPLACE INTO MatchRecords
    (MatchId, SteamId64, DisplayName, Map, Mode, StartedAt, EndedAt, DurationSec, Kills, Deaths, Score, Result)
    VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)`)
    .run(matchId, sid, data.displayName || '', data.map || 'Warehouse', data.mode || 'PVE',
         startedAt, endedAt, duration, kills, deaths, score, result);

  d.prepare(`UPDATE PlayerStats SET
      DisplayName   = COALESCE(NULLIF(?, ''), DisplayName),
      TotalKills    = TotalKills + ?,
      TotalDeaths   = TotalDeaths + ?,
      TotalScore    = TotalScore + ?,
      MatchesPlayed = MatchesPlayed + 1,
      MatchesWon    = MatchesWon + ?,
      LastPlayedAt  = ?
    WHERE SteamId64 = ?`)
    .run(data.displayName || '', kills, deaths, score,
         (result === 'win' ? 1 : 0), endedAt, sid);

  // 自动解锁新武器
  const newlyUnlocked = reconcileUnlocks(sid);

  return { matchId, duration, newlyUnlocked };
}

// ── 解锁 ──
/**
 * 根据当前杀敌数，把达到门槛的武器写入 Unlocks 表
 * @returns {Array} 本次新解锁的武器列表
 */
function reconcileUnlocks(steamId64) {
  const d = getDb();
  const sid = String(steamId64);
  const stats = getStats(sid);
  const kills = stats.TotalKills || 0;
  const weapons = getWeaponList();
  const already = new Set(d.prepare('SELECT WeaponId FROM Unlocks WHERE SteamId64 = ?').all(sid).map(r => r.WeaponId));
  const newly = [];
  const now = Date.now();

  for (const w of weapons) {
    if (already.has(w.id)) continue;
    if (kills >= w.requiredKills) {
      d.prepare('INSERT OR IGNORE INTO Unlocks (SteamId64, WeaponId, UnlockedAt) VALUES (?, ?, ?)').run(sid, w.id, now);
      newly.push(w);
    }
  }
  return newly;
}

/**
 * 全部武器 + 当前玩家的解锁状态（给 CMD 显示用）
 */
function getWeaponProgress(steamId64) {
  const d = getDb();
  const sid = String(steamId64);
  const stats = getStats(sid);
  const kills = stats.TotalKills || 0;
  reconcileUnlocks(sid);
  const unlocked = new Set(d.prepare('SELECT WeaponId FROM Unlocks WHERE SteamId64 = ?').all(sid).map(r => r.WeaponId));

  return getWeaponList().map(w => ({
    ...w,
    unlocked: unlocked.has(w.id),
    progressText: unlocked.has(w.id) ? '已解锁' : `${kills}/${w.requiredKills} 杀`
  }));
}

/**
 * 已解锁的武器 ID 列表（给 QueryAssets 用）
 */
function getUnlockedWeaponIds(steamId64) {
  const d = getDb();
  const sid = String(steamId64);
  reconcileUnlocks(sid);
  return d.prepare('SELECT WeaponId FROM Unlocks WHERE SteamId64 = ?').all(sid).map(r => r.WeaponId);
}

/**
 * 最近对局记录
 */
function getRecentMatches(steamId64, limit = 10) {
  const d = getDb();
  return d.prepare('SELECT * FROM MatchRecords WHERE SteamId64 = ? ORDER BY EndedAt DESC LIMIT ?').all(String(steamId64), limit);
}

// ── 装备选择（loadout）──
const LOADOUT_SLOTS = ['PrimaryWeapon', 'SecondaryWeapon', 'MeleeWeapon', 'LeftPylon', 'RightPylon', 'MobilityModule'];

function getLoadout(steamId64) {
  const d = getDb();
  const sid = String(steamId64);
  let row = d.prepare('SELECT * FROM Loadouts WHERE SteamId64 = ?').get(sid);
  if (!row) {
    // 默认：主武器用第一把已解锁的，其余空着
    const unlocked = getUnlockedWeaponIds(sid);
    const primary = unlocked.length > 0 ? unlocked[0] : 'None';
    d.prepare(`INSERT INTO Loadouts
        (SteamId64, PrimaryWeapon, SecondaryWeapon, MeleeWeapon, LeftPylon, RightPylon, MobilityModule, UpdatedAt)
        VALUES (?, ?, 'None', 'None', 'None', 'None', 'None', ?)`)
      .run(sid, primary, Date.now());
    row = d.prepare('SELECT * FROM Loadouts WHERE SteamId64 = ?').get(sid);
  }
  return row;
}

function setLoadout(steamId64, slot, weaponId) {
  if (!LOADOUT_SLOTS.includes(slot)) {
    throw new Error('非法槽位: ' + slot);
  }
  const d = getDb();
  const sid = String(steamId64);
  getLoadout(sid); // 确保行存在

  if (weaponId && weaponId !== 'None') {
    const unlocked = getUnlockedWeaponIds(sid);
    if (!unlocked.includes(weaponId)) {
      throw new Error('武器未解锁: ' + weaponId);
    }
  }
  d.prepare(`UPDATE Loadouts SET ${slot} = ?, UpdatedAt = ? WHERE SteamId64 = ?`)
    .run(weaponId || 'None', Date.now(), sid);
  return getLoadout(sid);
}

// ══════════════════════════════════════════════════════════════
//  角色 / 配件 / 改枪
// ══════════════════════════════════════════════════════════════

// ── 武器定义（含每把枪真实可用的配件表 CustomScope）──
let weaponDefCache = null;
function getWeaponDefs() {
  if (weaponDefCache) return weaponDefCache;
  try {
    const j = JSON.parse(fs.readFileSync(WEAPON_DEF, 'utf8'));
    weaponDefCache = j[0]['Rows'];
  } catch (e) {
    weaponDefCache = {};
  }
  return weaponDefCache;
}

// 武器配置缓存（后坐力/弹匣/射速等数值）
let configCache = null;
function getConfigs() {
  if (configCache) return configCache;
  try {
    const j = JSON.parse(fs.readFileSync(CONFIG_DEF, 'utf8'));
    configCache = j[0]['Rows'];
  } catch (e) {
    console.log('[CONFIG] load failed: ' + e.message);
    configCache = {};
  }
  return configCache;
}

/**
 * 武器的关键数值（用于 Web 界面展示）
 * 数据源：DT_WeaponConfigDefinition，由武器的 PropertyConfigID 关联
 */
function getWeaponStats(weaponId) {
  const def = getWeaponDef(weaponId);
  if (!def) return null;
  const cfgId = def.PropertyConfigID;
  const cfg = getConfigs()[cfgId];
  if (!cfg) return null;

  // 射速：FireDuration 是射击间隔（秒），换算成发/分钟
  const fireDur = Number(cfg.FireDuration) || 0;
  const rpm = fireDur > 0 ? Math.round(60 / fireDur) : 0;

  return {
    rpm,                                    // 射速（发/分钟）
    recoil: Number(cfg.Recoil) || 0,        // 后坐力
    ammoPerClip: Number(cfg.AmmoPerClip) || 0,  // 弹匣容量
    maxAmmo: Number(cfg.MaxAmmo) || 0,      // 最大携弹
    initialClips: Number(cfg.InitialClips) || 0,
    fireMode: String(cfg.FireModeDisplayType || '').replace('EPBFireModeDisplayType::', ''),
    burstFireNum: Number(cfg.BurstFireNum) || 0,
    centerSpeed: Number(cfg.CenterSpeed) || 0,
    fireDuration: fireDur
  };
}

function getWeaponDef(weaponId) {
  return getWeaponDefs()[weaponId] || null;
}

// 角色数据里的装备 ID 带角色前缀（PEACE_GSW-AR），去掉它
function stripRolePrefix(id) {
  if (typeof id !== 'string') return id;
  const i = id.indexOf('_');
  return i >= 0 ? id.slice(i + 1) : id;
}

// 可选角色（过滤掉 AI_* 的 bot 角色），每个角色带自己的可用装备
let roleCache = null;
function getRoleList() {
  if (roleCache) return roleCache;
  try {
    const j = JSON.parse(fs.readFileSync(CHARACTER_DEF, 'utf8'));
    const rows = j[0]['Rows'];
    roleCache = Object.keys(rows)
      .filter(id => !id.startsWith('AI_'))
      .map(id => {
        const r = rows[id] || {};
        const scope = r.CustomScope || {};
        let name = id;
        try { name = r.Description.RoleName.SourceString || id; } catch (e) {}

        // 只保留武器定义里真正存在的（有些活动武器如 EVENT-TP82 不在表里）
        const weapons = (scope.WeaponScope || [])
          .map(stripRolePrefix)
          .filter(w => getWeaponDef(w));

        return {
          id,
          name,
          weapons,
          pods:     (scope.PodScope || []).map(stripRolePrefix),
          melee:    (scope.MeleeWeaponScope || []).map(stripRolePrefix),
          mobility: (scope.MobilityScope || []).map(stripRolePrefix)
        };
      });
  } catch (e) {
    roleCache = [];
  }
  return roleCache;
}

// 全部配件原型（仅用于统计）
let partCache = null;
function getPartList() {
  if (partCache) return partCache;
  try {
    const j = JSON.parse(fs.readFileSync(PART_DEF, 'utf8'));
    partCache = Object.keys(j[0]['Rows']);
  } catch (e) {
    partCache = [];
  }
  return partCache;
}

/**
 * 某把武器某个槽位真实可用的配件
 * 数据来源：武器定义里 CustomScope[槽位key]，每把枪各不相同
 * 例：GSW-AR 的 MuzzleScope 只有 4 个，GSW-PSR 只有 3 个
 * @returns {string[]} 完整配件 ID，如 ["GSW-AR_MZL-STD", ...]
 */
function getPartsForSlot(weaponId, slotId) {
  const slot = WEAPON_SLOTS.find(s => s.id === Number(slotId));
  if (!slot) return [];
  const def = getWeaponDef(weaponId);
  if (!def || !def.CustomScope) return [];
  const list = def.CustomScope[slot.key];
  if (!Array.isArray(list)) return [];
  return list.filter(x => typeof x === 'string' && x.length > 0 && !/^\d+$/.test(x));
}

// 某角色当前的装备
function getRoleLoadout(steamId64, roleId) {
  const d = getDb();
  const sid = String(steamId64);
  const rid = String(roleId).toUpperCase();
  let row = d.prepare('SELECT * FROM RoleLoadouts WHERE SteamId64 = ? AND RoleId = ?').get(sid, rid);
  if (!row) {
    d.prepare(`INSERT INTO RoleLoadouts
        (SteamId64, RoleId, PrimaryWeapon, SecondaryWeapon, MeleeWeapon, LeftPylon, RightPylon, MobilityModule, UpdatedAt)
        VALUES (?, ?, 'None', 'None', 'None', 'None', 'None', 'None', ?)`)
      .run(sid, rid, Date.now());
    row = d.prepare('SELECT * FROM RoleLoadouts WHERE SteamId64 = ? AND RoleId = ?').get(sid, rid);
  }
  return row;
}

const ROLE_SLOTS = ['PrimaryWeapon', 'SecondaryWeapon', 'MeleeWeapon', 'LeftPylon', 'RightPylon', 'MobilityModule'];

function setRoleLoadout(steamId64, roleId, slot, weaponId) {
  if (!ROLE_SLOTS.includes(slot)) throw new Error('非法槽位: ' + slot);
  const d = getDb();
  const sid = String(steamId64);
  getRoleLoadout(sid, roleId);

  if (weaponId && weaponId !== 'None') {
    const unlocked = getUnlockedWeaponIds(sid);
    if (!unlocked.includes(weaponId)) throw new Error('武器未解锁: ' + weaponId);
  }
  d.prepare(`UPDATE RoleLoadouts SET ${slot} = ?, UpdatedAt = ? WHERE SteamId64 = ? AND RoleId = ?`)
    .run(weaponId || 'None', Date.now(), sid, String(roleId));
  return getRoleLoadout(sid, roleId);
}

// 某把武器的改枪配置（SlotId -> PartId）
function getWeaponArchive(steamId64, weaponId) {
  const d = getDb();
  const rows = d.prepare('SELECT SlotId, PartId FROM WeaponArchives WHERE SteamId64 = ? AND WeaponId = ?')
    .all(String(steamId64), String(weaponId));
  const map = {};
  for (const r of rows) map[r.SlotId] = r.PartId || '';
  return map;
}

function setWeaponPart(steamId64, weaponId, slotId, partId) {
  const d = getDb();
  d.prepare(`INSERT OR REPLACE INTO WeaponArchives
      (SteamId64, WeaponId, SlotId, PartId, OriginKind, OriginPart, UpdatedAt)
      VALUES (?, ?, ?, ?, '', '', ?)`)
    .run(String(steamId64), String(weaponId), Number(slotId), String(partId || ''), Date.now());
  return getWeaponArchive(steamId64, weaponId);
}

module.exports = {
  getDb, getWeaponList, getStats, recordMatch, reconcileUnlocks,
  getWeaponProgress, getUnlockedWeaponIds, getRecentMatches, requiredKills,
  getLoadout, setLoadout, LOADOUT_SLOTS,
  getRoleList, getPartList, getPartsForSlot,
  getWeaponDef, getWeaponDefs, stripRolePrefix,
  getWeaponStats, getConfigs,
  roleZh, weaponTypeZh, partZh, ROLE_ZH, WEAPON_TYPE_ZH,
  getRoleLoadout, setRoleLoadout,
  getWeaponArchive, setWeaponPart,
  SLOT_PREFIX, SLOT_LABEL, WEAPON_SLOTS,
  DB_PATH
};
