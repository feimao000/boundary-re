#!/usr/bin/env node
'use strict';

// 端到端联调探针：对着**在跑**的中心逻辑服，按真实客户端的调用面
// （captures/gate_matchmaking.log 去重 + 69 RPC 盘点里的登录/大厅面）逐条发请求，
// 断言每个 MessageId 都收到同号应答，输出逐路结果表。
//
// 用法（服务已另起时）：
//   node test/e2e-probe.js [--host 127.0.0.1] [--http 8000] [--rpc 6969] [--mm 9000]
// 全部路径有应答 → exit 0；任何一路超时/无应答 → exit 1。
//
// 与 gate.test.js 的差异：那是无游戏数据的临时副本回归；本脚本打真实进程，
// 覆盖 HTTP 登录、门服握手、登录大厅 RPC 批量、档案回写、匹配票、UDP QoS。

const net = require('node:net');
const dgram = require('node:dgram');
const protobuf = require('protobufjs');
const path = require('node:path');

const args = process.argv.slice(2);
function opt(name, fallback) {
  const i = args.indexOf('--' + name);
  return i >= 0 && args[i + 1] ? args[i + 1] : fallback;
}
const HOST = opt('host', '127.0.0.1');
const HTTP = Number(opt('http', process.env.PORT || 8000));
const RPC = Number(opt('rpc', process.env.RPC_PORT || 6969));
const MM = Number(opt('mm', process.env.MATCHMAKING_PORT || 9000));
const PLAYER_ID = opt('player', '76561198222833676');

const ROOT = path.resolve(__dirname, '..');
function type(folder, name) {
  return protobuf.loadSync(path.join(ROOT, 'game', 'proto', folder, name + '.proto'))
    .lookupType('ProjectBoundary.' + name);
}
const request = type('Request', 'RequestWrapper');
const response = type('Response', 'ResponseWrapper');

const HANDSHAKE = 'eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJzdWIiOiIxMjM0NTY3ODkwIiwibmFtZSI6IkpvaG4gRG9lIiwiYWRtaW4iOnRydWUsImlhdCI6MTUxNjIzOTAyMn0.KMUFsIDTnFmyG3nMiGM6H9FNFUROf3wh7SmqJp-QV30';

function frame(id, route, body = Buffer.alloc(0)) {
  const data = request.encode({ MessageId: id, RPCPath: route, Message: body }).finish();
  const header = Buffer.alloc(4);
  header.writeUInt32BE(data.length);
  return Buffer.concat([header, data]);
}

async function httpProbe(results) {
  const base = `http://${HOST}:${HTTP}`;
  const get = async (name, p) => {
    const t0 = Date.now();
    try {
      const res = await fetch(base + p, { signal: AbortSignal.timeout(5000) });
      const ok = res.status === 200;
      results.push([name, ok ? 'OK' : 'HTTP ' + res.status, `${Date.now() - t0}ms`, ok ? '' : await res.text().then(s => s.slice(0, 80))]);
      return ok ? await res.json().catch(() => null) : null;
    } catch (e) {
      results.push([name, 'FAIL', `${Date.now() - t0}ms`, String(e.cause?.code || e.message).slice(0, 80)]);
      return null;
    }
  };
  const post = async (name, p, body) => {
    const t0 = Date.now();
    try {
      const res = await fetch(base + p, {
        method: 'POST', headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(body), signal: AbortSignal.timeout(5000),
      });
      const ok = res.status === 200;
      results.push([name, ok ? 'OK' : 'HTTP ' + res.status, `${Date.now() - t0}ms`, ok ? '' : await res.text().then(s => s.slice(0, 80))]);
      return ok ? await res.json().catch(() => null) : null;
    } catch (e) {
      results.push([name, 'FAIL', `${Date.now() - t0}ms`, String(e.cause?.code || e.message).slice(0, 80)]);
      return null;
    }
  };
  const discovery = await get('HTTP GET / (匹配发现)', '/');
  if (discovery?.servers?.length) {
    const s = discovery.servers[0];
    results.push(['  发现宣告 ipv4/port', 'INFO', '', `${s.ipv4}:${s.port}`]);
  }
  const login = await post('HTTP POST /connectServer (登录)', '/connectServer', { playerId: PLAYER_ID, platform: 'steam', version: '1.0' });
  if (login?.endpoint) results.push(['  门服 endpoint', 'INFO', '', login.endpoint]);
  await get('HTTP GET /api/ds/pool', '/api/ds/pool');
  await get('HTTP GET /api/maps', '/api/maps');
}

function gateProbe(results) {
  return new Promise(async resolve => {
    const socket = net.createConnection(RPC, HOST);
    socket.setTimeout(8000, () => socket.destroy(new Error('总超时')));
    const pending = [];
    let buf = Buffer.alloc(0);
    const waiters = [];
    function onFrame(data) {
      const w = waiters.shift();
      if (w) w(data); else pending.push(data);
    }
    function read() {
      if (pending.length) return Promise.resolve(pending.shift());
      return new Promise(done => waiters.push(done));
    }
    socket.on('data', chunk => {
      buf = Buffer.concat([buf, chunk]);
      while (buf.length >= 4) {
        const len = buf.readUInt32BE();
        if (buf.length < 4 + len) break;
        onFrame(buf.subarray(0, 4 + len));
        buf = buf.subarray(4 + len);
      }
    });
    const fail = (msg) => { results.push(['TCP 连接', 'FAIL', '', msg]); resolve(); };
    socket.on('error', e => fail(String(e.cause?.code || e.message)));

    async function rpcCall(id, route, body = Buffer.alloc(0), timeoutMs = 4000) {
      const t0 = Date.now();
      const packet = frame(id, route, body);
      const got = await Promise.race([
        (async () => { socket.write(packet); return read(); })(),
        new Promise((_, bad) => setTimeout(() => bad(new Error('NO-RESPONSE')), timeoutMs)),
      ]).catch(e => ({ error: e }));
      if (got.error) {
        results.push([route, 'NO-RESPONSE', `${Date.now() - t0}ms`, got.error.message]);
        return null;
      }
      const wrap = response.decode(got.subarray(4));
      const ok = wrap.MessageId === id && wrap.RPCPath === route && wrap.ErrorCode === 0;
      // StartUnityMatchmaking 会在应答后追加 MessageId=-1 的票据推送帧，塞回队列。
      if (wrap.MessageId !== id) {
        pending.push(got);
        return rpcCall(id, route, body, timeoutMs);
      }
      results.push([route, ok ? 'OK' : 'WRONG-REPLY', `${Date.now() - t0}ms`,
        ok ? `${wrap.Message.length}B` : `id=${wrap.MessageId} err=${wrap.ErrorCode}`]);
      return ok ? wrap : null;
    }

    socket.on('connect', async () => {
      try {
        // 1) 握手：服务端按原字节回显
        const t0 = Date.now();
        const echoed = await Promise.race([
          (async () => { socket.write(frame(1, HANDSHAKE)); return read(); })(),
          new Promise((_, bad) => setTimeout(() => bad(new Error('NO-RESPONSE')), 4000)),
        ]).catch(e => null);
        if (echoed && echoed.equals(frame(1, HANDSHAKE))) {
          results.push(['(握手 JWT 回显)', 'OK', `${Date.now() - t0}ms`, '']);
        } else {
          results.push(['(握手 JWT 回显)', 'NO-RESPONSE', `${Date.now() - t0}ms`, '']);
        }

        // 2) 登录大厅批量（真实客户端一次会话的去重调用面）
        const ackPaths = [
          '/eventtracking.EventTracking/Record',
          '/event.Event/QueryOperatingEvent',
          '/mission.Mission/QueryProgress',
          '/mission.Mission/QueryLoginRecord',
          '/mission.Mission/QueryActivitiesInfo',
          '/mission.Mission/QueryUserEvents',
          '/chat.chat/TextFilter',
          '/party.party/Get',
        ];
        let id = 100;
        for (const route of ackPaths) await rpcCall(id++, route);

        // 3) 类型化响应
        await rpcCall(id++, '/profile.Profile/QueryCurrency');
        await rpcCall(id++, '/notification.Notification/QueryNotification',
          type('Request', 'QueryNotificationRequest').encode({ Platform: 'steam', LanguageCode: 'en' }).finish());
        await rpcCall(id++, '/assets.Assets/QueryAssets');
        await rpcCall(id++, '/assets.Assets/GetPlayerArchiveV2',
          type('Request', 'GetPlayerArchiveV2Request').encode({}).finish());
        await rpcCall(id++, '/assets.Assets/UpdateRoleArchiveV2');
        await rpcCall(id++, '/assets.Assets/UpdateWeaponArchiveV2',
          type('Request', 'UpdateWeaponArchiveV2Request').encode({ PlayerId: PLAYER_ID }).finish());
        await rpcCall(id++, '/playerdata.PlayerDataClient/GetDataStatisticsInfo');
        const partyWrap = await rpcCall(id++, '/party.party/Create');
        const partyId = partyWrap ? type('Response', 'CreatePartyResponse').decode(partyWrap.Message).PartyId : '';
        const presence = type('Request', 'SetPartyPresenceRequest');
        await rpcCall(id++, '/party.party/SetPresence', presence.encode({ Presence: 'InHall' }).finish());
        await rpcCall(id++, '/party.party/QueryPresence');
        await rpcCall(id++, '/party.party/Ready',
          type('Request', 'PartyReadyRequest').encode({}).finish());

        // 4) 匹配链（无 DS 池 → 票据 queued，也应答）
        await rpcCall(id++, '/matchmaking.Matchmaking/QueryUnityMatchmakingRegion');
        await rpcCall(id++, '/matchmaking.Matchmaking/QueryPlayList');
        await rpcCall(id++, '/matchmaking.Matchmaking/StartUnityMatchmaking',
          type('Request', 'StartMatchmakingRequest').encode({ GameMode: 'Rush_PVE_Normal' }).finish());
        await rpcCall(id++, '/matchmaking.Matchmaking/QueryUnityMatchmaking');
        await rpcCall(id++, '/matchmaking.Matchmaking/StopUnityMatchmaking');

        // 5) P3/P4 全量补齐面（Batch1：chat.chat 7 + collector.Collector 2）
        //    请求体无 schema 证据 → 空正文；断言同号应答 ErrorCode=0。
        const p34AckPaths = [
          '/chat.chat/Create',
          '/chat.chat/Join',
          '/chat.chat/Leave',
          '/chat.chat/AddMember',
          '/chat.chat/RemoveMember',
          '/chat.chat/QueryJoined',
          '/chat.chat/SendChatMessage',
          '/collector.Collector/LogClientEvent',
          '/collector.Collector/LogGameEvent',
        ];
        for (const route of p34AckPaths) await rpcCall(id++, route);

        // 6) P3/P4 Batch2：party 生命周期 7 路 + mission.SignIn/RefreshDailyActivity 2 路
        //    用 Create 返回的 partyId 走真实生命周期（请求字段号按 schema strings 推断）。
        const pbStr = (fieldNo, s) => {
          const b = Buffer.from(String(s), 'utf8');
          return Buffer.concat([Buffer.from([(fieldNo << 3) | 2, b.length]), b]);
        };
        const uid = '76561198222833676';
        await rpcCall(id++, '/party.party/Join', pbStr(1, partyId));
        await rpcCall(id++, '/party.party/SendInvitation', Buffer.concat([pbStr(1, partyId), pbStr(2, uid)]));
        await rpcCall(id++, '/party.party/AcceptInvitation', pbStr(1, partyId));
        await rpcCall(id++, '/party.party/Promote', Buffer.concat([pbStr(1, partyId), pbStr(2, uid)]));
        await rpcCall(id++, '/party.party/Kick', Buffer.concat([pbStr(1, partyId), pbStr(2, uid)]));
        await rpcCall(id++, '/party.party/RejectInvitation', pbStr(1, uid));
        await rpcCall(id++, '/party.party/Leave', pbStr(1, partyId));
        await rpcCall(id++, '/mission.Mission/SignIn');
        await rpcCall(id++, '/mission.Mission/RefreshDailyActivity', pbStr(1, 'DAILY_001'));

        // 7) P3/P4 Batch3：gameplay 4 路 + store 4 路
        //    store 购买用 DT_StoreProduct 真 productId（WeaponTest → 解锁 RewardItemList 武器）。
        await rpcCall(id++, '/gameplay.Gameplay/PlayerJoinMatch', pbStr(1, uid));
        await rpcCall(id++, '/gameplay.Gameplay/QueryLastMatchData');
        await rpcCall(id++, '/gameplay.Gameplay/QueryRecentMatch');
        await rpcCall(id++, '/gameplay.Gameplay/QueryRecentPlayer');
        await rpcCall(id++, '/store.Store/QueryArmory');
        await rpcCall(id++, '/store.Store/PurchaseInArmory', pbStr(1, 'WeaponTest'));
        await rpcCall(id++, '/store.Store/QueryPersonalBlackMarket');
        await rpcCall(id++, '/store.Store/PurchaseInBlackMarket', pbStr(1, 'WeaponTest'));

        // 8) P3/P4 Batch4：challenge 2 + redeem 2 + account 2 + feedback 2
        await rpcCall(id++, '/challenge.Challenge/GetChallengeGroupsProgress');
        await rpcCall(id++, '/challenge.Challenge/UpdateChallengeGroups', pbStr(1, uid));
        await rpcCall(id++, '/redeem.Redeem/CheckVCFromPSN');
        await rpcCall(id++, '/redeem.Redeem/UseRedeemCode', pbStr(1, 'WeaponTest'));
        await rpcCall(id++, '/account.InternalAccount/GetAceId', pbStr(1, uid));
        await rpcCall(id++, '/account.InternalAccount/GetUserId', pbStr(1, uid));
        await rpcCall(id++, '/feedback.feedback/Create',
          Buffer.concat([pbStr(1, 'feedback title'), pbStr(2, 'feedback content'), pbStr(3, 'context')]));
        await rpcCall(id++, '/feedback.feedback/CreateReport',
          Buffer.concat([pbStr(1, uid), pbStr(2, 'report content')]));

        // 9) P3/P4 Batch5：assets legacy 5 + mission internal 2 + playerdata 4（共 11 路）
        await rpcCall(id++, '/assets.Assets/GetPlayerArchive');
        await rpcCall(id++, '/assets.Assets/UpdateRoleArchive');
        await rpcCall(id++, '/assets.Assets/UpdateWeaponArchive');
        await rpcCall(id++, '/assets.Assets/InternalUnlockAll');
        await rpcCall(id++, '/assets.Assets/QueryAssetsInMatch', pbStr(1, uid));
        await rpcCall(id++, '/mission.Mission/InternalAddOrModifyMission');
        await rpcCall(id++, '/mission.Mission/InternalModifyLoginActivity');
        await rpcCall(id++, '/playerdata.PlayerDataClient/GetDataStatisticsInfoForDGS');
        await rpcCall(id++, '/playerdata.PlayerDataClient/InternalAdd');
        await rpcCall(id++, '/playerdata.PlayerDataClient/InternalBatchAdd');
        await rpcCall(id++, '/playerdata.PlayerDataClient/InternalSet');

        socket.destroy();
        resolve();
      } catch (e) {
        results.push(['(门服流程)', 'FAIL', '', String(e.message).slice(0, 80)]);
        socket.destroy();
        resolve();
      }
    });
  });
}

function udpProbe(results) {
  return new Promise(resolve => {
    const udp = dgram.createSocket('udp4');
    const t0 = Date.now();
    const timer = setTimeout(() => {
      results.push(['UDP 9000 QoS (0x59→0x95)', 'NO-RESPONSE', `${Date.now() - t0}ms`, '']);
      udp.close(); resolve();
    }, 4000);
    udp.on('message', msg => {
      clearTimeout(timer);
      const ok = msg.length >= 2 && msg[0] === 0x95;
      results.push(['UDP 9000 QoS (0x59→0x95)', ok ? 'OK' : 'WRONG-REPLY', `${Date.now() - t0}ms`, msg.toString('hex').slice(0, 24)]);
      udp.close(); resolve();
    });
    udp.on('error', e => {
      clearTimeout(timer);
      results.push(['UDP 9000 QoS (0x59→0x95)', 'FAIL', '', String(e.message).slice(0, 60)]);
      try { udp.close(); } catch {}
      resolve();
    });
    udp.send(Buffer.from('590000000000000000000012345678', 'hex'), MM, HOST);
  });
}

(async () => {
  const results = [];
  console.log(`E2E probe → http://${HOST}:${HTTP} rpc:${RPC} mm:${MM} player:${PLAYER_ID}`);
  await httpProbe(results);
  await gateProbe(results);
  await udpProbe(results);
  const width = Math.max(...results.map(r => r[0].length));
  console.log('\n结果（逐路）:');
  for (const [name, status, ms, note] of results) {
    console.log(`  ${status.padEnd(12)} ${name.padEnd(width)}  ${ms.padEnd(9)} ${note}`);
  }
  const bad = results.filter(r => ['NO-RESPONSE', 'FAIL', 'WRONG-REPLY', 'HTTP 4', 'HTTP 5'].some(s => r[1].startsWith(s)));
  console.log(`\n汇总: ${results.length - bad.length}/${results.length} OK, ${bad.length} 异常`);
  process.exit(bad.length ? 1 : 0);
})();
