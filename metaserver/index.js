const express = require('express');
const bodyParser = require('body-parser');
const path = require('path');
const progress = require('./boundary-progress.js');
const { frameReader } = require('./gate-stream.js');
const app = express();

// ══════════════════════════════════════════════════════════════
//  账号校验：直接读 MatchServer 的 SQLite 数据库
//  （不用改 .NET 服务端，网页注册的账号就能被游戏认账）
// ══════════════════════════════════════════════════════════════
const MATCHSERVER_DB = process.env.PR_MATCHSERVER_DB ||
  path.resolve(__dirname, "..", "..", "matchserver-win-x64", "projectrebound-matchserver.db");

// 多人支持：6969 的 RPC 请求里没有身份信息，无法区分是哪个客户端。
// 因此支持"一实例一账号"部署：用环境变量固定本实例服务的玩家，
// 并且允许改端口，这样同一台机器可以跑多个实例、每个客户端连自己那个。
const ForcedPlayerId = String(process.env.BOUNDARY_PLAYER_ID || "").trim();
const RpcPort = Number(process.env.RPC_PORT || 6969);
const MmPort = Number(process.env.MATCHMAKING_PORT || 9000);

// ══════════════════════════════════════════════════════════════
//  公网部署配置（P1）：全部通过环境变量注入，不写死任何地址。
//  BOUNDARY_PUBLIC_HOST   对外宣告的主机名/IP（客户端会被引导到这里连
//                         6969 门服和 9000 匹配；也用于发现 payload）。
//                         默认 127.0.0.1 = 本机开发形态。
//  BOUNDARY_PUBLIC_HTTP_PORT  对外宣告的 HTTP 端口（默认 = PORT，做了
//                         反代/端口映射时才需要单独设）。
//  BOUNDARY_GAME_DIR      本机托管游戏目录（内含 ProjectBoundary/…）。
//                         配置后 /api/launch-* 与房间 DS 可在本机拉起零售
//                         exe；纯逻辑服部署（Linux VPS）留空即禁用这些功能。
// ══════════════════════════════════════════════════════════════
const PublicHost = String(process.env.BOUNDARY_PUBLIC_HOST || "127.0.0.1").trim();
const BindHost = process.env.BOUNDARY_BIND_HOST || undefined;
const HttpPort = Number(process.env.PORT || 8000);
const PublicHttpPort = Number(process.env.BOUNDARY_PUBLIC_HTTP_PORT || HttpPort);
const LogicPublicUrl = `http://${PublicHost}:${PublicHttpPort}`;
const GameDirCfg = String(process.env.BOUNDARY_GAME_DIR || "").trim();
const GameDir = GameDirCfg ? path.resolve(GameDirCfg) : "";
const GameExe = GameDir
  ? path.join(GameDir, "ProjectBoundary", "Binaries", "Win64", "ProjectBoundarySteam-Win64-Shipping.exe")
  : "";
const HostedDsEnabled = Boolean(GameExe) && require("fs").existsSync(GameExe);
function requireHostedDs(res) {
  if (HostedDsEnabled) return true;
  res.status(409).json({
    ok: false,
    error: "本实例未托管游戏（纯逻辑服模式）。设置 BOUNDARY_GAME_DIR 后才能在本机拉起 DS/客户端。",
  });
  return false;
}

// 最近一次 HTTP 登录的玩家（TCP 6969 的 RPC 没有显式身份，用这个关联）
// 若已用 BOUNDARY_PLAYER_ID 固定，则不会被登录覆盖（多人模式的正确行为）
let lastPlayerId = ForcedPlayerId;

// ── 武器 / 配件清单（启动时读一次，QueryAssets 用）──
const fsLocal = require('fs');
const DEF_DIR = path.join(__dirname, 'game', 'definitions');

function loadRows(file) {
  try {
    const j = JSON.parse(fsLocal.readFileSync(path.join(DEF_DIR, file), 'utf8'));
    return Object.keys(j[0]['Rows']);
  } catch (e) {
    console.log('[ASSETS] failed to load ' + file + ': ' + e.message);
    return [];
  }
}

const WEAPON_IDS = loadRows('DT_WeaponDefinition.json');   // 46 把
const PART_IDS   = loadRows('DT_WeaponPartDefinition.json'); // 257 个配件
console.log('[ASSETS] weapons=' + WEAPON_IDS.length + ' parts=' + PART_IDS.length);

function checkRegisteredAccount(steamId64) {  try {
    const { DatabaseSync } = require('node:sqlite');
    const db = new DatabaseSync(MATCHSERVER_DB, { readOnly: true });
    const row = db.prepare("SELECT DisplayName, PlayerId FROM Players WHERE SteamId64 = ?").get(String(steamId64));
    db.close();
    return { ok: true, found: !!row, player: row || null };
  } catch (e) {
    return { ok: false, error: e.message };
  }
}

app.use(bodyParser.json());
app.use(bodyParser.urlencoded({ extended: true }));
// ══════════════════════════════════════════════════════════════
//  Web 控制台（静态文件 + 前端 API）
// ══════════════════════════════════════════════════════════════
const child_process = require('child_process');
const WEB_DIR = path.join(__dirname, 'web');
// 注意：GET / 是客户端的匹配发现协议路径（必须返回 discovery JSON），
// 因此先注册协议路由，静态控制台挂在其它路径（/index.html、/multi.html 等）。
const matchmakingUDPServerDiscoveryPayloadEarly = {
    servers: [
        { location_id: 6, region_id: "336d1f3e-3ecb-11eb-a7dc-3b7705f20f56", ipv4: PublicHost, ipv6: "", port: MmPort },
        { location_id: 10, region_id: "11111111-2222-4333-8444-555555555501", ipv4: PublicHost, ipv6: "", port: MmPort },
    ],
};
app.get("/api/discovery", (req, res) => res.status(200).json(matchmakingUDPServerDiscoveryPayloadEarly));
app.get("/", (req, res) => res.status(200).json(matchmakingUDPServerDiscoveryPayloadEarly));
app.use(express.static(WEB_DIR));

// 当前登录玩家
// 优先用 lastPlayerId（游戏连过服务器），否则从 configs.user.ini 读（启动器已写入账号）
let gLocallySetPlayerId = "";

app.get('/api/me', (req, res) => {
    let sid = lastPlayerId || gLocallySetPlayerId;

    if (!sid) {
        // 从游戏目录 configs.user.ini 读账号（仅本机托管形态可用）
        try {
            if (GameDir) {
                const inis = [
                    path.join(GameDir, 'ProjectBoundary', 'Binaries', 'Win64', 'steam_settings', 'configs.user.ini'),
                    path.join(GameDir, 'Engine', 'Binaries', 'ThirdParty', 'Steamworks', 'Steamv157', 'Win64', 'steam_settings', 'configs.user.ini')
                ];
                for (const f of inis) {
                    if (!require('fs').existsSync(f)) continue;
                    const txt = require('fs').readFileSync(f, 'utf8');
                    const m = txt.match(/account_steamid\s*=\s*(\d+)/);
                    if (m) { sid = m[1]; break; }
                }
            }
        } catch (e) {}
    }

    if (!sid) {
        return res.status(401).json({ error: '未登录：请先用 登录账号.bat 登录' });
    }

    const acc = checkRegisteredAccount(sid);
    if (!acc.ok) {
        return res.json({ steamId64: sid, displayName: sid, warning: 'MatchServer 数据库读不到' });
    }
    if (!acc.found) {
        return res.json({ steamId64: sid, displayName: sid, warning: '该 SteamID 未注册' });
    }
    res.json({
        steamId64: sid,
        displayName: acc.player.DisplayName,
        playerId: acc.player.PlayerId
    });
});

// 手动切换账号（可选）
app.post('/api/set-player', (req, res) => {
    const sid = String((req.body && req.body.steamId64) || '').trim();
    if (!/^\d{17}$/.test(sid)) return res.status(400).json({ error: 'SteamID64 格式不正确' });
    gLocallySetPlayerId = sid;
    lastPlayerId = sid;
    res.json({ ok: true, steamId64: sid });
});

// 启动对局：拉起 DS + 客户端
let gMatchProc = null;
// ── 对局服务器（DS）地址 ──
// 之前启动器把 -match=127.0.0.1:7777 写死，别人（别的机器）连不进来。
// 现在改成可配置：默认跟随 BOUNDARY_PUBLIC_HOST（公网部署即自动指向服务器），
// DS 单独部署时用 BOUNDARY_DS_HOST 指定那台机器的可达地址。
const DsHost = process.env.BOUNDARY_DS_HOST || PublicHost;
const DsPort = process.env.BOUNDARY_DS_PORT || '7777';
const DsAddr = DsHost + ':' + DsPort;

// ── 客户端该连哪个 DS ──
// P2 匹配票据：StartUnityMatchmaking 建票并分配 DS，QueryUnityMatchmaking 查票
const MatchTickets = new Map();    // ticketId -> {ticketId,userId,gameMode,status,dsHost,dsPort,createdAt}
const MatchTicketTtlMs = 180000;   // 3 分钟过期（配合 StopUnityMatchmaking 清理）
// 简化版真匹配：DS 启动后向 /api/ds/register 注册自己（带容量），
// 客户端/启动器请求 /api/match-server 时，按“负载最低且还有空位”分配，
// 并当场占位，避免两个玩家被分到不同 DS。池为空时回落到 DsHost/DsPort。
const DsPool = new Map();          // id -> { id, host, port, players, capacity, updatedAt }
const DsPoolTtlMs = 60000;

function pruneDsPool() {
    const now = Date.now();
    for (const [id, ds] of DsPool) {
        if (now - ds.updatedAt > DsPoolTtlMs) DsPool.delete(id);
    }
}

app.post('/api/ds/register', (req, res) => {
    const b = req.body || {};
    const host = String(b.host || DsHost);
    const port = Number(b.port || DsPort);
    const capacity = Number(b.capacity || 4);
    const players = Number(b.players || 0);
    if (!host || !port) return res.status(400).json({ error: 'host/port required' });
    const id = String(b.id || (host + ':' + port));
    DsPool.set(id, { id, host, port, players, capacity, updatedAt: Date.now() });
    console.log('[DS-POOL] registered ' + id + ' cap=' + capacity + ' players=' + players);
    res.json({ ok: true, id, size: DsPool.size });
});

app.post('/api/ds/heartbeat', (req, res) => {
    const b = req.body || {};
    const id = String(b.id || '');
    const ds = DsPool.get(id);
    if (!ds) return res.status(404).json({ error: 'unknown ds' });
    if (b.players != null) ds.players = Number(b.players);
    ds.updatedAt = Date.now();
    res.json({ ok: true });
});

app.get('/api/ds/pool', (req, res) => {
    pruneDsPool();
    res.json({ pool: Array.from(DsPool.values()) });
});

// 手动把“本机配置的那台 DS”加入池 —— 不启动游戏也能验证分配逻辑
app.post('/api/ds/pool/self', (req, res) => {
    const capacity = Number((req.body && req.body.capacity) || process.env.BOUNDARY_DS_CAPACITY || 4);
    DsPool.set(DsAddr, {
        id: DsAddr, host: DsHost, port: Number(DsPort),
        players: 0, capacity, updatedAt: Date.now()
    });
    res.json({ ok: true, id: DsAddr, capacity });
});

// ══════════════════════════════════════════════════════════
//  地图白名单
//  来源：上游 DT_GameModeDefinition.json 里各模式 MapsForMatch 引用的
//        DT_GameMapDefinition RowName（去重得到 10 张）。
//  verified=false 表示"仅被某个模式引用过"，还没实测能否跑人机。
// ══════════════════════════════════════════════════════════
const MAP_WHITELIST = [
    { id: "warehouse",   name: "Warehouse",    verified: true  },  // 目前唯一实测能跑
    { id: "CircularX",   name: "CircularX",    verified: false },
    { id: "DataCenter",  name: "DataCenter",   verified: false },
    { id: "Dusty",       name: "Dusty",        verified: false },
    { id: "GangesRiver", name: "GangesRiver",  verified: false },
    { id: "MiniFarm",    name: "MiniFarm",     verified: false },
    { id: "Museum",      name: "Museum",       verified: false },
    { id: "Oriolus",     name: "Oriolus",      verified: false },
    { id: "OSS",         name: "OSS",          verified: false },
    { id: "RelayStation", name: "RelayStation", verified: false },
];

app.get('/api/maps', (req, res) => res.json({ maps: MAP_WHITELIST }));

// ══════════════════════════════════════════════════════════
//  房间（多人准备机制）
//  「房间 + 全员准备 + 房主开始」只是协调状态，不碰游戏网络层。
//  房主点开始 → 校验全员 ready → 写入 dsAddr → 各成员客户端据此 -match= 进游戏。
// ══════════════════════════════════════════════════════════
// ── 方案 A：房间开始时由 Metaserver 按房间自己的地图/模式起一台 DS ──
// BOUNDARY_ROOM_DS_DRYRUN=1 时只计算参数、不真正 spawn（便于无游戏验证）
function roomModePath(shortName) {
    const n = String(shortName || 'BP_PBGameMode_Rush_PVE_Normal');
    return '/Game/Online/GameMode/' + n + '.' + n + '_C';
}

function spawnRoomDs(room) {
    if (!HostedDsEnabled) {
        console.log('[ROOM-DS] 本机未托管游戏，跳过 spawn（回退 DS 池）');
        return { ok: false, reason: 'not-hosted' };
    }
    const win64 = path.join(GameDir, 'ProjectBoundary', 'Binaries', 'Win64');
    const exe = GameExe;
    const dsArgs = ['-log', '-server', '-nullrhi',
        '-map=' + room.map, '-mode=' + roomModePath(room.mode),
        '-port=7777', '-external=7777', '-pve',
        '-servername=Room_' + room.id, '-serverregion=CN',
        '-online=' + LogicPublicUrl, '-serverdebuglog'];

    if (process.env.BOUNDARY_ROOM_DS_DRYRUN === '1') {
        console.log('[ROOM-DS] dry-run would spawn: ' + exe + ' ' + dsArgs.join(' '));
        return { ok: true, dryRun: true, dsAddr: DsAddr, args: dsArgs };
    }
    try {
        const ds = child_process.spawn(exe, dsArgs, { cwd: win64, stdio: 'ignore', detached: false });
        gMatchProc = ds;
        ds.on('exit', () => {
            try { child_process.execSync('taskkill /F /IM ProjectBoundarySteam-Win64-Shipping.exe /T', { stdio: 'ignore' }); } catch (e) {}
            gMatchProc = null;
            console.log('[ROOM-DS] match ended for room ' + room.id);
        });
        console.log('[ROOM-DS] spawned for room ' + room.id + ' map=' + room.map + ' pid=' + ds.pid);
        return { ok: true, dsAddr: DsAddr, pid: ds.pid };
    } catch (e) {
        console.log('[ROOM-DS] spawn failed: ' + e.message);
        return { ok: false, error: e.message };
    }
}

const Rooms = new Map();

// ── 房间持久化 ──
// 内存里的 Rooms 仍是唯一工作集（各接口逻辑不动），另起一个周期任务把内存
// 对账写进 SQLite：存在的房间 upsert、内存里已删的房间删行。
// 好处是完全不用改已验证的 create/join/leave/ready/start 五个处理器。
function ensureRoomTables() {
    progress.getDb().exec(`
        CREATE TABLE IF NOT EXISTS Rooms (
          id TEXT PRIMARY KEY, name TEXT, host TEXT, map TEXT, mode TEXT,
          maxPlayers INTEGER, status TEXT, dsAddr TEXT,
          createdAt INTEGER, updatedAt INTEGER);
        CREATE TABLE IF NOT EXISTS RoomMembers (
          roomId TEXT, sid TEXT, name TEXT, ready INTEGER,
          PRIMARY KEY (roomId, sid));
    `);
}

function saveRoomRow(r) {
    const db = progress.getDb();
    db.prepare(`INSERT OR REPLACE INTO Rooms
        (id,name,host,map,mode,maxPlayers,status,dsAddr,createdAt,updatedAt)
        VALUES (?,?,?,?,?,?,?,?,?,?)`)
      .run(r.id, r.name, r.host, r.map, r.mode, r.maxPlayers, r.status,
           r.dsAddr || '', r.createdAt, r.updatedAt);
    db.prepare('DELETE FROM RoomMembers WHERE roomId = ?').run(r.id);
    const ins = db.prepare('INSERT OR REPLACE INTO RoomMembers (roomId,sid,name,ready) VALUES (?,?,?,?)');
    for (const m of r.members) ins.run(r.id, m.sid, m.name, m.ready ? 1 : 0);
}

function deleteRoomRow(id) {
    try {
        const db = progress.getDb();
        db.prepare('DELETE FROM Rooms WHERE id = ?').run(id);
        db.prepare('DELETE FROM RoomMembers WHERE roomId = ?').run(id);
    } catch (e) { /* ignore */ }
}

function loadRoomsFromDb() {
    try {
        ensureRoomTables();
        const db = progress.getDb();
        const rows = db.prepare('SELECT * FROM Rooms').all();
        for (const row of rows) {
            const members = db.prepare('SELECT sid,name,ready FROM RoomMembers WHERE roomId = ?').all(row.id);
            Rooms.set(row.id, {
                id: row.id, name: row.name, host: row.host, map: row.map, mode: row.mode,
                maxPlayers: row.maxPlayers, status: row.status, dsAddr: row.dsAddr || null,
                members: members.map(m => ({ sid: m.sid, name: m.name, ready: !!m.ready })),
                createdAt: row.createdAt, updatedAt: row.updatedAt
            });
        }
        console.log('[ROOM-DB] restored ' + rows.length + ' room(s) from db');
    } catch (e) {
        console.log('[ROOM-DB] load failed: ' + e.message);
    }
}

loadRoomsFromDb();

const roomPersistTimer = setInterval(() => {
    try {
        const db = progress.getDb();
        const stale = new Set(db.prepare('SELECT id FROM Rooms').all().map(r => r.id));
        for (const r of Rooms.values()) { saveRoomRow(r); stale.delete(r.id); }
        for (const id of stale) deleteRoomRow(id);
    } catch (e) {
        console.log('[ROOM-DB] persist tick failed: ' + e.message);
    }
}, 5000);
if (roomPersistTimer.unref) roomPersistTimer.unref();
const RoomTtlMs = 2 * 60 * 60 * 1000;

function newRoomId() {
    let id;
    do { id = Math.random().toString(36).slice(2, 8).toUpperCase(); } while (Rooms.has(id));
    return id;
}

function pruneRooms() {
    const now = Date.now();
    for (const [id, r] of Rooms) {
        if (now - r.updatedAt > RoomTtlMs) Rooms.delete(id);
    }
}

function roomView(r) {
    return {
        id: r.id, name: r.name, host: r.host,
        map: r.map, mode: r.mode, maxPlayers: r.maxPlayers,
        status: r.status, dsAddr: r.dsAddr || null,
        members: r.members.map(m => ({ sid: m.sid, name: m.name, ready: m.ready, host: m.sid === r.host })),
        allReady: r.members.length > 0 && r.members.every(m => m.ready || m.sid === r.host),
        createdAt: r.createdAt,
    };
}

app.post('/api/rooms', (req, res) => {
    pruneRooms();
    const b = req.body || {};
    const sid = String(b.steamId64 || '').trim();
    if (!/^\d{17}$/.test(sid)) return res.status(400).json({ error: 'steamId64 格式不正确' });
    const mapId = String(b.map || 'warehouse');
    if (!MAP_WHITELIST.some(m => m.id.toLowerCase() === mapId.toLowerCase()))
        return res.status(400).json({ error: '地图不在白名单内: ' + mapId });

    // 同一房主只保留一个房间，避免重复创建
    for (const [id, r] of Rooms) {
        if (r.host === sid && r.status !== 'finished') Rooms.delete(id);
    }

    const id = newRoomId();
    const room = {
        id,
        name: String(b.name || ('房间 ' + id)),
        host: sid,
        map: mapId,
        mode: String(b.mode || 'BP_PBGameMode_Rush_PVE_Normal'),
        maxPlayers: Math.max(2, Math.min(8, Number(b.maxPlayers || 4))),
        status: 'waiting',                 // waiting | starting | finished
        dsAddr: null,
        members: [{ sid, name: String(b.name2 || b.steamId64), ready: true }],  // 房主默认已准备
        createdAt: Date.now(), updatedAt: Date.now(),
    };
    Rooms.set(id, room);
    console.log('[ROOM] created ' + id + ' by ' + sid + ' map=' + mapId);
    res.json({ ok: true, room: roomView(room) });
});

app.get('/api/rooms', (req, res) => {
    pruneRooms();
    const list = Array.from(Rooms.values())
        .filter(r => r.status !== 'finished')
        .map(r => ({ id: r.id, name: r.name, host: r.host, map: r.map,
                     players: r.members.length, maxPlayers: r.maxPlayers, status: r.status }));
    res.json({ rooms: list });
});

app.get('/api/rooms/:id', (req, res) => {
    const r = Rooms.get(String(req.params.id).toUpperCase());
    if (!r) return res.status(404).json({ error: 'room not found' });
    res.json({ room: roomView(r) });
});

app.post('/api/rooms/:id/join', (req, res) => {
    const r = Rooms.get(String(req.params.id).toUpperCase());
    if (!r) return res.status(404).json({ error: 'room not found' });
    if (r.status === 'finished') return res.status(400).json({ error: 'room finished' });
    const b = req.body || {};
    const sid = String(b.steamId64 || '').trim();
    if (!/^\d{17}$/.test(sid)) return res.status(400).json({ error: 'steamId64 格式不正确' });
    if (!r.members.some(m => m.sid === sid)) {
        if (r.members.length >= r.maxPlayers) return res.status(400).json({ error: 'room full' });
        r.members.push({ sid, name: String(b.name || sid), ready: false });
    }
    r.updatedAt = Date.now();
    console.log('[ROOM] ' + r.id + ' join ' + sid + ' (' + r.members.length + '/' + r.maxPlayers + ')');
    res.json({ ok: true, room: roomView(r) });
});

app.post('/api/rooms/:id/leave', (req, res) => {
    const r = Rooms.get(String(req.params.id).toUpperCase());
    if (!r) return res.status(404).json({ error: 'room not found' });
    const sid = String((req.body || {}).steamId64 || '').trim();
    r.members = r.members.filter(m => m.sid !== sid);
    if (r.members.length === 0 || sid === r.host) {
        Rooms.delete(r.id);
        return res.json({ ok: true, closed: true });
    }
    r.updatedAt = Date.now();
    res.json({ ok: true, room: roomView(r) });
});

app.post('/api/rooms/:id/ready', (req, res) => {
    const r = Rooms.get(String(req.params.id).toUpperCase());
    if (!r) return res.status(404).json({ error: 'room not found' });
    const b = req.body || {};
    const sid = String(b.steamId64 || '').trim();
    const m = r.members.find(x => x.sid === sid);
    if (!m) return res.status(404).json({ error: 'not a member' });
    m.ready = !!b.ready;
    r.updatedAt = Date.now();
    res.json({ ok: true, room: roomView(r) });
});

app.post('/api/rooms/:id/start', (req, res) => {
    const r = Rooms.get(String(req.params.id).toUpperCase());
    if (!r) return res.status(404).json({ error: 'room not found' });
    const sid = String((req.body || {}).steamId64 || '').trim();
    if (sid !== r.host) return res.status(403).json({ error: '只有房主能开始' });
    if (r.status !== 'waiting') return res.status(400).json({ error: 'room status is ' + r.status });

    const notReady = r.members.filter(m => m.sid !== r.host && !m.ready);
    if (notReady.length > 0)
        return res.status(400).json({ error: '还有玩家未准备', notReady: notReady.map(m => m.sid) });

    // 分配 DS：没有在跑的一局时，按房间地图/模式新起一台（方案 A）；
    // 已经有一局在跑、或 spawn 失败时，退回到从池里分配 / 配置地址。
    pruneDsPool();
    const want = r.members.length;
    r.dsAddr = null;
    let spawnInfo = null;
    if (!gMatchProc || gMatchProc.killed) {
        spawnInfo = spawnRoomDs(r);
        if (spawnInfo.ok) r.dsAddr = spawnInfo.dsAddr;
    }
    if (!r.dsAddr) {
        let target = null;
        for (const ds of DsPool.values()) {
            if (ds.players + want > ds.capacity) continue;
            if (!target || ds.players < target.players) target = ds;
        }
        if (target) {
            target.players += want;
            target.updatedAt = Date.now();
            r.dsAddr = target.host + ':' + target.port;
        } else {
            r.dsAddr = DsAddr;
        }
    }
    r.status = 'starting';
    r.updatedAt = Date.now();
    console.log('[ROOM] ' + r.id + ' STARTED -> ' + r.dsAddr + ' (' + want + ' players, map=' + r.map + ')');
    const out = roomView(r);
    if (spawnInfo) out.dsSpawn = spawnInfo.dryRun ? 'dry-run' : (spawnInfo.ok ? 'spawned' : 'failed');
    res.json({ ok: true, room: out });
});

app.delete('/api/rooms/:id', (req, res) => {
    const id = String(req.params.id).toUpperCase();
    if (!Rooms.has(id)) return res.status(404).json({ error: 'room not found' });
    Rooms.delete(id);
    res.json({ ok: true });
});

// ══════════════════════════════════════════════════════════
//  本机 agent 通道（方案②：每台机器跑一个常驻小程序）
//  · agent 用自己的 SteamID64 上线，之后短轮询领命令（短轮询而非长连接，
//    免新增依赖、也免代理穿透问题）
//  · 房主开始后房间状态变 starting 且写了 dsAddr，成员 agent 下一次轮询
//    即可领到 launch 命令，自己去拉起客户端
//  · 每个 (房间,玩家) 只会下发一次，避免反复拉起
// ══════════════════════════════════════════════════════════
const AgentSeen = new Map();          // sid -> lastSeen(ms)
const AgentLaunchSent = new Set();    // `${roomId}:${sid}`
const AgentTtlMs = 30000;

app.post('/api/agent/hello', (req, res) => {
    const sid = String((req.body || {}).steamId64 || '').trim();
    if (!/^\d{17}$/.test(sid)) return res.status(400).json({ error: 'steamId64 格式不正确' });
    AgentSeen.set(sid, Date.now());
    console.log('[AGENT] hello ' + sid);
    res.json({ ok: true, sid, serverTime: Date.now() });
});

app.get('/api/agent/poll', (req, res) => {
    const sid = String(req.query.sid || '').trim();
    if (!/^\d{17}$/.test(sid)) return res.status(400).json({ error: 'sid invalid' });
    AgentSeen.set(sid, Date.now());

    for (const r of Rooms.values()) {
        if (r.status !== 'starting' || !r.dsAddr) continue;
        if (!r.members.some(m => m.sid === sid)) continue;
        const key = r.id + ':' + sid;
        if (AgentLaunchSent.has(key)) continue;
        AgentLaunchSent.add(key);
        console.log('[AGENT] launch ' + sid + ' room=' + r.id + ' -> ' + r.dsAddr);
        return res.json({
            cmd: 'launch',
            roomId: r.id,
            dsAddr: r.dsAddr,
            map: r.map,
            mode: r.mode,
            logic: LogicPublicUrl
        });
    }
    res.json({ cmd: 'none' });
});

app.post('/api/agent/report', (req, res) => {
    const b = req.body || {};
    const sid = String(b.steamId64 || '').trim();
    if (sid) AgentSeen.set(sid, Date.now());
    console.log('[AGENT] report ' + sid + ' type=' + b.type + ' ' + JSON.stringify(b.detail || {}));
    res.json({ ok: true });
});

app.get('/api/agent/status', (req, res) => {
    const now = Date.now();
    const list = [];
    for (const [sid, t] of AgentSeen) {
        if (now - t <= AgentTtlMs) list.push({ sid, lastSeen: t });
    }
    res.json({ online: list });
});

// ══════════════════════════════════════════════════════════
//  玩家档案上传/拉取（多人模式的数据地基）
//  · 每次上传都显式带 steamId64 —— 绕开 6969 RPC 无身份字段的死结
//  · revision 单调递增，服务端拒绝比现有版本更旧的写入（重试天然幂等）
//  · token = HMAC(secret, steamId64)，共享密钥派生（v1；per-player 会话令牌后补）
// ══════════════════════════════════════════════════════════
const profileCrypto = require('crypto');
const ProfileSecret = process.env.BOUNDARY_PROFILE_SECRET || 'boundary-dev-secret';

function profileToken(sid) {
    return profileCrypto.createHmac('sha256', ProfileSecret)
        .update(String(sid)).digest('hex').slice(0, 32);
}

function ensureProfileTable() {
    progress.getDb().exec(`
        CREATE TABLE IF NOT EXISTS ProfileBlobs (
          SteamId64 TEXT, Kind TEXT, Revision INTEGER, Payload TEXT, UpdatedAt INTEGER,
          PRIMARY KEY (SteamId64, Kind));
    `);
}

app.post('/api/profile/push', (req, res) => {
    try {
        const b = req.body || {};
        const sid = String(b.steamId64 || '').trim();
        if (!/^\d{17}$/.test(sid)) return res.status(400).json({ error: 'steamId64 格式不正确' });
        if (String(b.token || '') !== profileToken(sid)) return res.status(403).json({ error: 'token 无效' });
        const kind = String(b.kind || 'weapon');
        const revision = Number(b.revision || 0);
        if (!revision) return res.status(400).json({ error: 'revision 必须为正整数' });

        ensureProfileTable();
        const db = progress.getDb();
        const cur = db.prepare('SELECT Revision FROM ProfileBlobs WHERE SteamId64=? AND Kind=?').get(sid, kind);
        if (cur && revision <= cur.Revision) {
            return res.json({ ok: true, stale: true, current: cur.Revision });
        }
        db.prepare(`INSERT OR REPLACE INTO ProfileBlobs
            (SteamId64,Kind,Revision,Payload,UpdatedAt) VALUES (?,?,?,?,?)`)
          .run(sid, kind, revision, JSON.stringify(b.payload || null), Date.now());
        console.log('[PROFILE] push ' + sid + ' kind=' + kind + ' rev=' + revision);
        res.json({ ok: true, revision });
    } catch (e) { res.status(500).json({ error: e.message }); }
});

app.get('/api/profile/pull', (req, res) => {
    try {
        const sid = String(req.query.steamId64 || '').trim();
        const kind = String(req.query.kind || 'weapon');
        if (!/^\d{17}$/.test(sid)) return res.status(400).json({ error: 'steamId64 格式不正确' });
        ensureProfileTable();
        const row = progress.getDb()
            .prepare('SELECT Revision,Payload,UpdatedAt FROM ProfileBlobs WHERE SteamId64=? AND Kind=?')
            .get(sid, kind);
        if (!row) return res.json({ found: false, steamId64: sid, kind });
        let payload = null;
        try { payload = JSON.parse(row.Payload); } catch (e) {}
        res.json({ found: true, steamId64: sid, kind, revision: row.Revision, updatedAt: row.UpdatedAt, payload });
    } catch (e) { res.status(500).json({ error: e.message }); }
});

// 受信任组件（本机启动器 / agent）取 token 用
app.get('/api/profile/token', (req, res) => {
    const sid = String(req.query.steamId64 || '').trim();
    if (!/^\d{17}$/.test(sid)) return res.status(400).json({ error: 'steamId64 格式不正确' });
    res.json({ steamId64: sid, token: profileToken(sid) });
});

app.get('/api/match-server', (req, res) => {
    pruneDsPool();
    const want = Math.max(1, Number(req.query.n || 1));
    const peek = !!req.query.peek;   // peek=1 只查询不占位（给自检/显示用）
    let best = null;
    for (const ds of DsPool.values()) {
        if (ds.players + want > ds.capacity) continue;
        if (!best || ds.players < best.players) best = ds;
    }
    if (!best) {
        if (peek) {
            // 只是查询：池空/池满都如实报告，不要伪装成 fallback，
            // 否则会让人误以为"池里没有 DS"。
            const pool = Array.from(DsPool.values());
            return res.json({
                source: pool.length ? 'pool-full' : 'pool-empty',
                peek: true,
                addr: DsAddr,
                host: DsHost,
                port: Number(DsPort),
                pool
            });
        }
        return res.json({ host: DsHost, port: Number(DsPort), addr: DsAddr, source: 'fallback', peek });
    }
    if (!peek) {
        best.players += want;          // 占位（真正的分配才占）
        best.updatedAt = Date.now();
        console.log('[DS-POOL] assign ' + best.id + ' -> players=' + best.players + '/' + best.capacity);
    }
    res.json({
        host: best.host, port: best.port, addr: best.host + ':' + best.port,
        source: 'pool', dsId: best.id, peek,
        players: best.players, capacity: best.capacity
    });
});

app.post('/api/launch-match', (req, res) => {
    // 地图：默认 warehouse，必须在白名单内，否则直接拒绝（不启动任何进程）
    const reqMapRaw = String((req.body && req.body.map) || 'warehouse').trim();
    const mapEntry = MAP_WHITELIST.find(m => m.id.toLowerCase() === reqMapRaw.toLowerCase());
    if (!mapEntry) {
        return res.status(400).json({
            ok: false,
            error: '地图不在白名单内: ' + reqMapRaw,
            allowed: MAP_WHITELIST.map(m => m.id)
        });
    }
    const mapId = mapEntry.id;
    if (gMatchProc && !gMatchProc.killed) {
        return res.json({ ok: true, message: '对局已在运行中', hint: '请勿重复启动' });
    }

    if (!HostedDsEnabled) {
        return res.status(409).json({ ok: false, error: '本实例未托管游戏（BOUNDARY_GAME_DIR 未配置），请改用房间/DS 池流程' });
    }
    const win64 = path.join(GameDir, 'ProjectBoundary', 'Binaries', 'Win64');
    const exe = GameExe;
    const mode = '/Game/Online/GameMode/BP_PBGameMode_Rush_PVE_Normal.BP_PBGameMode_Rush_PVE_Normal_C';

    try {
        // 1. DS
        const ds = child_process.spawn(exe, [
            '-log', '-server', '-nullrhi',
            '-map=' + mapId, '-mode=' + mode,
            '-port=7777', '-external=7777', '-pve',
            '-servername=WebServer', '-serverregion=CN',
            '-online=' + LogicPublicUrl,
            '-serverdebuglog'
        ], { cwd: win64, stdio: 'ignore', detached: false });

        // 把本机这台 DS 加入池，容量默认 4（BOUNDARY_DS_CAPACITY 可调）
        const dsId = DsHost + ':' + DsPort;
        DsPool.set(dsId, {
            id: dsId, host: DsHost, port: Number(DsPort),
            players: 0,
            capacity: Number(process.env.BOUNDARY_DS_CAPACITY || 4),
            updatedAt: Date.now()
        });
        console.log('[DS-POOL] launcher registered ' + dsId);

        // 心跳续期：对局可能跑很久，不续期会被 60 秒 TTL 清掉
        const dsHeartbeat = setInterval(() => {
            const e = DsPool.get(dsId);
            if (e) e.updatedAt = Date.now();
        }, 20000);
        if (dsHeartbeat.unref) dsHeartbeat.unref();

        gMatchProc = ds;

        ds.on('exit', () => {
            // 对局结束：杀掉客户端
            try {
                child_process.execSync('taskkill /F /IM ProjectBoundarySteam-Win64-Shipping.exe /T', { stdio: 'ignore' });
            } catch (e) {}
            DsPool.delete(dsId);
            clearInterval(dsHeartbeat);
            gMatchProc = null;
            console.log('[LAUNCH] match ended, client killed');
        });

        // 2. 等地图加载后启动客户端
        setTimeout(() => {
            try {
                child_process.spawn(exe, [
                    '-LogicServerURL=' + LogicPublicUrl,
                    '-match=' + DsAddr,
                    '-debuglog', '-clientdebuglog'
                ], { cwd: win64, stdio: 'ignore', detached: true }).unref();
                console.log('[LAUNCH] client started');
            } catch (e) {
                console.log('[LAUNCH] client spawn failed: ' + e.message);
            }
        }, 32000);

        res.json({ ok: true, message: '对局启动中，约 40 秒后进入游戏', hint: '游戏内选角色时会自动使用这里的配置' });
        console.log('[LAUNCH] DS started, client in 32s');
    } catch (e) {
        res.status(500).json({ error: e.message });
    }
});
// ── 启动改枪界面（射击场）──────────────────────────────────────
// 游戏带 -open=gunbench 启动，Payload 会在登录后调 GoToRange(0)
// 直接进射击场（改枪界面），玩家改完关闭游戏即可，数据实时上传。
let gGunbenchProc = null;
app.post('/api/launch-gunbench', (req, res) => {
    if (gGunbenchProc && !gGunbenchProc.killed) {
        return res.json({ ok: true, message: '改枪界面已在运行中', hint: '改完直接关闭游戏即可' });
    }

    if (!HostedDsEnabled) {
        return res.status(409).json({ ok: false, error: '本实例未托管游戏（BOUNDARY_GAME_DIR 未配置）' });
    }
    const win64 = path.join(GameDir, 'ProjectBoundary', 'Binaries', 'Win64');
    const exe = GameExe;

    try {
        const cli = child_process.spawn(exe, [
            '-LogicServerURL=' + LogicPublicUrl,
            '-open=gunbench',
            '-debuglog', '-clientdebuglog'
        ], { cwd: win64, stdio: 'ignore', detached: false });

        gGunbenchProc = cli;

        cli.on('exit', () => {
            gGunbenchProc = null;
            console.log('[GUNBENCH] client exited');
        });

        res.json({
            ok: true,
            message: '改枪界面启动中（约 30 秒）',
            hint: '按空格进登录 → Payload 自动进射击场 → 改完直接关闭游戏'
        });
        console.log('[GUNBENCH] client started with -open=gunbench');
    } catch (e) {
        res.status(500).json({ error: e.message });
    }
});


// ══════════════════════════════════════════════════════════════
//  对局结算上报 —— Payload 在 match_end 时 POST 到这里
//  记录战绩（击杀/死亡/得分）并自动解锁武器
// ══════════════════════════════════════════════════════════════
app.post("/api/match-result", (req, res) => {
    const body = req.body || {};
    const players = Array.isArray(body.players) ? body.players : [];
    const map = body.map || "Warehouse";
    const mode = body.mode || "PVE";
    const endedAt = Number(body.endedAt) || Date.now();

    console.log("\n[MATCH-RESULT] received: map=" + map + " mode=" + mode +
                " players=" + players.length + " reason=" + (body.reason || "?"));

    const recorded = [];
    for (const p of players) {
        const sid = String(p.steamId64 || "").trim();
        if (!sid) continue;
        try {
            const r = progress.recordMatch(sid, {
                displayName: "",
                map: map,
                mode: mode,
                startedAt: 0,
                endedAt: endedAt,
                kills: Number(p.kills) || 0,
                deaths: Number(p.deaths) || 0,
                score: Number(p.score) || 0,
                result: "played"
            });
            const unlocked = (r.newlyUnlocked || []).map(w => w.id);
            console.log("[MATCH-RESULT] " + sid + "  K=" + p.kills + " D=" + p.deaths +
                        " S=" + p.score + (unlocked.length ? "  UNLOCKED: " + unlocked.join(", ") : ""));
            recorded.push({ steamId64: sid, kills: p.kills, deaths: p.deaths, score: p.score, unlocked });
        } catch (e) {
            console.error("[MATCH-RESULT] record failed for " + sid + ": " + e.message);
        }
    }

    res.json({ ok: true, recorded: recorded.length, results: recorded });
});

// ── 角色与装备 ──
app.get("/api/roles/:steamId64", (req, res) => {
    try {
        const sid = req.params.steamId64;

        // 只保留游戏实际请求的 6 个角色
        // （SPIDER / BILL / HC 变体是活动或特殊模式的，正常对局不出现）
        const PLAYABLE_ROLES = ['PEACE', 'PROBE', 'SNIPER', 'FORT', 'FIXER', 'SPIKE'];

        const roles = progress.getRoleList()
            .filter(r => PLAYABLE_ROLES.indexOf(r.id) >= 0)
            .map(r => ({
                id: r.id,
                name: r.name,
                nameZh: progress.roleZh(r.id),
                weapons: r.weapons,
                pods: r.pods,
                melee: r.melee,
                mobility: r.mobility,
                loadout: progress.getRoleLoadout(sid, r.id)
            }));

        // 武器展示信息：类型中文 + 关键数值
        const weaponInfo = {};
        for (const r of roles) {
            for (const w of r.weapons) {
                if (weaponInfo[w]) continue;
                const def = progress.getWeaponDef(w);
                const stats = progress.getWeaponStats(w);
                const st = (def && def.Description) ? String(def.Description.SubType || '') : '';
                weaponInfo[w] = {
                    subType: st.replace('EPBWeaponSubType::', ''),
                    typeZh: progress.weaponTypeZh(st),
                    stats: stats
                };
            }
        }

        res.json({ roles, weaponInfo, slots: progress.LOADOUT_SLOTS });
    } catch (e) {
        res.status(500).json({ error: e.message });
    }
});

app.post("/api/role-loadout", (req, res) => {
    try {
        const b = req.body || {};
        const updated = progress.setRoleLoadout(b.steamId64, b.roleId, b.slot, b.weaponId);
        console.log("[ROLE-LOADOUT] " + b.roleId + " " + b.slot + " = " + b.weaponId);
        res.json({ ok: true, loadout: updated });
    } catch (e) {
        res.status(400).json({ error: e.message });
    }
});

// ── 改枪 ──
app.get("/api/weapon-parts/:steamId64/:weaponId", (req, res) => {
    try {
        const { steamId64, weaponId } = req.params;
        const archive = progress.getWeaponArchive(steamId64, weaponId);
        // 只列出这把枪真正有的槽位（有可选配件或已装过东西的）
        const slots = progress.WEAPON_SLOTS.map(s => ({
            slotId: s.id,
            key: s.key,
            label: s.label,
            current: archive[s.id] || '',
            options: progress.getPartsForSlot(weaponId, s.id).map(p => ({
                id: p,
                // 配件 ID 形如 GSW-AR_MZL-COMPENSATOR，取最后一段作为短名
                short: String(p).replace(/^.*?_/, ''),
                zh: progress.partZh(p)
            }))
        })).filter(s => s.options.length > 0 || s.current);
        res.json({ weaponId, slots });
    } catch (e) {
        res.status(500).json({ error: e.message });
    }
});

// ── 给对局服务端（DS）用的纯文本接口 ──
// GET /api/weapon-config?weapon=RU-AKM[&steamId64=...]
// 返回：
//   PEACE_RU-AKM          ← 第一行：实际的存档武器 ID
//   1|RU-AKM_MZL-FLASHHIDER
//   2|RU-AKM_BRL-AK-RPKL
//   ...
// 之所以用纯文本而不是 JSON：Payload 里只做字符串切分，不需要引 JSON 库。
app.get("/api/weapon-config", (req, res) => {
    try {
        const weapon = String(req.query.weapon || "").trim();
        if (!weapon) return res.type("text/plain").send("");
        const sid = String(req.query.steamId64 || lastPlayerId || "").trim();
        const db = progress.getDb();

        // 武器 ID 在库里可能带角色前缀（PEACE_RU-AKM），也可能不带
        const suffix = "%_" + weapon;   // LIKE 里 _ 是单字符通配，正好对应前缀分隔符
        const rows = sid
            ? db.prepare("SELECT DISTINCT WeaponId FROM WeaponArchives WHERE SteamId64 = ? AND (WeaponId = ? OR WeaponId LIKE ?)")
                .all(sid, weapon, suffix)
            : db.prepare("SELECT DISTINCT WeaponId FROM WeaponArchives WHERE WeaponId = ? OR WeaponId LIKE ?")
                .all(weapon, suffix);

        if (!rows.length) return res.type("text/plain").send("");

        // 选出最匹配的一条：优先与请求完全一致的，其次带前缀的
        let stored = rows.map(r => String(r.WeaponId)).find(w => w === weapon) ||
                     rows.map(r => String(r.WeaponId))[0];

        const parts = sid
            ? db.prepare("SELECT SlotId, PartId FROM WeaponArchives WHERE SteamId64 = ? AND WeaponId = ? ORDER BY SlotId")
                .all(sid, stored)
            : db.prepare("SELECT SlotId, PartId FROM WeaponArchives WHERE WeaponId = ? ORDER BY SlotId")
                .all(stored);

        const lines = [stored];
        for (const p of parts) {
            if (p.PartId) lines.push(p.SlotId + "|" + p.PartId);
        }
        res.type("text/plain").send(lines.join("\n") + "\n");
    } catch (e) {
        res.status(500).type("text/plain").send("error: " + e.message);
    }
});

app.post("/api/weapon-part", (req, res) => {
    try {
        const b = req.body || {};
        const archive = progress.setWeaponPart(b.steamId64, b.weaponId, b.slotId, b.partId);
        console.log("[WEAPON-PART] " + b.weaponId + " slot" + b.slotId + " = " + b.partId);
        res.json({ ok: true, archive });
    } catch (e) {
        res.status(400).json({ error: e.message });
    }
});

// 装备选择：读取 / 设置（CMD 控制台用）
app.get("/api/loadout/:steamId64", (req, res) => {
    try {
        const sid = req.params.steamId64;
        res.json({
            loadout: progress.getLoadout(sid),
            weapons: progress.getWeaponProgress(sid),
            slots: progress.LOADOUT_SLOTS
        });
    } catch (e) {
        res.status(500).json({ error: e.message });
    }
});

app.post("/api/loadout", (req, res) => {
    try {
        const body = req.body || {};
        const sid = String(body.steamId64 || "").trim();
        const slot = String(body.slot || "").trim();
        const weaponId = String(body.weaponId || "None").trim();
        if (!sid) return res.status(400).json({ error: "steamId64 required" });
        const updated = progress.setLoadout(sid, slot, weaponId);
        console.log("[LOADOUT] " + sid + " " + slot + " = " + weaponId);
        res.json({ ok: true, loadout: updated });
    } catch (e) {
        res.status(400).json({ error: e.message });
    }
});

// CMD 控制台查询战绩/解锁用
app.get("/api/progress/:steamId64", (req, res) => {
    try {
        const sid = req.params.steamId64;
        res.json({
            stats: progress.getStats(sid),
            weapons: progress.getWeaponProgress(sid),
            matches: progress.getRecentMatches(sid, 10)
        });
    } catch (e) {
        res.status(500).json({ error: e.message });
    }
});

app.use((req, res, next) => {
    console.log('\n=== RECEIVED REQUEST ===');
    console.log(`Time: ${new Date().toISOString()}`);
    console.log(`Method: ${req.method}`);
    console.log(`URL: ${req.originalUrl}`);
    console.log(`Headers:`, JSON.stringify(req.headers, null, 2));
    console.log(`Body:`, JSON.stringify(req.body, null, 2));
    console.log('========================\n');
    next();
});

const MatchmakingHost = PublicHost;
const MatchmakingPort = MmPort;

const matchmakingUDPServerDiscoveryPayload = {
  servers: [
    { location_id: 6, region_id: "336d1f3e-3ecb-11eb-a7dc-3b7705f20f56", ipv4: MatchmakingHost, ipv6: "", port: MatchmakingPort },
    { location_id: 10, region_id: "11111111-2222-4333-8444-555555555501", ipv4: MatchmakingHost, ipv6: "", port: MatchmakingPort },
  ],
};

// discovery payload 的 GET / 已在文件头部注册（必须先于静态控制台），
// 这里不再重复注册，payload 常量供 gate 的 BuildRegionList 引用。

app.post("/recordClientStatus", (req, res) => {
    res.status(200).json({}); 
});

app.post("//connectServer", (req, res) => {
    const loginToken = req.body.loginToken;
    const platform = req.body.platform;
    const playerId = req.body.playerId;
    const version = req.body.version;

    console.log("Connection Request:", {
        platform,
        playerId,
        version
    });

    res.status(200).json({
        "error": 0,
        "userId": playerId,
        "aceId": "test",
        "gateToken": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJzdWIiOiIxMjM0NTY3ODkwIiwibmFtZSI6IkpvaG4gRG9lIiwiYWRtaW4iOnRydWUsImlhdCI6MTUxNjIzOTAyMn0.KMUFsIDTnFmyG3nMiGM6H9FNFUROf3wh7SmqJp-QV30",
        "endpoint": PublicHost + ":" + RpcPort,
    });
});

app.post("/connectServer", (req, res) => {
    const loginToken = req.body.loginToken;
    const platform = req.body.platform;
    const playerId = req.body.playerId;
    const version = req.body.version;

    console.log("Connection Request:", {
        platform,
        playerId,
        version
    });

    // ── 账号校验：游戏发来的 playerId 就是 Goldberg 的 SteamID64 ──
    const check = checkRegisteredAccount(playerId);
    let errorCode = 0;

    if (!check.ok) {
        console.log("[AUTH] WARN database unavailable, allowing (degraded mode): " + check.error);
        // 降级放行同样要记住 playerId：否则后续 RPC（档案/改枪/组队/商城/签到）
        // 全部落到 "unknown" 会话，GetPlayerArchiveV2 也读不到本人档案。
        if (!ForcedPlayerId) lastPlayerId = String(playerId);
    } else if (!check.found) {
        console.log("[AUTH] REJECT steamId " + playerId + " not registered on web");
        errorCode = 403;
    } else {
        console.log("[AUTH] OK steamId " + playerId + " -> " + check.player.DisplayName + " (" + check.player.PlayerId + ")");
        if (!ForcedPlayerId) lastPlayerId = String(playerId);
        try {
            const newly = progress.reconcileUnlocks(lastPlayerId);
            if (newly.length) console.log("[AUTH] auto-unlocked: " + newly.map(w => w.id).join(", "));
        } catch (e) {
            console.log("[AUTH] reconcile failed: " + e.message);
        }
    }

    res.status(200).json({
        "error": errorCode,
        "userId": playerId,
        "aceId": "test",
        "gateToken": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJzdWIiOiIxMjM0NTY3ODkwIiwibmFtZSI6IkpvaG4gRG9lIiwiYWRtaW4iOnRydWUsImlhdCI6MTUxNjIzOTAyMn0.KMUFsIDTnFmyG3nMiGM6H9FNFUROf3wh7SmqJp-QV30",
        "endpoint": PublicHost + ":" + RpcPort,
    });
});

const net = require('net');

const protobuf = require("protobufjs");
const responseCodec = require("./response-codec.js");

const crypto = require("crypto");

const gateSchemas = new Map();
function loadGateProto(relative) {
  if (!gateSchemas.has(relative)) {
    gateSchemas.set(relative, protobuf.loadSync(path.join(__dirname, 'game', 'proto', relative)));
  }
  return gateSchemas.get(relative);
}

function WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes, ErrorCode = 0){
  let Root = loadGateProto("Response/ResponseWrapper.proto");

  let ResponseWrapperType = Root.lookupType("ProjectBoundary.ResponseWrapper");

  let ResponseWrapper = ResponseWrapperType.create({MessageId, RPCPath, ErrorCode, Message: ResponseBytes});
  let ResponsePayload = ResponseWrapperType.encode(ResponseWrapper).finish();
  let ResponseLengthHeader = Buffer.alloc(4);
  ResponseLengthHeader.writeUint32BE(ResponsePayload.length);

  return Buffer.concat([ResponseLengthHeader, ResponsePayload]);
}

// ============================================================================
// 改枪配置（WeaponConfig / field 9）编解码
// ----------------------------------------------------------------------------
// 真实协议（由游戏上传流量 + 上游实现双向验证）：
//   UpdateWeaponArchiveV2Request {
//     string PlayerId = 1;                 // 角色名，例如 "PEACE"
//     repeated WeaponArchive Weapons = 3;  // 每把武器一段子消息
//   }
//   WeaponArchive { string WeaponId = 1; repeated PartSlot Parts = 2; }
//   PartSlot      { int32 SlotId = 1; string PartId = 2; Origin = 3; }
//
// GetPlayerArchiveV2 回包里的 PlayerRoleData.WeaponConfig (field 9) =
//   repeated 0x0a [varint len] [WeaponArchive 原始字节]
// 即「把上传时那段子消息原样回放」。客户端据此还原改枪配置，
// 进对局时用 APBWeapon::InitWeapon(FPBWeaponNetworkConfig) 生成枪械。
// ============================================================================

function _pbVarint(n) {
  const out = [];
  let v = Number(n) || 0;
  while (v > 127) { out.push((v & 0x7f) | 0x80); v = Math.floor(v / 128); }
  out.push(v & 0x7f);
  return Buffer.from(out);
}

function _pbTag(field, wire) { return _pbVarint((field << 3) | wire); }

function _pbString(field, str) {
  if (!str) return Buffer.alloc(0);
  const b = Buffer.from(String(str), "utf8");
  return Buffer.concat([_pbTag(field, 2), _pbVarint(b.length), b]);
}

function _pbBytes(field, buf) {
  return Buffer.concat([_pbTag(field, 2), _pbVarint(buf.length), buf]);
}

function _pbInt(field, v) {
  if (!v) return Buffer.alloc(0);   // proto3 默认值 0 不编码
  return Buffer.concat([_pbTag(field, 0), _pbVarint(v)]);
}

function _readVarintAt(buf, i) {
  let shift = 0, val = 0;
  while (i < buf.length) {
    const b = buf[i++];
    val += (b & 0x7f) * Math.pow(2, shift);
    if (!(b & 0x80)) break;
    shift += 7;
  }
  return { value: val, next: i };
}

// 从 UpdateWeaponArchiveV2Request 原始字节里切出每把武器的 WeaponArchive 原始子消息
function extractWeaponArchivesRaw(buf) {
  const weapons = [];
  let roleId = "";
  let i = 0;
  while (i < buf.length) {
    const t = _readVarintAt(buf, i);
    i = t.next;
    const field = Math.floor(t.value / 8);
    const wire = t.value % 8;
    if (wire === 2) {
      const l = _readVarintAt(buf, i);
      i = l.next;
      const end = i + l.value;
      if (end > buf.length) break;
      const sub = buf.slice(i, end);
      i = end;
      if (field === 1) roleId = sub.toString("utf8");
      else if (field === 3) weapons.push(sub);
    } else if (wire === 0) {
      i = _readVarintAt(buf, i).next;
    } else if (wire === 5) {
      i += 4;
    } else if (wire === 1) {
      i += 8;
    } else {
      break;
    }
  }
  return { roleId, weapons };
}

// 取 WeaponArchive 子消息里的 WeaponId（field 1）
function extractWeaponIdFromBlob(blob) {
  try {
    const t = _readVarintAt(blob, 0);
    if (Math.floor(t.value / 8) === 1 && (t.value % 8) === 2) {
      const l = _readVarintAt(blob, t.next);
      return blob.slice(l.next, l.next + l.value).toString("utf8");
    }
  } catch (e) { /* ignore */ }
  return "";
}

// 老数据没有原始 blob 时，用入库的槽位行重建一个 WeaponArchive
function buildWeaponArchiveBlob(weaponId, parts) {
  const chunks = [_pbString(1, weaponId)];
  for (const p of parts) {
    if (!p.PartId) continue;
    chunks.push(_pbBytes(2, Buffer.concat([_pbInt(1, p.SlotId), _pbString(2, p.PartId)])));
  }
  return Buffer.concat(chunks);
}

// 组装 PlayerRoleData.WeaponConfig (field 9)
function buildWeaponConfig(blobs) {
  return Buffer.concat(blobs.map((b) => _pbBytes(1, b)));
}

function WrapJSONMessageAndSerialize(MessageId, RPCPath, ResponseJSON){
  let Root = loadGateProto("Response/JSONResponseWrapper.proto");

  let ResponseWrapperType = Root.lookupType("ProjectBoundary.JSONResponseWrapper");

  let ResponseWrapper = ResponseWrapperType.create({MessageId: MessageId, RPCPath: RPCPath, ErrorCode: 0, JSONMessage: JSON.stringify(ResponseJSON)});
  let ResponsePayload = ResponseWrapperType.encode(ResponseWrapper).finish();
  let ResponseLengthHeader = Buffer.alloc(4);
  ResponseLengthHeader.writeUint32BE(ResponsePayload.length);

  return Buffer.concat([ResponseLengthHeader, ResponsePayload]);
}

const ObjectOptions = {
  Enums: String,  // enums as string names
  longs: String,  // longs as strings (requires long.js)
  defaults: true, // includes default values
  arrays: true,   // populates empty arrays (repeated fields) even if defaults=false
  objects: true,  // populates empty objects (map fields) even if defaults=false
  oneofs: true    // includes virtual oneof fields set to the present field's name);
};

function BuildNotification(Title, Content, Background, LanguageCode, Platform, Timezone){
  return {
    Id: crypto.randomUUID().toString(),
    Title: Title,
    Content: Content,
    Background: Background,
    LanguageCode: LanguageCode,
    Platform: Platform,
    Unknown1: 1,
    Timezone: Timezone,
    Unknown2: 1
  }
}

const PATCHNOTES_4012026_TEXT = "Welcome to the second round of patchnotes! Most of this is bugfix-focused, and those fixes might not even work yet! Fun!\n\nNew Features:\n- PvE Match Support! This should (theoretically) allow you to take on Hard bots, either solo or CoOp! This still has to be hosted, but we might run some at some point!\n- Randomized map selection, from all available Boundary maps!\n- Proper TDM mode setup, first to 75 kills wins, should last 10 min!\n\nBugfixes:\n- HOPEFULLY fixed the 999/999 spawn bug, though we're gonna have to confirm this in a second to see if I actually fixed it or not!\n- Fixed up the logic server a little bit to make it somewhat more reliable, shouldn't crash as often now\n\nThat's it for today, hope y'all enjoy!"

const PATCHNOTES_3312026_TEXT = "Welcome to the first round of patches for Project Rebound!\nNew Features:\n- Basic emulation of the Logic Server. This allows you to see the news (hi), adjust settings, and not have to reboot the game for every match\n- In-Game Medals & Scoring! Go for those headshots :)\nBugfixes:\n- Fixed several bugs causing respawning early to softlock the game. There is still one more bug I'm working out here, but there should already be improvement here.\n- Upgraded to 128 tick servers! This might get reverted if horrific things happen, but for now enjoy 128tick Boundary!\n- Various optimizations to backend tech, should make your matches significantly more stable!"

const ALPHA_TEXT = "Welcome to the Project Rebound Alpha. Please be patient and respectful to me & your fellow playtesters. Matchmaking will prioritize short queues over full matches, so feel free to coordinate in the discord to get games going."

// ══════════════════════════════════════════════════════════════
//  匹配播放列表：PVP 对战 + PVE 人机（模式名必须能对上客户端本地
//  DT_GameModeDefinition：Rush_PVE_Easy / Rush_PVE_Normal / Rush_PVE_Hard）
// ══════════════════════════════════════════════════════════════
const PLAYLISTS_JSON = {
  "PVP": [{
    "Name": "Playtest", "Title": [{ "en": "Playtest" }],
    "Description": [, { "en": "Playtest a very early version of Project Rebound" }],
    "SecondaryDescription": [{ "en": "Please report any bugs to @systemdev in the Boundary discord" }],
    "BigTitle": [{ "en": "Playtest" }],
    "BigDescription": [{ "en": "Playtest a very early version of Project Rebound" }],
    "PlotImage": [{ "zh": "Capture" }, { "en": "Capture" }],
    "LargePlotImage": [{ "zh": "Capture" }, { "en": "Capture" }],
    "GameModeList": ["Purge"], "bHasFilter": false, "bIsLive": true,
    "Priority": 1, "StartTime": 0, "StopTime": 0
  }],
  "PVE": [{
    "Name": "Rush_PVE_Easy", "Title": [{ "en": "Rush (Easy)" }, { "zh": "冲袭（简单）" }],
    "Description": [, { "en": "Co-op Rush against bots (Easy)" }],
    "SecondaryDescription": [{ "en": "Community server PvE" }],
    "BigTitle": [{ "en": "Rush (Easy)" }], "BigDescription": [{ "en": "Co-op Rush against bots (Easy)" }],
    "PlotImage": [{ "zh": "Capture" }, { "en": "Capture" }],
    "LargePlotImage": [{ "zh": "Capture" }, { "en": "Capture" }],
    "GameModeList": ["Rush_PVE_Easy"], "bHasFilter": false, "bIsLive": true,
    "Priority": 2, "StartTime": 0, "StopTime": 0
  }, {
    "Name": "Rush_PVE_Normal", "Title": [{ "en": "Rush (Normal)" }, { "zh": "冲袭（普通）" }],
    "Description": [, { "en": "Co-op Rush against bots (Normal)" }],
    "SecondaryDescription": [{ "en": "Community server PvE" }],
    "BigTitle": [{ "en": "Rush (Normal)" }], "BigDescription": [{ "en": "Co-op Rush against bots (Normal)" }],
    "PlotImage": [{ "zh": "Capture" }, { "en": "Capture" }],
    "LargePlotImage": [{ "zh": "Capture" }, { "en": "Capture" }],
    "GameModeList": ["Rush_PVE_Normal"], "bHasFilter": false, "bIsLive": true,
    "Priority": 3, "StartTime": 0, "StopTime": 0
  }, {
    "Name": "Rush_PVE_Hard", "Title": [{ "en": "Rush (Hard)" }, { "zh": "冲袭（困难）" }],
    "Description": [, { "en": "Co-op Rush against bots (Hard)" }],
    "SecondaryDescription": [{ "en": "Community server PvE" }],
    "BigTitle": [{ "en": "Rush (Hard)" }], "BigDescription": [{ "en": "Co-op Rush against bots (Hard)" }],
    "PlotImage": [{ "zh": "Capture" }, { "en": "Capture" }],
    "LargePlotImage": [{ "zh": "Capture" }, { "en": "Capture" }],
    "GameModeList": ["Rush_PVE_Hard"], "bHasFilter": false, "bIsLive": true,
    "Priority": 4, "StartTime": 0, "StopTime": 0
  }]
};


const TEMP_USER_ID = "76561198211631084"

// 已连接的门服客户端 socket（调试推送用）
const GateSockets = new Set();

// ═══ 调试：向所有门服客户端推送任意消息（P2 黑盒试探协议用）═══
// mode=json: {path, json}  → JSONResponseWrapper
// mode=bin:  {path, hex}   → ResponseWrapper（Message 为原始字节）
app.post("/api/debug/gate-push", (req, res) => {
    const { mode, path: pushPath, json, hex, msgId } = req.body || {};
    if (!pushPath || GateSockets.size === 0) {
        return res.status(400).json({ ok: false, error: "need path and connected gate clients", clients: GateSockets.size });
    }
    let frame;
    const mid = Number(msgId || 0);
    try {
        if (mode === "json") {
            frame = WrapJSONMessageAndSerialize(mid, pushPath, typeof json === "string" ? JSON.parse(json) : json);
        } else {
            const msgBytes = Buffer.from(String(hex || "").replace(/[^0-9a-fA-F]/g, ""), "hex");
            frame = WrapMessageAndSerialize(mid, pushPath, msgBytes);
        }
    } catch (e) {
        return res.status(400).json({ ok: false, error: String(e.message || e) });
    }
    let sent = 0;
    for (const s of GateSockets) {
        try { s.write(frame); sent++; } catch (e) {}
    }
    console.log(`[DEBUG-PUSH] ${mode} ${pushPath} -> ${sent} client(s), ${frame.length}B`);
    res.json({ ok: true, sent, bytes: frame.length, frameHex: frame.toString("hex").slice(0, 512) });
});

function BuildRegionList() {
  return [
    { RegionId: matchmakingUDPServerDiscoveryPayload.servers[0].region_id, RegionName: "us-east1" },
    { RegionId: matchmakingUDPServerDiscoveryPayload.servers[1].region_id, RegionName: "asia-east2" },
  ];
}

let fs = require("fs");

// ══════════════════════════════════════════════════════════════
//  P3/P4：RPC 全量补齐（chat / collector / party 生命周期 / gameplay /
//  store / challenge / redeem / account / feedback / 局内资产 / DGS /
//  v1 旧版与内部方法）。
//  证据：RE/out/proto_schema_strings.txt（客户端 exe UTF-16 schema 字符串，
//  字段名可见、字段号未证实）+ captures/gate_matchmaking.log（真实会话）。
//  原则（与 StartUnityMatchmaking 的 Payload?. 同款防御）：
//  - 响应字段号未证实 → 空正文回执（proto3 默认值），绝不猜字段号；
//  - 请求字段一律 ?. 防御（多数请求体无 schema，不做 decode）；
//  - 有真实语义的（解锁/签到/挑战/组队/频道）维护状态机；
//  - 每路落 console 日志，请求 hex 已由 gate_matchmaking.log 全量留档，
//    schema 逆向落地后即可回填正文。
// ══════════════════════════════════════════════════════════════
const P34_EMPTY = Buffer.alloc(0);
const P34_ChatRooms = new Map();          // roomId -> { members:Set, messages:[] }
const P34_Parties = new Map();            // partyId -> { leader, members:Set, invites:Set }
const P34_SignIns = new Map();            // sid -> { lastDay, streak, total }
const P34_ChallengeProgress = new Map();  // sid -> { groups: Map(groupId -> {trigger, progress}) }
const P34_RedeemedCodes = new Map();      // code -> { sid, at }
const P34_Feedbacks = [];                 // { at, sid, kind, bytes }
const P34_JoinEvents = [];                // gameplay.PlayerJoinMatch 最近事件

function P34_today() { return new Date().toISOString().slice(0, 10); }
function P34_hexSample(bytes, max = 96) {
  const hex = Buffer.from(bytes || P34_EMPTY).toString('hex');
  return hex.length > max ? hex.slice(0, max) + '…' : hex;
}
function P34_collectorLine(RPCPath, bytes) {
  try {
    fs.appendFileSync(path.join(__dirname, 'captures', 'collector-events.log'),
      JSON.stringify({ t: Date.now(), path: RPCPath, len: (bytes || P34_EMPTY).length, hex: P34_hexSample(bytes, 512) }) + "\n");
  } catch (e) { /* 日志失败不影响回执 */ }
}

// 每路一个 handler：(sid, bytes) -> 响应正文 Buffer。
const P34_RPC = new Map();

// ── chat.chat（7）：频道/成员/消息（内存态；*Resp 字段号未证实 → 空回执）──
P34_RPC.set('/chat.chat/Create', (sid, bytes) => {
  const roomId = crypto.randomUUID();
  P34_ChatRooms.set(roomId, { id: roomId, owner: sid, members: new Set([sid]), messages: [] });
  console.log(`[CHAT] create room=${roomId} owner=${sid} req=${bytes.length}B`);
  // chat.CreateResp（exe serializer 0x9de870）：1 string roomId（UTF-8 verify 名 chat.CreateResp.roomId）/ 2 int32
  return P34_encode('chat.CreateResp', { roomId });
});
P34_RPC.set('/chat.chat/Join', (sid, bytes) => {
  console.log(`[CHAT] join sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});
P34_RPC.set('/chat.chat/Leave', (sid, bytes) => {
  console.log(`[CHAT] leave sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});
P34_RPC.set('/chat.chat/AddMember', (sid, bytes) => {
  console.log(`[CHAT] addMember sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});
P34_RPC.set('/chat.chat/RemoveMember', (sid, bytes) => {
  console.log(`[CHAT] removeMember sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});
P34_RPC.set('/chat.chat/QueryJoined', (sid, bytes) => {
  // 查询自己加入的频道（QueryJoined 无 Req schema 字符串 → 以 connection 身份为准）
  const joined = [...P34_ChatRooms.values()].filter(r => r.members.has(sid)).map(r => r.id);
  console.log(`[CHAT] queryJoined sid=${sid} joined=${joined.length}`);
  return P34_EMPTY; // *Resp 字段号未证实
});
P34_RPC.set('/chat.chat/SendChatMessage', (sid, bytes) => {
  // SendChatMessageReq（exe serializer 0x9df8c0）：1 roomId(string)，2 chatMessage(chat.ChatMessage)
  const roomId = P34_strField(bytes, 1);
  const rawMsg = P34_bytesField(bytes, 2);
  let chatMessage = null;
  if (rawMsg && rawMsg.length) {
    try {
      const m = responseCodec.decodeMessage('chat.ChatMessage', rawMsg);
      chatMessage = {
        senderName: m.senderName || sid,
        content: m.content || '',
        sendDate: m.sendDate || new Date().toISOString(),
      };
      const room = P34_ChatRooms.get(roomId);
      if (room) room.messages.push(chatMessage);
    } catch (e) { console.log(`[CHAT] sendMessage decode failed: ${e.message}`); }
  }
  console.log(`[CHAT] sendMessage sid=${sid} room=${roomId || "?"} req=${bytes.length}B chatMessage=${chatMessage ? "yes" : "no"}`);
  // SendChatMessageResp（exe serializer 0x9dfd50）：1 int32 / 2 chat.ChatMessage{1 senderName,2 content,3 sendDate}
  return P34_encode('chat.SendChatMessageResp', { chatMessage });
});

// ── collector.Collector（2）：遥测（只留档，不回传数据）──
P34_RPC.set('/collector.Collector/LogClientEvent', (sid, bytes) => {
  P34_collectorLine('/collector.Collector/LogClientEvent', bytes);
  return P34_EMPTY;
});
P34_RPC.set('/collector.Collector/LogGameEvent', (sid, bytes) => {
  P34_collectorLine('/collector.Collector/LogGameEvent', bytes);
  return P34_EMPTY;
});

// ── best-effort 请求字段读取：字段号按 proto_schema_strings.txt 的字段声明序推断
//    （单字段消息必为 1；多字段按出现序 1,2,3…）。只用于读请求做状态机，
//    响应仍为空回执，绝不把推断字段号用于编码回包。──
function P34_strField(bytes, fieldNo) {
  try {
    const reader = new protobuf.Reader(bytes);
    while (reader.pos < reader.len) {
      const tag = reader.uint32();
      const field = tag >>> 3, wire = tag & 7;
      if (wire === 2) {
        const s = reader.string();
        if (field === fieldNo) return s;
      } else if (wire === 0) { reader.uint64(); }
      else if (wire === 1) { reader.fixed64(); }
      else if (wire === 5) { reader.fixed32(); }
      else { break; }
    }
  } catch (e) { /* 解不出当空 */ }
  return "";
}
function P34_strFieldAll(bytes, fieldNo) {
  const out = [];
  try {
    const reader = new protobuf.Reader(bytes);
    while (reader.pos < reader.len) {
      const tag = reader.uint32();
      const field = tag >>> 3, wire = tag & 7;
      if (wire === 2) {
        const s = reader.string();
        if (field === fieldNo) out.push(s);
      } else if (wire === 0) { reader.uint64(); }
      else if (wire === 1) { reader.fixed64(); }
      else if (wire === 5) { reader.fixed32(); }
      else { break; }
    }
  } catch (e) { /* 解不出当空 */ }
  return out;
}
// 取某个 length-delimited 字段的原始字节（best-effort；仅用于读请求）。
function P34_bytesField(bytes, fieldNo) {
  try {
    const reader = new protobuf.Reader(bytes);
    while (reader.pos < reader.len) {
      const tag = reader.uint32();
      const field = tag >>> 3, wire = tag & 7;
      if (wire === 2) {
        const len = reader.uint32();
        const start = reader.pos;
        const end = start + len;
        if (field === fieldNo) return Buffer.from(bytes.subarray(start, end));
        reader.pos = end;
      } else if (wire === 0) { reader.uint64(); }
      else if (wire === 1) { reader.fixed64(); }
      else if (wire === 5) { reader.fixed32(); }
      else { break; }
    }
  } catch (e) { /* 解不出当空 */ }
  return null;
}

// P34 响应体统一走 response-codec.js（字段号来自 exe 已确证 schema，见 schema_response_fields.json）。
function P34_encode(messageName, obj) {
  try { return responseCodec.encodeMessage(messageName, obj || {}); }
  catch (e) { console.log(`[P34] encode failed ${messageName}: ${e.message}`); return P34_EMPTY; }
}

// party.PartyInfo（exe serializer 0xa0d1f0）：
//   1 partyId / 2 PartyConfig{1 int32} / 3 leaderId / 4 repeated PartyMember / 5,6 int32
function P34_partyInfo(p) {
  return {
    partyId: p.id,
    leaderId: p.leader || '',
    members: [...p.members].map(uid => ({ userId: uid })),
  };
}

// DT_StoreProduct 行 -> store.Product（exe serializer 0xa16320）：1 id / 2 repeated PaymentMethod / 3 bool。
// 字段号已确证；PaymentMethod 的 CurrencyType 枚举数值未从 exe 确证 → 只回 id 与 bIsDisplay(True/False)。
function P34_armoryProducts() {
  const rows = P34_defs('DT_StoreProduct');
  return Object.keys(rows).map(id => ({ id, f3: String(rows[id].bIsDisplay).toLowerCase() === 'true' }));
}

function P34_ensureParty(partyId) {
  if (!P34_Parties.has(partyId)) {
    P34_Parties.set(partyId, { id: partyId, leader: "", members: new Set(), invites: new Set(), createdAt: Date.now() });
  }
  return P34_Parties.get(partyId);
}

// ── party.party 生命周期（7）：AcceptInvitation/Join/Kick/Leave/Promote/
//    RejectInvitation/SendInvitation。请求字段按 schema strings 推断：
//    JoinReq{partyId=1} LeaveReq{partyId=1} KickReq{partyId=1,targetMemberId=2}
//    PromoteReq{partyId=1,targetMemberId=2} AcceptInvitationReq{partyId=1}
//    RejectInvitationReq{invitorId=1} SendInvitationReq{partyId=1,recipientId=2} ──
P34_RPC.set('/party.party/Join', (sid, bytes) => {
  const partyId = P34_strField(bytes, 1);
  const p = P34_ensureParty(partyId || '(missing)');
  p.members.add(sid);
  if (!p.leader) p.leader = sid;
  console.log(`[PARTY] join sid=${sid} party=${partyId || "?"} members=${p.members.size}`);
  // party.JoinResp（exe serializer 0xa0c200）：1 int32 / 2 party.PartyInfo
  return P34_encode('party.JoinResp', { party: P34_partyInfo(p) });
});
P34_RPC.set('/party.party/Leave', (sid, bytes) => {
  const partyId = P34_strField(bytes, 1);
  const p = P34_Parties.get(partyId);
  if (p) {
    p.members.delete(sid);
    if (p.leader === sid) {
      const next = [...p.members][0] || "";
      p.leader = next;
    }
    if (p.members.size === 0) P34_Parties.delete(partyId);
    console.log(`[PARTY] leave sid=${sid} party=${partyId} left=${p.members.size} leader=${p.leader || "-"}`);
  } else {
    console.log(`[PARTY] leave sid=${sid} party=${partyId || "?"} (unknown party)`);
  }
  return P34_EMPTY;
});
P34_RPC.set('/party.party/Kick', (sid, bytes) => {
  const partyId = P34_strField(bytes, 1);
  const target = P34_strField(bytes, 2);
  const p = P34_Parties.get(partyId);
  if (p && target) p.members.delete(target);
  console.log(`[PARTY] kick sid=${sid} party=${partyId || "?"} target=${target || "?"}`);
  return P34_EMPTY;
});
P34_RPC.set('/party.party/Promote', (sid, bytes) => {
  const partyId = P34_strField(bytes, 1);
  const target = P34_strField(bytes, 2);
  const p = P34_Parties.get(partyId);
  if (p && target) { p.leader = target; p.members.add(target); }
  console.log(`[PARTY] promote sid=${sid} party=${partyId || "?"} target=${target || "?"} leader=${p ? p.leader : "-"}`);
  return P34_EMPTY;
});
P34_RPC.set('/party.party/AcceptInvitation', (sid, bytes) => {
  const partyId = P34_strField(bytes, 1);
  const p = P34_ensureParty(partyId || '(missing)');
  p.members.add(sid); p.invites.delete(sid);
  console.log(`[PARTY] acceptInvitation sid=${sid} party=${partyId || "?"} members=${p.members.size}`);
  return P34_EMPTY;
});
P34_RPC.set('/party.party/RejectInvitation', (sid, bytes) => {
  const invitorId = P34_strField(bytes, 1);
  console.log(`[PARTY] rejectInvitation sid=${sid} invitor=${invitorId || "?"}`);
  return P34_EMPTY;
});
P34_RPC.set('/party.party/SendInvitation', (sid, bytes) => {
  const partyId = P34_strField(bytes, 1);
  const recipientId = P34_strField(bytes, 2);
  const p = P34_ensureParty(partyId || '(missing)');
  if (recipientId) p.invites.add(recipientId);
  if (!p.leader) p.leader = sid;
  console.log(`[PARTY] sendInvitation sid=${sid} party=${partyId || "?"} recipient=${recipientId || "?"}`);
  return P34_EMPTY;
});

// ── mission.Mission 签到/日常刷新（2）──
P34_RPC.set('/mission.Mission/SignIn', (sid) => {
  // SignInReq 无字段；以 connection 身份记每日签到（内存态，重启清零）。
  const today = P34_today();
  const rec = P34_SignIns.get(sid) || { lastDay: "", streak: 0, total: 0 };
  if (rec.lastDay !== today) {
    const yesterday = new Date(Date.now() - 86400000).toISOString().slice(0, 10);
    rec.streak = rec.lastDay === yesterday ? rec.streak + 1 : 1;
    rec.lastDay = today;
    rec.total += 1;
    P34_SignIns.set(sid, rec);
  }
  console.log(`[SIGNIN] sid=${sid} day=${today} streak=${rec.streak} total=${rec.total}`);
  return P34_EMPTY;
});
P34_RPC.set('/mission.Mission/RefreshDailyActivity', (sid, bytes) => {
  // RefreshDailyActivityReq{questID=1} → Resp{newQuestID,oldQuestID}（字段号未证实 → 空回执）
  const questID = P34_strField(bytes, 1);
  console.log(`[DAILY] refresh sid=${sid} questID=${questID || "?"} hex=${P34_hexSample(bytes)}`);
  // mission.RefreshDailyActivityResp（exe serializer 0x9ff670）：
  //   1 int32 / 2 newQuestID / 3 oldQuestID / 4 int32
  // 无任务轮换表 → 新旧任务都回请求的 questID；字段号/线型按 exe 确证。
  return P34_encode('mission.RefreshDailyActivityResp', { newQuestID: questID, oldQuestID: questID });
});

// ── definitions 懒加载（dt-export 已补 149 张；缺表 → 空表，逻辑照常跑）──
const P34_defCache = new Map();
function P34_defs(name) {
  if (P34_defCache.has(name)) return P34_defCache.get(name);
  let rows = {};
  try {
    const j = JSON.parse(fs.readFileSync(path.join(__dirname, 'game', 'definitions', name + '.json'), 'utf8'));
    rows = j[0]['Rows'] || {};
  } catch (e) { rows = {}; }
  P34_defCache.set(name, rows);
  return rows;
}
// RewardItemList 形如 ("FIXER_RU-SAIGA12","PEACE_...") 的字符串 → id 数组
function P34_rewardIds(row) {
  const out = [];
  const raw = row && row.RewardItemList;
  if (typeof raw === 'string') {
    const re = /"([^"]+)"/g;
    let m; while ((m = re.exec(raw))) out.push(m[1]);
  } else if (Array.isArray(raw)) {
    for (const x of raw) if (typeof x === 'string') out.push(x);
  }
  return out;
}
// 商城购买：DT_StoreProduct.RewardItemList → 武器解锁（Unlocks 表）。
// 响应 schema 字段号未证实 → 空回执；逻辑真实落库（表到位即活）。
function P34_purchase(sid, bytes, kind) {
  const productId = P34_strField(bytes, 1);
  const rows = P34_defs('DT_StoreProduct');
  const row = rows[productId];
  const rewards = P34_rewardIds(row);
  let unlocked = 0;
  try {
    const db = progress.getDb();
    for (const rid of rewards) {
      const wid = progress.stripRolePrefix(rid);
      if (progress.getWeaponDef(wid) || progress.getWeaponDef(rid)) {
        db.prepare('INSERT OR IGNORE INTO Unlocks (SteamId64, WeaponId, UnlockedAt) VALUES (?, ?, ?)')
          .run(sid, wid, Date.now());
        unlocked++;
      }
    }
  } catch (e) { console.log(`[STORE] unlock failed: ${e.message}`); }
  console.log(`[STORE] ${kind} sid=${sid} product=${productId || "?"} known=${row ? "yes" : "no"} rewardIds=${rewards.length} unlocked=${unlocked}`);
  return { productId, rewards, unlocked };
}

// ── store.Store（4）：军械库/黑市 查询+购买。DT_StoreProduct 190 行已就位；
//    Query* 响应 schema 字段号未证实 → 空回执（数据侧已可读）。──
P34_RPC.set('/store.Store/QueryArmory', (sid) => {
  const n = Object.keys(P34_defs('DT_StoreProduct')).length;
  const products = P34_armoryProducts();
  console.log(`[STORE] queryArmory sid=${sid} DT_StoreProduct=${n} products=${products.length}`);
  // QueryArmoryResponse（exe serializer 0xa170a0）：1 int32 / 2 repeated store.Product
  return P34_encode('store.QueryArmoryResponse', { products });
});
P34_RPC.set('/store.Store/PurchaseInArmory', (sid, bytes) => {
  P34_purchase(sid, bytes, 'purchaseInArmory');
  return P34_EMPTY;
});
P34_RPC.set('/store.Store/QueryPersonalBlackMarket', (sid) => {
  console.log(`[STORE] queryPersonalBlackMarket sid=${sid} (BlackMarketProduct.pool 字段号未证实 → 空回执)`);
  return P34_EMPTY;
});
P34_RPC.set('/store.Store/PurchaseInBlackMarket', (sid, bytes) => {
  P34_purchase(sid, bytes, 'purchaseInBlackMarket');
  return P34_EMPTY;
});

// ── gameplay.Gameplay（4）：进局登记 + 最近对局/队友（数据在 MatchRecords /
//    P34_JoinEvents；Query*Resp 字段号未证实 → 空回执 + 日志留档）。──
P34_RPC.set('/gameplay.Gameplay/PlayerJoinMatch', (sid, bytes) => {
  const userId = P34_strField(bytes, 1) || sid;
  P34_JoinEvents.push({ at: Date.now(), sid, userId });
  if (P34_JoinEvents.length > 200) P34_JoinEvents.shift();
  console.log(`[GAMEPLAY] playerJoinMatch sid=${sid} userId=${userId} events=${P34_JoinEvents.length}`);
  return P34_EMPTY;
});
P34_RPC.set('/gameplay.Gameplay/QueryLastMatchData', (sid) => {
  let rows = [];
  try { rows = progress.getRecentMatches(sid, 1); } catch (e) {}
  const last = rows[0];
  console.log(`[GAMEPLAY] queryLastMatchData sid=${sid} -> ${last ? (last.MatchId + " " + last.Result + " k=" + last.Kills) : "none"} (Resp schema 未证实 → 空回执)`);
  return P34_EMPTY;
});
P34_RPC.set('/gameplay.Gameplay/QueryRecentMatch', (sid) => {
  let rows = [];
  try { rows = progress.getRecentMatches(sid, 10); } catch (e) {}
  console.log(`[GAMEPLAY] queryRecentMatch sid=${sid} -> ${rows.length} record(s)`);
  return P34_EMPTY;
});
P34_RPC.set('/gameplay.Gameplay/QueryRecentPlayer', (sid) => {
  const recent = P34_JoinEvents.slice(-10).map(e => e.userId);
  console.log(`[GAMEPLAY] queryRecentPlayer sid=${sid} events=${P34_JoinEvents.length} sample=${recent.slice(0, 3).join(",")}`);
  return P34_EMPTY;
});

// ── challenge.Challenge（2）：挑战组进度（DT_Challenges 320 行 / DT_ChallengeSets
//    319 行已就位；*Resp 字段号未证实 → 空回执 + 状态骨架）。──
P34_RPC.set('/challenge.Challenge/GetChallengeGroupsProgress', (sid) => {
  const defs = Object.keys(P34_defs('DT_Challenges')).length;
  const sets = Object.keys(P34_defs('DT_ChallengeSets')).length;
  const mine = P34_ChallengeProgress.get(sid);
  console.log(`[CHALLENGE] getGroupsProgress sid=${sid} defs=${defs} sets=${sets} trackedGroups=${mine ? mine.groups.size : 0}`);
  return P34_EMPTY;
});
P34_RPC.set('/challenge.Challenge/UpdateChallengeGroups', (sid, bytes) => {
  // UpdateChallengeGroupsReq（exe serializer 0x9dc9e0）：1 repeated EventInfo, 2 string userId
  const userId = P34_strField(bytes, 2) || sid;
  if (!P34_ChallengeProgress.has(sid)) P34_ChallengeProgress.set(sid, { groups: new Map(), updatedAt: Date.now() });
  const st = P34_ChallengeProgress.get(sid);
  st.updatedAt = Date.now();
  console.log(`[CHALLENGE] updateGroups sid=${sid} userId=${userId} at=${new Date(st.updatedAt).toISOString()}`);
  return P34_EMPTY;
});

// ── redeem.Redeem（2）：PSN 校验 + 兑换码。──
P34_RPC.set('/redeem.Redeem/CheckVCFromPSN', (sid, bytes) => {
  console.log(`[REDEEM] checkVCFromPSN sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});
P34_RPC.set('/redeem.Redeem/UseRedeemCode', (sid, bytes) => {
  // UseReq{code=1} → 若 code 命中 DT_StoreProduct 行则发奖（RewardItemList → 解锁）；
  // 同一码记录已用（幂等）。UseResp{Item{id}} 字段号未证实 → 空回执。
  const code = P34_strField(bytes, 1);
  if (code) P34_RedeemedCodes.set(code, { sid, at: Date.now() });
  const redeemed = P34_purchase(sid, bytes, 'useRedeemCode');
  console.log(`[REDEEM] useRedeemCode sid=${sid} code=${code || "?"} usedTotal=${P34_RedeemedCodes.size}`);
  // redeem.UseResp（exe serializer 0xa14b30）：1 int32 / 2 repeated redeem.Item{1 id}
  return P34_encode('redeem.UseResp', { items: ((redeemed && redeemed.rewards) || []).map(id => ({ id })) });
});

// ── account.InternalAccount（2）：AceId / UserId 映射（无真实账号库 → 留档回执）。──
P34_RPC.set('/account.InternalAccount/GetAceId', (sid, bytes) => {
  // GetAceIdReq{userIds=1 repeated}
  const ids = P34_strFieldAll(bytes, 1);
  console.log(`[ACCOUNT] getAceId sid=${sid} userIds=${ids.length}${ids.length ? " [" + ids.slice(0, 3).join(",") + "]" : ""}`);
  // account.GetAceIdResp（exe serializer 0x9d0590）：1 repeated string aceIds / 2 int32；userId->aceId 无映射库 → 恒等映射
  return P34_encode('account.GetAceIdResp', { aceIds: ids });
});
P34_RPC.set('/account.InternalAccount/GetUserId', (sid, bytes) => {
  // GetUserIdReq{accountIds=1 repeated}
  const ids = P34_strFieldAll(bytes, 1);
  console.log(`[ACCOUNT] getUserId sid=${sid} accountIds=${ids.length}${ids.length ? " [" + ids.slice(0, 3).join(",") + "]" : ""}`);
  // account.GetUserIdResp（exe serializer 0x9d0e00）：1 int32 / 2 repeated AccountUserIdMapping{1 accountId,2 userId}
  return P34_encode('account.GetUserIdResp', { mappings: ids.map(id => ({ accountId: id, userId: id })) });
});

// ── feedback.feedback（2）：反馈/举报（留档内存 + 日志；*Resp 字段号未证实 → 空回执）。──
P34_RPC.set('/feedback.feedback/Create', (sid, bytes) => {
  // CreateReq{title=1, content=2, context=3}
  const title = P34_strField(bytes, 1);
  const content = P34_strField(bytes, 2);
  const context = P34_strField(bytes, 3);
  P34_Feedbacks.push({ at: Date.now(), sid, kind: 'feedback', title, content: content.slice(0, 500), context: context.slice(0, 200) });
  console.log(`[FEEDBACK] create sid=${sid} title=${JSON.stringify(title.slice(0, 60))} contentLen=${content.length} total=${P34_Feedbacks.length}`);
  return P34_EMPTY;
});
P34_RPC.set('/feedback.feedback/CreateReport', (sid, bytes) => {
  // CreateReportReq{complainedUserId=1, content=2}
  const complained = P34_strField(bytes, 1);
  const content = P34_strField(bytes, 2);
  P34_Feedbacks.push({ at: Date.now(), sid, kind: 'report', complainedUserId: complained, content: content.slice(0, 500) });
  console.log(`[FEEDBACK] createReport sid=${sid} complained=${complained || "?"} contentLen=${content.length} total=${P34_Feedbacks.length}`);
  return P34_EMPTY;
});

// ── assets.Assets 剩余面（5）：v1 旧版三路 + InternalUnlockAll + QueryAssetsInMatch。
//    v1 已被 V2 取代（客户端现用 GetPlayerArchiveV2/UpdateRoleArchiveV2/UpdateWeaponArchiveV2）
//    → 空回执保应答；InternalUnlockAll 真解锁；QueryAssetsInMatch 空回执 + 计数日志。──
P34_RPC.set('/assets.Assets/GetPlayerArchive', (sid, bytes) => {
  console.log(`[ASSETS] GetPlayerArchive(v1 legacy) sid=${sid} req=${bytes.length}B → 空回执（V2 在用）`);
  return P34_EMPTY;
});
P34_RPC.set('/assets.Assets/UpdateRoleArchive', (sid, bytes) => {
  console.log(`[ASSETS] UpdateRoleArchive(v1 legacy) sid=${sid} req=${bytes.length}B → 空回执（V2 在用）`);
  return P34_EMPTY;
});
P34_RPC.set('/assets.Assets/UpdateWeaponArchive', (sid, bytes) => {
  console.log(`[ASSETS] UpdateWeaponArchive(v1 legacy) sid=${sid} req=${bytes.length}B → 空回执（V2 在用）`);
  return P34_EMPTY;
});
P34_RPC.set('/assets.Assets/InternalUnlockAll', (sid) => {
  let newly = 0;
  try {
    const db = progress.getDb();
    const now = Date.now();
    for (const w of progress.getWeaponList()) {
      const r = db.prepare('INSERT OR IGNORE INTO Unlocks (SteamId64, WeaponId, UnlockedAt) VALUES (?, ?, ?)').run(sid, w.id, now);
      if (r.changes) newly++;
    }
  } catch (e) { console.log(`[ASSETS] internalUnlockAll failed: ${e.message}`); }
  console.log(`[ASSETS] internalUnlockAll sid=${sid} newly=${newly} totalWeapons=${progress.getWeaponList().length}`);
  return P34_EMPTY;
});
P34_RPC.set('/assets.Assets/QueryAssetsInMatch', (sid, bytes) => {
  // QueryAssetsInMatchReq{userId=1} → Resp{userId, ...items}（字段号未证实 → 空回执）
  const userId = P34_strField(bytes, 1) || sid;
  console.log(`[ASSETS] queryAssetsInMatch sid=${sid} userId=${userId} items=${WEAPON_IDS.length + PART_IDS.length}`);
  // QueryAssetsInMatchResp（exe serializer 0x9d4780）：1 userId / 2 repeated AvailableCharacterEquipment / 3 int32
  return P34_encode('assets.QueryAssetsInMatchResp', { userId });
});

// ── mission.Mission 内部方法（2）：任务/登录活动改写（运营面，留档回执）。──
P34_RPC.set('/mission.Mission/InternalAddOrModifyMission', (sid, bytes) => {
  console.log(`[MISSION] internalAddOrModifyMission sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});
P34_RPC.set('/mission.Mission/InternalModifyLoginActivity', (sid, bytes) => {
  console.log(`[MISSION] internalModifyLoginActivity sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});

// ── playerdata.PlayerDataClient 剩余面（4）：DGS 上报 + Internal 三件套。
//    GetDataStatisticsInfoForDGS 与 GetDataStatisticsInfo 同族 → 复用其响应 schema
//    （StatusCode=0 + Datapoints 空）；Internal* 留档空回执。──
P34_RPC.set('/playerdata.PlayerDataClient/GetDataStatisticsInfoForDGS', (sid, bytes) => {
  try {
    const Root = loadGateProto("Response/GetDataStatisticsInfoResponse.proto");
    const T = Root.lookupType("ProjectBoundary.GetDataStatisticsInfoResponse");
    console.log(`[PLAYERDATA] getDataStatisticsInfoForDGS sid=${sid} req=${bytes.length}B → StatusCode=0 Datapoints=[]`);
    return T.encode(T.create({ StatusCode: 0, Datapoints: [] })).finish();
  } catch (e) {
    console.log(`[PLAYERDATA] ForDGS encode failed: ${e.message}`);
    return P34_EMPTY;
  }
});
P34_RPC.set('/playerdata.PlayerDataClient/InternalAdd', (sid, bytes) => {
  console.log(`[PLAYERDATA] internalAdd sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});
P34_RPC.set('/playerdata.PlayerDataClient/InternalBatchAdd', (sid, bytes) => {
  console.log(`[PLAYERDATA] internalBatchAdd sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});
P34_RPC.set('/playerdata.PlayerDataClient/InternalSet', (sid, bytes) => {
  console.log(`[PLAYERDATA] internalSet sid=${sid} req=${bytes.length}B hex=${P34_hexSample(bytes)}`);
  return P34_EMPTY;
});

function handleP34(RPCPath, MessageBytes, socket, MessageId) {
  const sid = lastPlayerId || "unknown";
  const bytes = MessageBytes || P34_EMPTY;
  const handler = P34_RPC.get(RPCPath);
  let body = P34_EMPTY;
  if (handler) {
    try {
      body = handler(sid, bytes) || P34_EMPTY;
    } catch (e) {
      // handler 异常不得杀死连接：回空正文并留日志。
      console.log(`[P34] handler failed ${RPCPath}: ${e.message}`);
      body = P34_EMPTY;
    }
  } else {
    console.log(`[P34] unhandled path ${RPCPath}`);
  }
  socket.write(WrapMessageAndSerialize(MessageId, RPCPath, body));
}

const server = net.createServer((socket) => {
  // mock 先登录再连接门服。在线状态随连接保存，后续登录不应改变已有连接的玩家。
  const presenceUserId = ForcedPlayerId || lastPlayerId;
  let PartyPresence = "InMatching";
  GateSockets.add(socket);
  socket.on('close', () => GateSockets.delete(socket));
  console.log('\n=== Client connected ===');
  console.log(`From: ${socket.remoteAddress}:${socket.remotePort}\n`);

  const receive = frameReader(data => {
      if (data.length === 6 && data.readUInt16BE(4) === 0x2f2f) {
        socket.write(data);
        return;
      }

      let Root = loadGateProto("Request/RequestWrapper.proto");
      const RequestWrapperType = Root.lookupType("ProjectBoundary.RequestWrapper");
      const RequestWrapper = RequestWrapperType.decode(new protobuf.Reader(data.subarray(4)));
      const RequestObj = RequestWrapperType.toObject(RequestWrapper, ObjectOptions);

      const MessageId = RequestObj.MessageId;
      const RPCPath = RequestObj.RPCPath;
      const MessageBytes = RequestObj.Message;

      // ── P2 抓包：把匹配相关 RPC 的原始字节落盘，供协议还原 ──
      if (RPCPath) {
        try {
          const hex = Buffer.from(MessageBytes || []).toString('hex');
          require('fs').appendFileSync(
            path.join(__dirname, 'captures', 'gate_matchmaking.log'),
            JSON.stringify({ t: Date.now(), path: RPCPath, msgId: MessageId,
                             len: (MessageBytes || []).length,
                             hex: hex.length > 8192 ? hex.slice(0, 8192) + '...(truncated)' : hex }) + "\n");
        } catch (e) {}
      }


      if(RPCPath === "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJzdWIiOiIxMjM0NTY3ODkwIiwibmFtZSI6IkpvaG4gRG9lIiwiYWRtaW4iOnRydWUsImlhdCI6MTUxNjIzOTAyMn0.KMUFsIDTnFmyG3nMiGM6H9FNFUROf3wh7SmqJp-QV30"){
        //console.log("[RECV] Handshake!");

        socket.write(data);
      }
      else if(RPCPath === "/assets.Assets/UpdateRoleArchiveV2"){
        //console.log("[RECV] Update Role Archive V2!");
        
        //console.log(data.toString("hex"));

        Root = loadGateProto("Response/UpdateRoleArchiveV2.proto");

        let UpdateRoleArchiveV2Type = Root.lookupType("ProjectBoundary.UpdateRoleArchiveV2Response");

        let UpdateRoleArchiveV2 = UpdateRoleArchiveV2Type.create({StatusCode: 0});

        let ResponseBytes = UpdateRoleArchiveV2Type.encode(UpdateRoleArchiveV2).finish();

        console.log(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes).toString("hex"));

        socket.write(data);
      }
      else if(RPCPath === "/assets.Assets/UpdateWeaponArchiveV2"){
        console.log("[RECV] Update Weapon Archive V2! len=" + MessageBytes.length);

        // 解析并保存改枪配置
        try {
          const ReqRoot = loadGateProto("Request/UpdateWeaponArchiveV2Request.proto");
          const ReqType = ReqRoot.lookupType("ProjectBoundary.UpdateWeaponArchiveV2Request");
          const req = ReqType.toObject(ReqType.decode(MessageBytes), ObjectOptions);
          const weapons = req.Weapons || [];
          console.log("[WEAPON-ARCHIVE] playerId=" + (req.PlayerId || "?") + " weapons=" + weapons.length);

          const sid = lastPlayerId || "unknown";
          const db = progress.getDb();
          const now = Date.now();
          let savedSlots = 0;

          // 同时保存每把武器的原始子消息字节：回放 GetPlayerArchiveV2 时
          // 原样塞进 WeaponConfig(field 9)，保真度最高（不丢 Origin 等字段）
          try {
            const raw = extractWeaponArchivesRaw(Buffer.from(MessageBytes));
            const roleForBlob = req.PlayerId || raw.roleId || "UNKNOWN";
            let savedBlobs = 0;
            for (const blob of raw.weapons) {
              const blobWid = extractWeaponIdFromBlob(blob);
              if (!blobWid) continue;
              db.prepare(`INSERT OR REPLACE INTO WeaponArchiveBlobs
                  (SteamId64, RoleId, WeaponId, Blob, UpdatedAt)
                  VALUES (?, ?, ?, ?, ?)`)
                .run(sid, roleForBlob, blobWid, blob, now);
              savedBlobs++;
            }
            console.log("[WEAPON-ARCHIVE] raw blobs saved: " + savedBlobs +
                        " (role=" + roleForBlob + ")");
          } catch (e) {
            console.log("[WEAPON-ARCHIVE] raw blob save failed: " + e.message);
          }

          for (const w of weapons) {
            const wid = w.WeaponId || "";
            const parts = w.Parts || [];
            for (const p of parts) {
              const slot = p.SlotId || 0;
              const partId = p.PartId || "";
              const kind = (p.Origin && p.Origin.Kind) || "";
              const orig = (p.Origin && p.Origin.OriginalPartId) || "";
              db.prepare(`INSERT OR REPLACE INTO WeaponArchives
                  (SteamId64, WeaponId, SlotId, PartId, OriginKind, OriginPart, UpdatedAt)
                  VALUES (?, ?, ?, ?, ?, ?, ?)`)
                .run(sid, wid, slot, partId, kind, orig, now);
              savedSlots++;
            }
            console.log("[WEAPON-ARCHIVE] " + wid + " -> " +
                        parts.map(p => p.SlotId + ":" + (p.PartId || "(空)")).join(", "));
          }
          console.log("[WEAPON-ARCHIVE] saved " + savedSlots + " slots for " + sid);
        } catch (e) {
          console.log("[WEAPON-ARCHIVE] parse/save failed: " + e.message);
        }

        Root = loadGateProto("Response/UpdateRoleArchiveV2.proto");

        let UpdateRoleArchiveV2Type = Root.lookupType("ProjectBoundary.UpdateRoleArchiveV2Response");

        let UpdateRoleArchiveV2 = UpdateRoleArchiveV2Type.create({StatusCode: 0});

        let ResponseBytes = UpdateRoleArchiveV2Type.encode(UpdateRoleArchiveV2).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }

      else if(RPCPath === "/assets.Assets/GetPlayerArchiveV2"){
        console.log("[RECV] Player Archive V2!");

        console.log(data.toString("hex"));

        Root = loadGateProto("Request/GetPlayerArchiveV2Request.proto");

        let PlayerArchiveV2RequestType = Root.lookupType("ProjectBoundary.GetPlayerArchiveV2Request");

        let PlayerArchiveV2Request = PlayerArchiveV2RequestType.decode(MessageBytes);

        let PlayerArchiveV2RequestObj = PlayerArchiveV2RequestType.toObject(PlayerArchiveV2Request, ObjectOptions);

        // 按角色读取装备（每个角色一套，存在 RoleLoadouts 表）
        let ResponseObj = {PlayerRoleDatas: [], PlayerLevel: 0};

        for(let RoleID of PlayerArchiveV2RequestObj.RoleIDs){
          let roleLoadout = {
            PrimaryWeapon: "None", SecondaryWeapon: "None", MeleeWeapon: "None",
            LeftPylon: "None", RightPylon: "None", MobilityModule: "None"
          };
          try {
            if (lastPlayerId) {
              const row = progress.getRoleLoadout(lastPlayerId, RoleID);
              if (row) roleLoadout = row;
            }
          } catch (e) {
            console.log("[LOADOUT] read failed for " + RoleID + ": " + e.message);
          }

          // ── 改枪配置回放：PlayerRoleData.WeaponConfig (field 9) ──
          // 客户端拿到它之后才会把配件应用到对局里的枪械
          // （APBWeapon::InitWeapon(FPBWeaponNetworkConfig) → ApplyPartModification）
          let weaponConfig = null;
          let configDesc = "";
          try {
            if (lastPlayerId) {
              const db2 = progress.getDb();

              // 1) 优先：上传时原样保存的 WeaponArchive 子消息字节
              let blobs = db2.prepare(
                "SELECT WeaponId, Blob FROM WeaponArchiveBlobs " +
                "WHERE SteamId64 = ? AND UPPER(RoleId) = UPPER(?) ORDER BY WeaponId"
              ).all(String(lastPlayerId), String(RoleID))
                .map(r => ({ wid: String(r.WeaponId), blob: Buffer.from(r.Blob) }));

              // 2) 老数据没有原始 blob：用入库的槽位行重建，只取该角色主/副武器
              if (blobs.length === 0) {
                const wanted = [
                  String(roleLoadout.PrimaryWeapon || "None"),
                  String(roleLoadout.SecondaryWeapon || "None")
                ].filter(w => w && w !== "None");

                const rows = db2.prepare(
                  "SELECT WeaponId, SlotId, PartId FROM WeaponArchives " +
                  "WHERE SteamId64 = ? ORDER BY WeaponId, SlotId"
                ).all(String(lastPlayerId));

                const byWeapon = new Map();
                for (const r of rows) {
                  if (!r.PartId) continue;
                  const stored = String(r.WeaponId);
                  const bare = stored.replace(/^[A-Za-z]+_/, "");  // PEACE_GSW-AR -> GSW-AR
                  if (wanted.indexOf(bare) < 0) continue;
                  if (!byWeapon.has(stored)) byWeapon.set(stored, []);
                  byWeapon.get(stored).push({ SlotId: r.SlotId, PartId: r.PartId });
                }
                blobs = Array.from(byWeapon.entries()).map(
                  ([wid, parts]) => ({ wid, blob: buildWeaponArchiveBlob(wid, parts) })
                );
              }

              if (blobs.length > 0) {
                weaponConfig = buildWeaponConfig(blobs.map(b => b.blob));
                configDesc = blobs.map(b => b.wid + "(" + b.blob.length + "B)").join(", ");
              }
            }
          } catch (e) {
            console.log("[WEAPON-CONFIG] build failed: " + e.message);
          }

          const roleDataOut = {
            RoleID: RoleID,
            LeftPylon: roleLoadout.LeftPylon || "None",
            RightPylon: roleLoadout.RightPylon || "None",
            MobilityModule: roleLoadout.MobilityModule || "None",
            MeleeWeapon: roleLoadout.MeleeWeapon || "None",
            PrimaryWeapon: roleLoadout.PrimaryWeapon || "None",
            SecondWeapon: roleLoadout.SecondaryWeapon || "None"
          };
          if (weaponConfig) roleDataOut.WeaponConfig = weaponConfig;

          ResponseObj.PlayerRoleDatas.push(roleDataOut);

          if (weaponConfig) {
            console.log("[WEAPON-CONFIG] " + RoleID + " -> " + configDesc +
                        " (" + weaponConfig.length + "B)");
          }
        }
        console.log("[LOADOUT] returned " + ResponseObj.PlayerRoleDatas.length + " roles: " +
                    ResponseObj.PlayerRoleDatas.map(r => r.RoleID + "=" + r.PrimaryWeapon).join(", "));

        Root = loadGateProto("Response/GetPlayerArchiveV2Response.proto");

        let PlayerArchiveV2ResponseType = Root.lookupType("ProjectBoundary.GetPlayerArchiveV2Response");

        let PlayerArchiveV2Response = PlayerArchiveV2ResponseType.create(ResponseObj);

        let ResponseBytes = PlayerArchiveV2ResponseType.encode(PlayerArchiveV2Response).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }

      else if(RPCPath === "/assets.Assets/QueryAssets"){
        console.log("[RECV] Query Assets!");

        Root = loadGateProto("Response/QueryAssetsResponse.proto");

        let QueryAssetsResponseType = Root.lookupType("ProjectBoundary.QueryAssetsResponse");

        let ResponseObj = {ItemDatas: []};

        // 全部武器
        for (const id of WEAPON_IDS) {
          ResponseObj.ItemDatas.push({ ItemId: id, Unknown1: 1, Unknown2: 1, Unknown3: 1 });
        }
        // 全部配件（改枪系统需要）
        for (const id of PART_IDS) {
          ResponseObj.ItemDatas.push({ ItemId: id, Unknown1: 1, Unknown2: 1, Unknown3: 1 });
        }

        ResponseObj.ItemCount = ResponseObj.ItemDatas.length;
        console.log("[ASSETS] returning " + ResponseObj.ItemCount + " items (" +
                    WEAPON_IDS.length + " weapons + " + PART_IDS.length + " parts)");

        let QueryAssetsResponse = QueryAssetsResponseType.create(ResponseObj);

        let ResponseBytes = QueryAssetsResponseType.encode(QueryAssetsResponse).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }

      else if(RPCPath === "/event.Event/QueryOperatingEvent"){
        Root = loadGateProto("Response/QueryOperatingEventResponse.proto");
        let QueryOperatingEventResponseType = Root.lookupType("ProjectBoundary.QueryOperatingEventResponse");
        let QueryOperatingEventResponse = QueryOperatingEventResponseType.create({StatusCode: 0});
        let ResponseBytes = QueryOperatingEventResponseType.encode(QueryOperatingEventResponse).finish();
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/mission.Mission/QueryProgress"){
        console.log("[RECV] Query Progress!");
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, Buffer.alloc(0)));
      }
      else if(RPCPath === "/eventtracking.EventTracking/Record"){
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, Buffer.alloc(0)));
      }      else if(RPCPath === "/mission.Mission/QueryLoginRecord"){
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, Buffer.alloc(0)));
      }
      else if(RPCPath === "/mission.Mission/QueryActivitiesInfo"){
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, Buffer.alloc(0)));
      }
      else if(RPCPath === "/mission.Mission/QueryUserEvents"){
        // 真实客户端登录后至少调用一次（captures/gate_matchmaking.log）；
        // 上游同款空实现导致请求无回包。eventIDs 为空 = 无运营事件（proto3 默认值）。
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, Buffer.alloc(0)));
      }
      else if(RPCPath === "/notification.Notification/QueryNotification"){
        //console.log("[RECV] Query Notification!");

        Root = loadGateProto("Request/QueryNotificationRequest.proto");

        let QueryNotificationRequestType = Root.lookupType("ProjectBoundary.QueryNotificationRequest");

        let QueryNotificationRequest = QueryNotificationRequestType.decode(MessageBytes);

        let QueryNotificationRequestObj = QueryNotificationRequestType.toObject(QueryNotificationRequest, ObjectOptions);

        const Platform = QueryNotificationRequestObj.Platform;

        const LanguageCode = QueryNotificationRequestObj.LanguageCode;

        // translate it or smth idfk

        Root = loadGateProto("Response/QueryNotificationResponse.proto");

        let QueryNotificationResponseType = Root.lookupType("ProjectBoundary.QueryNotificationResponse");

        let QueryNotificationResponse = QueryNotificationResponseType.create({Unknown: 0, Notifications: [BuildNotification("4/01/2026 Patchnotes", PATCHNOTES_4012026_TEXT, "", LanguageCode, Platform, "America/New_York"), BuildNotification("3/31/2026 Patchnotes", PATCHNOTES_3312026_TEXT, "", LanguageCode, Platform, "America/New_York"), BuildNotification("Project Rebound Alpha", ALPHA_TEXT, "", LanguageCode, Platform, "America/New_York")]});

        let ResponseBytes = QueryNotificationResponseType.encode(QueryNotificationResponse).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/party.party/Create"){
        // party.CreateResp（exe serializer 0xa0b790）：1 int32 / 2 string partyId / 3 party.PartyConfig{1 int32}
        // 旧 CreatePartyResponse 的 field3 是 repeated string PartyMembers，和客户端真实 schema
        // （field3=PartyConfig message）不符 → 改走已确证编码（只回 field2 partyId）。
        const CreatedPartyId = crypto.randomUUID().toString();
        P34_Parties.set(CreatedPartyId, { id: CreatedPartyId, leader: lastPlayerId || TEMP_USER_ID, members: new Set([lastPlayerId || TEMP_USER_ID]), invites: new Set(), createdAt: Date.now() });

        const CreateRespBytes = P34_encode('party.CreateResp', { partyId: CreatedPartyId });
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, CreateRespBytes));
      }
      else if(RPCPath === "/party.party/Ready"){
        //console.log("[RECV] Party Ready!");

        Root = loadGateProto("Request/PartyReadyRequest.proto");

        let PartyReadyRequestType = Root.lookupType("ProjectBoundary.PartyReadyRequest");

        let PartyReadyRequest = PartyReadyRequestType.decode(MessageBytes);

        let PartyReadyRequestObj = PartyReadyRequestType.toObject(PartyReadyRequest, ObjectOptions);

        const PartyId = PartyReadyRequestObj.PartyId;
        
        Root = loadGateProto("Response/PartyReadyResponse.proto");

        let PartyReadyResponseType = Root.lookupType("ProjectBoundary.PartyReadyResponse");

        let PartyReadyResponse = PartyReadyResponseType.create({StatusCode: 0});

        let ResponseBytes = PartyReadyResponseType.encode(PartyReadyResponse).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/party.party/Get"){
        // party.GetReq{partyId=1} -> party.GetResp{1 int32, 2 party.PartyInfo}（exe serializer 0xa0be10）
        // 有队伍 → PartyInfo{1 partyId, 3 leaderId, 4 repeated PartyMember{1 userId,...}}；
        // 无队伍 → 空正文（= 各字段 proto3 默认值）。
        const GetPartyId = P34_strField(MessageBytes, 1);
        const FoundParty = GetPartyId ? P34_Parties.get(GetPartyId) : null;
        const GetRespBytes = FoundParty ? P34_encode('party.GetResp', { party: P34_partyInfo(FoundParty) }) : Buffer.alloc(0);
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, GetRespBytes));
      }
      else if(RPCPath === "/chat.chat/TextFilter"){
        //console.log("[RECV] Text Filter!");
        // 客户端发聊天内容前调用敏感词过滤（schema: chat.TextFilterReq{content} ->
        // chat.TextFilterRes{res,text}）。空正文回包 = 无敏感词（proto3 默认值），
        // 客户端把原文放行；此前不回包会让聊天请求一直等到超时。
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, Buffer.alloc(0)));
      }
      else if(RPCPath === "/party.party/SetPresence"){
        //console.log("[RECV] Set Party Presence!");
        
        Root = loadGateProto("Request/SetPartyPresenceRequest.proto");

        let SetPartyPresenceRequestType = Root.lookupType("ProjectBoundary.SetPartyPresenceRequest");

        let DecodedPartyPresence;
        try {
          // BufferReader 会把超长字符串裁到包尾。通用 Reader 会先检查声明长度。
          const reader = new protobuf.Reader(MessageBytes || Buffer.alloc(0));
          DecodedPartyPresence = SetPartyPresenceRequestType.decode(reader).Presence;
        } catch {
          socket.write(WrapMessageAndSerialize(MessageId, RPCPath, Buffer.alloc(0), 5));
          return;
        }

        console.log(`[PARTY] Presence ${PartyPresence} => ${DecodedPartyPresence}`);

        PartyPresence = DecodedPartyPresence;

        Root = loadGateProto("Response/SetPartyPresenceResponse.proto");

        let SetPartyPresenceResponseType = Root.lookupType("ProjectBoundary.SetPartyPresenceResponse");

        let SetPartyPresenceResponse = SetPartyPresenceResponseType.create({StatusCode: 0});

        let ResponseBytes = SetPartyPresenceResponseType.encode(SetPartyPresenceResponse).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/party.party/QueryPresence"){
        //console.log("[RECV] Query Party Presence!");

        Root = loadGateProto("Response/QueryPartyPresenceResponse.proto");

        let QueryPartyPresenceResponseType = Root.lookupType("ProjectBoundary.QueryPartyPresenceResponse");

        let QueryPartyPresenceResponse = QueryPartyPresenceResponseType.create({StatusCode: 0, PartyMembers: [{
          UserId: presenceUserId,
          Status: PartyPresence
        }]});

        let ResponseBytes = QueryPartyPresenceResponseType.encode(QueryPartyPresenceResponse).finish();

        //console.log(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes).toString("hex"));

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/matchmaking.Matchmaking/QueryUnityMatchmakingRegion"){
        console.log("[RECV] Query Matchmaking Region!");

        Root = loadGateProto("Response/QueryMatchmakingRegionResponse.proto");

        let QueryMatchmakingRegionResponseType = Root.lookupType("ProjectBoundary.QueryMatchmakingRegionResponse");

        let QueryMatchmakingRegionResponse = QueryMatchmakingRegionResponseType.create({StatusCode: 0, Regions: BuildRegionList()});

        let ResponseBytes = QueryMatchmakingRegionResponseType.encode(QueryMatchmakingRegionResponse).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/matchmaking.Matchmaking/StartUnityMatchmaking"){
        console.log("[RECV] Start Matchmaking!");

        Root = loadGateProto("Request/StartMatchmakingRequest.proto");

        let StartMatchmakingRequestType = Root.lookupType("ProjectBoundary.StartMatchmakingRequest");

        let StartMatchmakingRequest = StartMatchmakingRequestType.decode(MessageBytes);

        let StartMatchmakingRequestObj = StartMatchmakingRequestType.toObject(StartMatchmakingRequest, ObjectOptions);

        // Payload 缺省时（空请求/畸形请求）不能让 TypeError 杀掉整条门服连接
        // （e2e-probe 实证：此前空 Payload → 连接被销毁，后续 Query/Stop 全部无回包）。
        const UserIdToMatchmake = StartMatchmakingRequestObj.Payload?.MatchmakingRequestorUserId || "";
        const mmGameMode = StartMatchmakingRequestObj.GameMode || "";

        // ── P2：建票 + 从 DS 池分配（本地托管则回退本机地址）──
        pruneDsPool();
        let assigned = null;
        for (const ds of DsPool.values()) {
          if (ds.players < ds.capacity) { assigned = ds; break; }
        }
        const ticket = {
          ticketId: crypto.randomUUID(),
          userId: lastPlayerId || socket.playerId || UserIdToMatchmake || "",
          gameMode: mmGameMode,
          status: assigned ? "found" : "queued",
          dsHost: assigned ? assigned.host : DsHost,
          dsPort: assigned ? assigned.port : Number(DsPort),
          createdAt: Date.now(),
        };
        MatchTickets.set(ticket.ticketId, ticket);
        if (assigned) assigned.players += 1;
        console.log(`[MATCH] ticket=${ticket.ticketId} user=${ticket.userId} mode=${mmGameMode} status=${ticket.status} ds=${ticket.dsHost}:${ticket.dsPort}`);

        Root = loadGateProto("Response/StartMatchmakingResponse.proto");

        let StartMatchmakingResponseType = Root.lookupType("ProjectBoundary.StartMatchmakingResponse");

        let StartMatchmakingResponse = StartMatchmakingResponseType.create({StatusCode: 0});

        let ResponseBytes = StartMatchmakingResponseType.encode(StartMatchmakingResponse).finish();
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));

        // ── P2：票据下发推送（协议来自 BRT local-ticket.patch 的逆向对照）──
        // 1) 二进制空推送 StartCreateTicketServerCall（MessageId=-1）
        // 2) JSON 推送 CreateTicketServerCall {errorCode:0, ticketId, userIds:[player]}
        //    （仅 found 时；queued 等 DS 池就绪后再推）
        if (ticket.status === "found") {
          try {
            socket.write(WrapMessageAndSerialize(-1, "StartCreateTicketServerCall", Buffer.alloc(0)));
            socket.write(WrapJSONMessageAndSerialize(-1, "CreateTicketServerCall", {
              errorCode: 0,
              ticketId: ticket.ticketId,
              userIds: [ticket.userId],
            }));
            console.log(`[MATCH] pushed StartCreateTicketServerCall + CreateTicketServerCall to user=${ticket.userId}`);
          } catch (e) {
            console.log("[MATCH] push failed: " + e.message);
          }
        }
      }
      else if(RPCPath === "/matchmaking.Matchmaking/QueryUnityMatchmaking"){
        // 客户端真实字段（ready-room.cjs LocalTicketRequest 逆向）：
        // field1 = userId（repeated，含 steamid），field2 = ticketId
        // BRT 的 matchmaking_ext.proto 命名是反的，这里按客户端实测解析
        let qTicketId = "", qUserId = "";
        try {
          Root = loadGateProto("Response/matchmaking_ext.proto");
          let QReqType = Root.lookupType("ProjectBoundary.QueryUnityMatchmakingReq");
          let qreq = QReqType.toObject(QReqType.decode(MessageBytes), ObjectOptions);
          // proto 字段名保持 BRT 的（ticketId=1/userId=2），但语义对调：
          qUserId = Array.isArray(qreq.ticketId) ? qreq.ticketId[0] : (qreq.ticketId || "");
          qTicketId = qreq.userId || "";
        } catch (e) {}
        // ticketId 优先，userId 兜底
        let tk = MatchTickets.get(qTicketId);
        if (!tk && qUserId) {
          for (const t of MatchTickets.values()) { if (t.userId === qUserId) { tk = t; break; } }
        }
        console.log(`[MATCH] Query user=${qUserId} ticket=${qTicketId} -> ${tk ? tk.status : "no-ticket"} ds=${tk ? tk.dsHost + ":" + tk.dsPort : "-"}`);

        // 先回空二进制响应（与 BRT 一致），16ms 后 JSON 推送分配：
        // QueryTicketServerCall {errorCode:0, gameServerIP:"ip:port"}
        Root = loadGateProto("Response/matchmaking_ext.proto");
        let QueryUnityMatchmakingResType = Root.lookupType("ProjectBoundary.QueryUnityMatchmakingRes");
        let QueryUnityMatchmakingRes = QueryUnityMatchmakingResType.create({});
        let ResponseBytes = QueryUnityMatchmakingResType.encode(QueryUnityMatchmakingRes).finish();
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
        if (tk && tk.status === "found") {
          setTimeout(() => {
            if (socket.destroyed || socket.writableEnded) return;
            try {
              // 字段族来自客户端 JSON 解析表：errorCode/ticketId/userIds/gameServerIP/
              // qosResults/region/packetLoss/latency —— 缺 region/latency 可能导致 join 不触发
              socket.write(WrapJSONMessageAndSerialize(-1, "QueryTicketServerCall", {
                errorCode: 0,
                ticketId: tk.ticketId,
                userIds: [tk.userId],
                gameServerIP: tk.dsHost + ":" + tk.dsPort,
                region: "336d1f3e-3ecb-11eb-a7dc-3b7705f20f56",
                packetLoss: 0,
                latency: 15,
                qosResults: [],
              }));
              console.log(`[MATCH] pushed QueryTicketServerCall gameServerIP=${tk.dsHost}:${tk.dsPort}`);
            } catch (e) {}
          }, 16);
        }
      }
      else if(RPCPath === "/matchmaking.Matchmaking/StopUnityMatchmaking"){
        let sTicketId = "";
        try {
          Root = loadGateProto("Response/matchmaking_ext.proto");
          let SReqType = Root.lookupType("ProjectBoundary.StopUnityMatchmakingReq");
          let sreq = SReqType.toObject(SReqType.decode(MessageBytes), ObjectOptions);
          // 字段语义对调同 Query：field1=userId(steamid)，field2=ticketId(uuid)
          sTicketId = sreq.userId || sreq.ticketId || "";
        } catch (e) {}
        const st = MatchTickets.get(sTicketId);
        if (st) {
          // 释放 DS 占位
          for (const ds of DsPool.values()) {
            if (ds.host === st.dsHost && Number(ds.port) === Number(st.dsPort) && ds.players > 0) {
              ds.players -= 1; ds.updatedAt = Date.now(); break;
            }
          }
          MatchTickets.delete(sTicketId);
        }
        console.log(`[MATCH] Stop ticket=${sTicketId} (${st ? "released" : "unknown"})`);
        Root = loadGateProto("Response/matchmaking_ext.proto");
        let StopUnityMatchmakingResType = Root.lookupType("ProjectBoundary.StopUnityMatchmakingRes");
        let StopUnityMatchmakingRes = StopUnityMatchmakingResType.create({});
        let ResponseBytes = StopUnityMatchmakingResType.encode(StopUnityMatchmakingRes).finish();
        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/playerdata.PlayerDataClient/GetDataStatisticsInfo"){
        //console.log("[RECV] Get Data Statistics!");

        Root = loadGateProto("Response/GetDataStatisticsInfoResponse.proto");

        let GetDataStatisticsInfoResponseType = Root.lookupType("ProjectBoundary.GetDataStatisticsInfoResponse");

        let GetDataStatisticsInfoResponse = GetDataStatisticsInfoResponseType.create({StatusCode: 0, Datapoints: []});

        let ResponseBytes = GetDataStatisticsInfoResponseType.encode(GetDataStatisticsInfoResponse).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/matchmaking.Matchmaking/QueryPlayList"){
        console.log("[RECV] Query Playlists!");

        Root = loadGateProto("Response/QueryPlaylistResponse.proto");

        let QueryPlaylistResponseType = Root.lookupType("ProjectBoundary.QueryPlaylistResponse");

        let QueryPlaylistResponse = QueryPlaylistResponseType.create({StatusCode: 0, PlaylistsJSON: JSON.stringify(PLAYLISTS_JSON)});

        let ResponseBytes = QueryPlaylistResponseType.encode(QueryPlaylistResponse).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(RPCPath === "/profile.Profile/QueryCurrency"){
        //console.log("[RECV] Query Currency!");

        Root = loadGateProto("Response/QueryCurrencyResponse.proto");

        let QueryCurrencyResponseType = Root.lookupType("ProjectBoundary.QueryCurrencyResponse");

        let QueryCurrencyResponse = QueryCurrencyResponseType.create({CurrencyA: 0, CurrencyB: 0, CurrencyC: 0, CurrencyD: 0, CurrencyE: 0});

        let ResponseBytes = QueryCurrencyResponseType.encode(QueryCurrencyResponse).finish();

        socket.write(WrapMessageAndSerialize(MessageId, RPCPath, ResponseBytes));
      }
      else if(P34_RPC.has(RPCPath)){
        handleP34(RPCPath, MessageBytes, socket, MessageId);
      }
      else{
        console.log("[RECV] Undefined Message:\n", {
          path: RequestObj.RPCPath,
          MessageId: RequestObj.MessageId
        });
      }
  });

  socket.on('data', chunk => {
    try {
      receive(chunk);
    } catch (error) {
      // 解析或处理失败时保留诊断信息，只关闭这条连接。
      console.warn('[RPC] closing connection:', error.name, error.code || '', error.stack?.split('\n')[1]?.trim() || '');
      socket.destroy();
    }
  });

  socket.on('end', () => {
    console.log('\n=== Client disconnected ===\n');
  });

  socket.on('error', (err) => {
    console.error('Socket error:', err);
  });
});

let udp = require("dgram");
const { serialize } = require('v8');

const matchmakingUDPServer = udp.createSocket('udp4');

matchmakingUDPServer.on("error", (error) => {
  console.log("[MM] Server blew up!");
  console.log(error.toString());
  matchmakingUDPServer.close();
});

matchmakingUDPServer.on("close", () => {
  console.log("[MM] Shutdown!");
});

matchmakingUDPServer.on("message", (message, info) => {
  if(message[0] == 0x59){
    console.log("[MM] Recieved a new QoS message, echoing!");
    
    let header = Buffer.alloc(3);

    header[0] = 0x95;
    header[1] = 0x00;

    const resp = Buffer.concat([header, message.subarray(11)]);

    matchmakingUDPServer.send(resp, info.port, info.address, (error, bytesSend) => {
      console.log("Sent Info\n", {
        error: error,
        bytesSent: bytesSend,
        addr: info.address,
        port: info.port,
        req: message.toString("hex"),
        resp: resp.toString("hex")
      });
    });
  }
  else{
    console.log("[MM] Recv'd an unknown message!");
    console.log(message);
  }
});

matchmakingUDPServer.on("listening", () => {
  console.log(`[MM] UDP listening on ${matchmakingUDPServer.address().port}`);
});

const matchmakingTCPServer = net.createServer((socket) => {
  console.log('\n=== MM-TCP Client connected ===');
  console.log(`From: ${socket.remoteAddress}:${socket.remotePort}\n`);

  socket.on('data', (rawdata) => {
    // P2 抓包：TCP 9000 会话字节全量落盘（官方协议未知，BRT 也未实现）
    console.log("[MM-TCP] recv " + rawdata.length + "B: " + rawdata.toString('hex').slice(0, 200));
    try {
      require('fs').appendFileSync(
        path.join(__dirname, 'captures', 'mm_tcp_9000.log'),
        JSON.stringify({ t: Date.now(), from: socket.remoteAddress + ':' + socket.remotePort, hex: rawdata.toString('hex') }) + "\n");
    } catch (e) {}
  });
  socket.on('error', () => {});
});

app.listen(HttpPort, BindHost, () => {
    console.log(`mrow :3 - ${process.env.PORT || 8000}`);

    server.listen(RpcPort, BindHost, () => {
      console.log(`miau >:3 - ${RpcPort}`);

      matchmakingUDPServer.bind(MatchmakingPort, BindHost);

      matchmakingTCPServer.listen(MatchmakingPort, BindHost);
    })
});
