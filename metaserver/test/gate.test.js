'use strict';

const assert = require('node:assert/strict');
const { spawn } = require('node:child_process');
const dgram = require('node:dgram');
const { once } = require('node:events');
const fs = require('node:fs');
const net = require('node:net');
const os = require('node:os');
const path = require('node:path');
const test = require('node:test');
const { setTimeout: delay } = require('node:timers/promises');
const protobuf = require('protobufjs');
const { frameReader } = require('../gate-stream.js');

const root = path.resolve(__dirname, '..');
const host = '127.0.0.1';
const ping = Buffer.from('000000022f2f', 'hex');
const setPresence = '/party.party/SetPresence';
const queryPresence = '/party.party/QueryPresence';
const regions = '/matchmaking.Matchmaking/QueryUnityMatchmakingRegion';
const playlists = '/matchmaking.Matchmaking/QueryPlayList';

// 由字段号、字节长度和 int32 手工组成，不经过服务端的 schema 或 protobufjs。
const hallRequest = Buffer.from('00000026080112182f70617274792e70617274792f53657450726573656e63651a080a06496e48616c6c', 'hex');
const hallAck = Buffer.from('00000022080112182f70617274792e70617274792f53657450726573656e6365180022020800', 'hex');

function type(folder, name) {
  const file = path.join(root, 'game', 'proto', folder, name + '.proto');
  return protobuf.loadSync(file).lookupType('ProjectBoundary.' + name);
}

const request = type('Request', 'RequestWrapper');
const response = type('Response', 'ResponseWrapper');
const presence = type('Request', 'SetPartyPresenceRequest');
const status = type('Response', 'SetPartyPresenceResponse');
const roster = type('Response', 'QueryPartyPresenceResponse');
const regionList = type('Response', 'QueryMatchmakingRegionResponse');
const modeList = type('Response', 'QueryPlaylistResponse');

function frame(id, route, body = Buffer.alloc(0)) {
  const data = request.encode({ MessageId: id, RPCPath: route, Message: body }).finish();
  const header = Buffer.alloc(4);
  header.writeUInt32BE(data.length);
  return Buffer.concat([header, data]);
}

function update(id, state) {
  return frame(id, setPresence, presence.encode({ Presence: state }).finish());
}

async function ports() {
  const held = [];
  const udp = dgram.createSocket('udp4');
  try {
    for (let i = 0; i < 3; i++) {
      const server = net.createServer().listen(0, host);
      held.push(server);
      await once(server, 'listening');
    }
    const [http, rpc, mm] = held.map(s => s.address().port);
    udp.bind(mm, host);
    await once(udp, 'listening');
    return { http, rpc, mm };
  } finally {
    udp.close();
    await Promise.all(held.filter(s => s.listening).map(s => new Promise(done => s.close(done))));
  }
}

// 测试副本只带逻辑服代码和协议，使用内存数据库与回环端口。
async function fixture(t, outside = false) {
  const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'boundary gate '));
  const app = path.join(tmp, 'metaserver');
  fs.mkdirSync(app);
  const sockets = new Set();
  let child, closed;
  t.after(async () => {
    for (const socket of sockets) socket.destroy();
    if (child && child.exitCode === null && child.signalCode === null) child.kill();
    await closed;
    assert.equal(path.dirname(fs.realpathSync(tmp)), fs.realpathSync(os.tmpdir()));
    fs.rmSync(tmp, { recursive: true, maxRetries: 4 });
  });
  for (const file of ['index.js', 'boundary-progress.js', 'gate-stream.js', 'game/proto']) {
    fs.cpSync(path.join(root, file), path.join(app, file), { recursive: true });
  }
  const { http, rpc, mm } = await ports();
  const env = {
    BOUNDARY_BIND_HOST: host, BOUNDARY_PUBLIC_HOST: host,
    PORT: String(http), RPC_PORT: String(rpc), MATCHMAKING_PORT: String(mm),
    PR_PROGRESS_DB: ':memory:', NODE_PATH: path.join(root, 'node_modules'),
  };
  for (const key of ['SystemRoot', 'WINDIR', 'TMP', 'TEMP']) if (process.env[key]) env[key] = process.env[key];
  child = spawn(process.execPath, [path.join(app, 'index.js')], {
    cwd: outside ? tmp : app, env, windowsHide: true, stdio: ['ignore', 'ignore', 'pipe'],
  });
  let errors = '';
  child.stderr.on('data', data => { errors = (errors + data).slice(-1200); });
  child.on('exit', code => {
    if (code && errors) t.diagnostic(errors);
  });
  closed = new Promise(done => child.once('close', done));
  await once(child, 'spawn');
  const discover = async () => {
    const res = await fetch('http://' + host + ':' + http + '/', { redirect: 'error', signal: AbortSignal.timeout(2500) });
    assert.equal(res.status, 200);
    return (await res.json()).servers;
  };
  for (let i = 0; i < 100 && child.exitCode === null; i++) {
    try {
      const servers = await discover();
      assert.equal(servers.length, 2);
      assert.ok(servers.every(s => s.ipv4 === host && s.port === mm));
      return { connect: () => client(rpc, sockets), servers, discover, http };
    } catch (e) {
      if (e.cause?.code !== 'ECONNREFUSED') throw e;
      await delay(40);
    }
  }
  assert.fail('Mock failed to start: ' + errors);
}

async function client(port, sockets) {
  const socket = net.createConnection(port, host);
  sockets.add(socket);
  socket.once('close', () => sockets.delete(socket));
  socket.setTimeout(3500, () => socket.destroy(new Error('RPC reply timeout')));
  await once(socket, 'connect');
  const chunks = socket[Symbol.asyncIterator]();
  let pending = Buffer.alloc(0);
  async function read() {
    while (pending.length < 4 || pending.length < pending.readUInt32BE() + 4) {
      const part = await chunks.next();
      assert.ok(!part.done, 'socket closed before reply');
      pending = Buffer.concat([pending, part.value]);
      if (pending.length >= 4) assert.ok(pending.readUInt32BE() <= 16 * 1024 * 1024);
    }
    const end = 4 + pending.readUInt32BE();
    const data = pending.subarray(0, end);
    pending = pending.subarray(end);
    return data;
  }
  async function reply(id, route, result, code = 0) {
    const wrap = response.decode((await read()).subarray(4));
    assert.deepEqual([wrap.MessageId, wrap.RPCPath, wrap.ErrorCode], [id, route, code]);
    if (code) {
      assert.equal(wrap.Message.length, 0);
      return;
    }
    const body = result.decode(wrap.Message);
    assert.ok(Object.hasOwn(body, 'StatusCode'));
    assert.equal(body.StatusCode, 0);
    return body;
  }
  return {
    send: (...packets) => socket.write(Buffer.concat(packets)),
    async end(partial) {
      socket.end(partial);
      assert.equal(pending.length, 0);
      assert.ok((await chunks.next()).done, 'unexpected reply after an incomplete frame');
    },
    async expectPeerClose() {
      assert.equal(pending.length, 0);
      try {
        assert.ok((await chunks.next()).done, 'expected the server to close the connection');
      } catch (error) {
        if (error.code !== 'ECONNRESET') throw error;
      }
    },
    async expect(packet) { assert.deepEqual(await read(), packet); },
    read,
    async state(id) {
      const row = await reply(id, queryPresence, roster);
      assert.equal(row.PartyMembers.length, 1);
      return row.PartyMembers[0].Status;
    },
    reply,
  };
}

test('逐字节和任意两段拆分均能还原原始帧，回调可保留先前的帧', () => {
  const sequence = [ping, hallRequest, ping, hallRequest, ping];
  const stream = Buffer.concat(sequence);
  function check(chunks) {
    const frames = [];
    const feed = frameReader(frame => frames.push(frame));
    for (const chunk of chunks) feed(chunk);
    assert.deepEqual(frames, sequence);
  }
  for (let n = 0; n <= stream.length; n++) check([stream.subarray(0, n), stream.subarray(n)]);
  check(Array.from(stream, byte => Buffer.from([byte])));
});

test('固定字节的状态回执与心跳交错时逐帧匹配', async t => {
  const server = await fixture(t);
  const c = await server.connect();
  c.send(ping, hallRequest, ping, frame(2, queryPresence));
  await c.expect(ping);
  await c.expect(hallAck);
  await c.expect(ping);
  assert.equal(await c.state(2), 'InHall');
});

test('同号请求按连接保存状态，重连后从初始状态开始', async t => {
  const server = await fixture(t);
  const a = await server.connect();
  const b = await server.connect();
  a.send(update(1, 'InHall'));
  await a.reply(1, setPresence, status);
  b.send(update(1, 'InShowRoom'));
  await b.reply(1, setPresence, status);
  a.send(frame(2, queryPresence));
  b.send(frame(2, queryPresence));
  assert.equal(await a.state(2), 'InHall');
  assert.equal(await b.state(2), 'InShowRoom');
  await a.end(update(3, 'InTutorial').subarray(0, -1));
  const c = await server.connect();
  c.send(frame(1, queryPresence));
  assert.equal(await c.state(1), 'InMatching');
  b.send(frame(3, queryPresence));
  assert.equal(await b.state(3), 'InShowRoom');
});

test('半包和连续帧之间的心跳按顺序回显', async t => {
  const server = await fixture(t);
  const c = await server.connect();
  for (const [i, split] of [1, 2, 3, 4, -1].entries()) {
    const id = 127 + i * 2;
    const state = i % 2 ? 'InHall' : 'InShowRoom';
    const packet = update(id, state);
    c.send(ping, packet.subarray(0, split));
    await c.expect(ping);
    c.send(packet.subarray(split), ping, frame(id + 1, queryPresence));
    await c.reply(id, setPresence, status);
    await c.expect(ping);
    assert.equal(await c.state(id + 1), state);
  }
});

test('从仓库根目录启动也能按序查询地区和模式', async t => {
  const server = await fixture(t, true);
  const c = await server.connect();
  c.send(frame(16383, regions), frame(16384, playlists));
  const result = await c.reply(16383, regions, regionList);
  assert.deepEqual(result.Regions.map(row => row.RegionId), server.servers.map(s => s.region_id));
  assert.deepEqual(result.Regions.map(row => row.RegionName), ['us-east1', 'asia-east2']);
  const modes = JSON.parse((await c.reply(16384, playlists, modeList)).PlaylistsJSON);
  assert.deepEqual(modes.PVE.flatMap(entry => entry.GameModeList), ['Rush_PVE_Easy', 'Rush_PVE_Normal', 'Rush_PVE_Hard']);
});

test('登录大厅批量的 RPC 逐条应答，敏感词过滤与运营事件不再悬空', async t => {
  const server = await fixture(t);
  const c = await server.connect();
  // 真实客户端一次会话的登录/大厅调用面（captures/gate_matchmaking.log 去重）。
  const handshake = 'eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJzdWIiOiIxMjM0NTY3ODkwIiwibmFtZSI6IkpvaG4gRG9lIiwiYWRtaW4iOnRydWUsImlhdCI6MTUxNjIzOTAyMn0.KMUFsIDTnFmyG3nMiGM6H9FNFUROf3wh7SmqJp-QV30';
  const emptyAckPaths = [
    '/eventtracking.EventTracking/Record',
    '/mission.Mission/QueryProgress',
    '/mission.Mission/QueryLoginRecord',
    '/mission.Mission/QueryActivitiesInfo',
    '/mission.Mission/QueryUserEvents',
    '/party.party/Get',
    '/chat.chat/TextFilter',
    // 匹配链用空正文请求：Start 的 Payload 缺省不得崩溃（曾 TypeError 杀死
    // 整条连接）。Query/Stop 只回全默认正文；Start 的 StatusCode 带显式
    // presence（2B），单独断言。
    '/matchmaking.Matchmaking/QueryUnityMatchmaking',
    '/matchmaking.Matchmaking/StopUnityMatchmaking',
  ];
  c.send(frame(1, handshake));
  await c.expect(frame(1, handshake));
  for (const [i, route] of emptyAckPaths.entries()) {
    c.send(frame(10 + i, route));
    const wrap = response.decode((await c.read()).subarray(4));
    assert.deepEqual([wrap.MessageId, wrap.RPCPath, wrap.ErrorCode], [10 + i, route, 0]);
    assert.equal(wrap.Message.length, 0);
  }
  const startId = 10 + emptyAckPaths.length;
  c.send(frame(startId, '/matchmaking.Matchmaking/StartUnityMatchmaking'));
  const startWrap = response.decode((await c.read()).subarray(4));
  assert.deepEqual([startWrap.MessageId, startWrap.RPCPath, startWrap.ErrorCode], [startId, '/matchmaking.Matchmaking/StartUnityMatchmaking', 0]);
  assert.equal(type('Response', 'StartMatchmakingResponse').decode(startWrap.Message).StatusCode, 0);
  const currency = type('Response', 'QueryCurrencyResponse');
  c.send(frame(40, '/profile.Profile/QueryCurrency'), frame(41, '/party.party/Create'), frame(42, queryPresence));
  // QueryCurrency 全字段为 proto3 默认值 → 线上正文为空，reply() 的 StatusCode
  // own-property 断言不适用，这里逐帧断言路由与错误码。
  const currencyWrap = response.decode((await c.read()).subarray(4));
  assert.deepEqual([currencyWrap.MessageId, currencyWrap.RPCPath, currencyWrap.ErrorCode], [40, '/profile.Profile/QueryCurrency', 0]);
  const currencyBody = currency.decode(currencyWrap.Message);
  assert.equal(currencyBody.CurrencyA, 0);
  const partyWrap = response.decode((await c.read()).subarray(4));
  assert.deepEqual([partyWrap.MessageId, partyWrap.RPCPath, partyWrap.ErrorCode], [41, '/party.party/Create', 0]);
  const party = type('Response', 'CreatePartyResponse').decode(partyWrap.Message);
  assert.ok(party.PartyId.length > 0);
  assert.equal(await c.state(42), 'InMatching');
});

test('HTTP 公布的匹配端口能建立 TCP 连接并通过 UDP 返回 QoS 回执', async t => {
  const server = await fixture(t, true);
  const { ipv4, port } = server.servers[0];
  const tcp = net.createConnection(port, ipv4);
  const udp = dgram.createSocket('udp4');
  try {
    await once(tcp, 'connect', { signal: AbortSignal.timeout(3500) });
    const reply = once(udp, 'message', { signal: AbortSignal.timeout(3500) });
    udp.send(Buffer.from('590000000000000000000012345678', 'hex'), port, ipv4);
    const [packet, sender] = await reply;
    assert.equal(sender.address, ipv4);
    assert.equal(sender.port, port);
    assert.deepEqual(packet, Buffer.from('95000012345678', 'hex'));
  } finally {
    tcp.destroy();
    udp.close();
  }
});

test('正文被截断的状态更新不覆盖已保存的状态，后续请求仍能处理', async t => {
  const server = await fixture(t);
  const c = await server.connect();
  const partial = presence.encode({ Presence: 'InShowRoom' }).finish().subarray(0, -1);
  c.send(update(1, 'InHall'), frame(2, setPresence, partial), frame(3, queryPresence));
  await c.reply(1, setPresence, status);
  await c.reply(2, setPresence, null, 5);
  assert.equal(await c.state(3), 'InHall');
  c.send(update(4, 'InTutorial'), frame(5, queryPresence));
  await c.reply(4, setPresence, status);
  assert.equal(await c.state(5), 'InTutorial');
  assert.deepEqual(await server.discover(), server.servers);
});

test('长度错误只关闭对应连接，原有连接和新连接仍能收发', async t => {
  const server = await fixture(t);
  const live = await server.connect();
  live.send(hallRequest);
  await live.expect(hallAck);
  for (const length of [0, 16 * 1024 * 1024 + 1]) {
    const conn = await server.connect();
    const header = Buffer.alloc(4);
    header.writeUInt32BE(length);
    conn.send(header);
    await conn.expectPeerClose();
  }
  live.send(frame(2, queryPresence));
  assert.equal(await live.state(2), 'InHall');
  const next = await server.connect();
  next.send(ping);
  await next.expect(ping);
});

// ── P3/P4 全量补齐：每批新增路径的逐条应答回归（schema 字段号未证实 → 空回执）──
async function expectAckBatch(t, routes, firstId = 200) {
  const server = await fixture(t);
  const c = await server.connect();
  for (const [i, route] of routes.entries()) {
    c.send(frame(firstId + i, route));
    const wrap = response.decode((await c.read()).subarray(4));
    assert.deepEqual([wrap.MessageId, wrap.RPCPath, wrap.ErrorCode], [firstId + i, route, 0]);
    assert.equal(wrap.Message.length, 0);
  }
  // 连接存活：紧跟一路既有 RPC 应有应答
  c.send(frame(firstId + 90, queryPresence));
  const alive = response.decode((await c.read()).subarray(4));
  assert.deepEqual([alive.MessageId, alive.RPCPath, alive.ErrorCode], [firstId + 90, queryPresence, 0]);
}

test('P3/P4 Batch1：chat.chat 7 路 + collector.Collector 2 路逐条应答', async t => {
  await expectAckBatch(t, [
    '/chat.chat/Create',
    '/chat.chat/Join',
    '/chat.chat/Leave',
    '/chat.chat/AddMember',
    '/chat.chat/RemoveMember',
    '/chat.chat/QueryJoined',
    '/chat.chat/SendChatMessage',
    '/collector.Collector/LogClientEvent',
    '/collector.Collector/LogGameEvent',
  ]);
});

test('P3/P4 Batch2：party 生命周期 7 路 + mission 签到/刷新 2 路（真实 partyId 走链）', async t => {
  const server = await fixture(t);
  const c = await server.connect();
  c.send(frame(400, '/party.party/Create'));
  const cw = response.decode((await c.read()).subarray(4));
  assert.deepEqual([cw.MessageId, cw.RPCPath, cw.ErrorCode], [400, '/party.party/Create', 0]);
  const party = type('Response', 'CreatePartyResponse').decode(cw.Message);
  assert.ok(party.PartyId.length > 0);
  // 请求字段号按 proto_schema_strings 的字段声明序推断（单字段=1，多字段=1,2…）
  const pb = (fieldNo, s) => {
    const b = Buffer.from(String(s), 'utf8');
    return Buffer.concat([Buffer.from([(fieldNo << 3) | 2, b.length]), b]);
  };
  const calls = [
    ['/party.party/Join', pb(1, party.PartyId)],
    ['/party.party/SendInvitation', Buffer.concat([pb(1, party.PartyId), pb(2, 'friend')])],
    ['/party.party/AcceptInvitation', pb(1, party.PartyId)],
    ['/party.party/Promote', Buffer.concat([pb(1, party.PartyId), pb(2, 'friend')])],
    ['/party.party/Kick', Buffer.concat([pb(1, party.PartyId), pb(2, 'friend')])],
    ['/party.party/RejectInvitation', pb(1, 'friend')],
    ['/party.party/Leave', pb(1, party.PartyId)],
    ['/mission.Mission/SignIn', Buffer.alloc(0)],
    ['/mission.Mission/RefreshDailyActivity', pb(1, 'DAILY_001')],
  ];
  for (const [i, [route, body]] of calls.entries()) {
    c.send(frame(401 + i, route, body));
    const w = response.decode((await c.read()).subarray(4));
    assert.deepEqual([w.MessageId, w.RPCPath, w.ErrorCode], [401 + i, route, 0]);
    assert.equal(w.Message.length, 0);
  }
  c.send(frame(450, queryPresence));
  const alive = response.decode((await c.read()).subarray(4));
  assert.deepEqual([alive.MessageId, alive.RPCPath, alive.ErrorCode], [450, queryPresence, 0]);
});

test('P3/P4 Batch3：gameplay 4 路 + store 4 路逐条应答（含 DT_StoreProduct 购买路径）', async t => {
  const server = await fixture(t);
  const c = await server.connect();
  const pb = (fieldNo, s) => {
    const b = Buffer.from(String(s), 'utf8');
    return Buffer.concat([Buffer.from([(fieldNo << 3) | 2, b.length]), b]);
  };
  const calls = [
    ['/gameplay.Gameplay/PlayerJoinMatch', pb(1, '76561198222833676')],
    ['/gameplay.Gameplay/QueryLastMatchData', Buffer.alloc(0)],
    ['/gameplay.Gameplay/QueryRecentMatch', Buffer.alloc(0)],
    ['/gameplay.Gameplay/QueryRecentPlayer', Buffer.alloc(0)],
    ['/store.Store/QueryArmory', Buffer.alloc(0)],
    ['/store.Store/PurchaseInArmory', pb(1, 'WeaponTest')],
    ['/store.Store/QueryPersonalBlackMarket', Buffer.alloc(0)],
    ['/store.Store/PurchaseInBlackMarket', pb(1, 'WeaponTest')],
  ];
  for (const [i, [route, body]] of calls.entries()) {
    c.send(frame(500 + i, route, body));
    const w = response.decode((await c.read()).subarray(4));
    assert.deepEqual([w.MessageId, w.RPCPath, w.ErrorCode], [500 + i, route, 0]);
    assert.equal(w.Message.length, 0);
  }
  c.send(frame(550, queryPresence));
  const alive = response.decode((await c.read()).subarray(4));
  assert.deepEqual([alive.MessageId, alive.RPCPath, alive.ErrorCode], [550, queryPresence, 0]);
});

test('降级模式 connectServer 也要记住 playerId（后续 RPC 不落 unknown 会话）', async t => {
  const server = await fixture(t);
  const sid = '76561198222833676';
  const res = await fetch('http://' + host + ':' + server.http + '/connectServer', {
    method: 'POST', headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ playerId: sid, platform: 'steam', version: '1.0' }),
  });
  assert.equal(res.status, 200);
  assert.equal((await res.json()).error, 0);
  // 无账号库（降级放行）时 /api/me 以 lastPlayerId 为准 → 必须已被 connectServer 记住
  const me = await (await fetch('http://' + host + ':' + server.http + '/api/me')).json();
  assert.equal(me.steamId64, sid);
});

test('P3/P4 Batch4：challenge 2 + redeem 2 + account 2 + feedback 2 逐条应答', async t => {
  const server = await fixture(t);
  const c = await server.connect();
  const pb = (fieldNo, s) => {
    const b = Buffer.from(String(s), 'utf8');
    return Buffer.concat([Buffer.from([(fieldNo << 3) | 2, b.length]), b]);
  };
  const uid = '76561198222833676';
  const calls = [
    ['/challenge.Challenge/GetChallengeGroupsProgress', Buffer.alloc(0)],
    ['/challenge.Challenge/UpdateChallengeGroups', pb(1, uid)],
    ['/redeem.Redeem/CheckVCFromPSN', Buffer.alloc(0)],
    ['/redeem.Redeem/UseRedeemCode', pb(1, 'WeaponTest')],
    ['/account.InternalAccount/GetAceId', pb(1, uid)],
    ['/account.InternalAccount/GetUserId', pb(1, uid)],
    ['/feedback.feedback/Create', Buffer.concat([pb(1, 'feedback title'), pb(2, 'feedback content'), pb(3, 'context')])],
    ['/feedback.feedback/CreateReport', Buffer.concat([pb(1, uid), pb(2, 'report content')])],
  ];
  for (const [i, [route, body]] of calls.entries()) {
    c.send(frame(600 + i, route, body));
    const w = response.decode((await c.read()).subarray(4));
    assert.deepEqual([w.MessageId, w.RPCPath, w.ErrorCode], [600 + i, route, 0]);
    assert.equal(w.Message.length, 0);
  }
  c.send(frame(650, queryPresence));
  const alive = response.decode((await c.read()).subarray(4));
  assert.deepEqual([alive.MessageId, alive.RPCPath, alive.ErrorCode], [650, queryPresence, 0]);
});

test('P3/P4 Batch5：assets legacy 5 + mission internal 2 + playerdata 4（DGS 复用统计 schema）', async t => {
  const server = await fixture(t);
  const c = await server.connect();
  const pb = (fieldNo, s) => {
    const b = Buffer.from(String(s), 'utf8');
    return Buffer.concat([Buffer.from([(fieldNo << 3) | 2, b.length]), b]);
  };
  const uid = '76561198222833676';
  const ackPaths = [
    ['/assets.Assets/GetPlayerArchive', Buffer.alloc(0)],
    ['/assets.Assets/UpdateRoleArchive', Buffer.alloc(0)],
    ['/assets.Assets/UpdateWeaponArchive', Buffer.alloc(0)],
    ['/assets.Assets/InternalUnlockAll', Buffer.alloc(0)],
    ['/assets.Assets/QueryAssetsInMatch', pb(1, uid)],
    ['/mission.Mission/InternalAddOrModifyMission', Buffer.alloc(0)],
    ['/mission.Mission/InternalModifyLoginActivity', Buffer.alloc(0)],
    ['/playerdata.PlayerDataClient/InternalAdd', Buffer.alloc(0)],
    ['/playerdata.PlayerDataClient/InternalBatchAdd', Buffer.alloc(0)],
    ['/playerdata.PlayerDataClient/InternalSet', Buffer.alloc(0)],
  ];
  for (const [i, [route, body]] of ackPaths.entries()) {
    c.send(frame(700 + i, route, body));
    const w = response.decode((await c.read()).subarray(4));
    assert.deepEqual([w.MessageId, w.RPCPath, w.ErrorCode], [700 + i, route, 0]);
    assert.equal(w.Message.length, 0);
  }
  // GetDataStatisticsInfoForDGS 复用 GetDataStatisticsInfoResponse（StatusCode=0 显式 presence → 2B）
  c.send(frame(740, '/playerdata.PlayerDataClient/GetDataStatisticsInfoForDGS'));
  const dw = response.decode((await c.read()).subarray(4));
  assert.deepEqual([dw.MessageId, dw.RPCPath, dw.ErrorCode], [740, '/playerdata.PlayerDataClient/GetDataStatisticsInfoForDGS', 0]);
  const dgs = type('Response', 'GetDataStatisticsInfoResponse').decode(dw.Message);
  assert.equal(dgs.StatusCode, 0);
  assert.equal(dgs.Datapoints.length, 0);
  c.send(frame(750, queryPresence));
  const alive = response.decode((await c.read()).subarray(4));
  assert.deepEqual([alive.MessageId, alive.RPCPath, alive.ErrorCode], [750, queryPresence, 0]);
});
