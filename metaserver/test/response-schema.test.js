'use strict';

// 响应字段号确证回归：schema_response_fields.json（字段号来自原版 exe 的 generated
// protobuf serializer）→ response-codec 编码 → 独立 wire 回读 / 往返解码。
// 这里不启动服务、不依赖 game/definitions；纯 codec 断言。
const assert = require('node:assert/strict');
const test = require('node:test');
const codec = require('../response-codec.js');

const M = codec.MESSAGES;

function table(name) {
  return M[name].fields.map(f => [f.no, f.key, f.type, f.repeated ? 1 : 0]);
}

test('schema_response_fields：字段号唯一、线型一致、嵌套消息引用闭合（exe 反汇编产物自洽）', () => {
  const names = Object.keys(M);
  assert.ok(names.length >= 55, 'messages=' + names.length);
  let fields = 0;
  const WIRE = { string: 2, bytes: 2, message: 2, int32: 0, int64: 0, bool: 0, float: 5, fixed32: 5 };
  for (const [name, spec] of Object.entries(M)) {
    assert.ok(spec.serializerRva, name + ' 缺 serializerRva');
    assert.ok(spec.parserRva, name + ' 缺 parserRva');
    const seen = new Set();
    for (const f of spec.fields) {
      assert.ok(Number.isInteger(f.no) && f.no > 0 && f.no < 536870912, name + ' field no');
      assert.ok(!seen.has(f.no), name + ' 字段号重复: ' + f.no); seen.add(f.no);
      assert.equal(f.wire, WIRE[f.type], name + '.' + f.key + ' wire');
      if (f.type === 'message') assert.ok(M[f.message], name + '.' + f.key + ' 嵌套类型未定义: ' + f.message);
      fields++;
    }
  }
  assert.equal(fields, 117);
});

test('确证字段号快照：string 字段名来自 schema strings；非 string 字段按 exe tag 定号', () => {
  // 这些表是 exe 反汇编读数的最小快照（完整证据：RE/out/metaserver_work/schema_response_fields.json 的来源记录）
  assert.deepEqual(table('account.GetAceIdResp'), [[1, 'aceIds', 'string', 1], [2, 'f2', 'int32', 0]]);
  assert.deepEqual(table('account.GetUserIdResp'), [[1, 'f1', 'int32', 0], [2, 'mappings', 'message', 1]]);
  assert.deepEqual(table('account.AccountUserIdMapping'), [[1, 'accountId', 'string', 0], [2, 'userId', 'string', 0]]);
  // chat.CreateResp: roomId=1（不是 2！）
  assert.deepEqual(table('chat.CreateResp'), [[1, 'roomId', 'string', 0], [2, 'f2', 'int32', 0]]);
  assert.deepEqual(table('chat.SendChatMessageResp'), [[1, 'f1', 'int32', 0], [2, 'chatMessage', 'message', 0]]);
  assert.deepEqual(table('chat.ChatMessage'), [[1, 'senderName', 'string', 0], [2, 'content', 'string', 0], [3, 'sendDate', 'string', 0]]);
  assert.deepEqual(table('chat.TextFilterRes'), [[1, 'text', 'string', 0], [2, 'res', 'string', 0], [3, 'f3', 'int32', 0]]);
  assert.deepEqual(table('chat.TextFilterResp'), [[1, 'results', 'message', 1], [2, 'f2', 'int32', 0]]);
  // challenge.Progress：trigger=1 / challengeGroupId=2（schema strings 里按字母序反而是 challengeGroupId 在前）
  assert.deepEqual(table('challenge.Progress'), [
    [1, 'trigger', 'string', 0], [2, 'challengeGroupId', 'string', 0], [3, 'events', 'message', 1],
    [4, 'f4', 'bool', 0], [5, 'f5', 'bool', 0], [6, 'f6', 'int32', 0],
  ]);
  assert.deepEqual(table('challenge.EventInfo'), [[1, 'eventId', 'string', 0], [2, 'f2', 'int32', 0]]);
  // RefreshDailyActivityResp：newQuestID=2 / oldQuestID=3（不是 1/2）
  assert.deepEqual(table('mission.RefreshDailyActivityResp'), [
    [1, 'f1', 'int32', 0], [2, 'newQuestID', 'string', 0], [3, 'oldQuestID', 'string', 0], [4, 'f4', 'int32', 0],
  ]);
  // party.*
  assert.deepEqual(table('party.CreateResp'), [[1, 'f1', 'int32', 0], [2, 'partyId', 'string', 0], [3, 'config', 'message', 0]]);
  assert.deepEqual(table('party.GetResp'), [[1, 'f1', 'int32', 0], [2, 'party', 'message', 0]]);
  assert.deepEqual(table('party.JoinResp'), [[1, 'f1', 'int32', 0], [2, 'party', 'message', 0]]);
  assert.deepEqual(table('party.PartyInfo'), [
    [1, 'partyId', 'string', 0], [2, 'config', 'message', 0], [3, 'leaderId', 'string', 0],
    [4, 'members', 'message', 1], [5, 'f5', 'int32', 0], [6, 'f6', 'int32', 0],
  ]);
  assert.deepEqual(table('party.PartyMember'), [
    [1, 'userId', 'string', 0], [2, 'platformId', 'string', 0], [3, 'platform', 'string', 0],
    [4, 'f4', 'int32', 0], [5, 'qosData', 'string', 0],
  ]);
  assert.deepEqual(table('party.UserState'), [[1, 'userId', 'string', 0], [2, 'state', 'string', 0]]);
  assert.deepEqual(table('party.QueryPresenceResp'), [[1, 'f1', 'int32', 0], [2, 'states', 'message', 1]]);
  assert.deepEqual(table('party.PartyConfig'), [[1, 'f1', 'int32', 0]]);
  // assets.*
  assert.deepEqual(table('assets.AvailableCharacterEquipment'), [
    [1, 'CharacterId', 'string', 0], [2, 'pods', 'string', 1], [3, 'mobilityModule', 'string', 1],
    [4, 'meleeWeapon', 'string', 1], [5, 'weapons', 'string', 1],
  ]);
  assert.deepEqual(table('assets.QueryAssetsInMatchResp'), [
    [1, 'userId', 'string', 0], [2, 'equipments', 'message', 1], [3, 'f3', 'int32', 0],
  ]);
  // store.*：Product = 1 id / 2 repeated PaymentMethod / 3 bool；PaymentMethod = 1 int32 / 2 int64 / 3 fixed32(float)
  assert.deepEqual(table('store.Product'), [[1, 'id', 'string', 0], [2, 'paymentMethods', 'message', 1], [3, 'f3', 'bool', 0]]);
  assert.deepEqual(table('store.PaymentMethod'), [[1, 'f1', 'int32', 0], [2, 'f2', 'int64', 0], [3, 'f3', 'float', 0]]);
  assert.deepEqual(table('store.BlackMarketProduct'), [[1, 'product', 'message', 0], [2, 'pool', 'string', 0]]);
  assert.deepEqual(table('store.QueryArmoryResponse'), [[1, 'f1', 'int32', 0], [2, 'products', 'message', 1]]);
  assert.deepEqual(table('store.QueryPersonalBlackMarketResponse'), [
    [1, 'f1', 'int32', 0], [2, 'products', 'message', 1], [3, 'f3', 'int64', 0],
  ]);
  // redeem.*
  assert.deepEqual(table('redeem.Item'), [[1, 'id', 'string', 0]]);
  assert.deepEqual(table('redeem.UseResp'), [[1, 'f1', 'int32', 0], [2, 'items', 'message', 1]]);
});

test('wire 字节向量：关键响应字段号与 exe tag 逐字节对齐（独立于 codec 的期望值）', () => {
  const hex = (name, obj) => codec.encodeMessage(name, obj).toString('hex');
  // 0x0A = field1 len-delimited; 0x12 = field2 len-delimited; 0x1A = field3; ...
  assert.equal(hex('chat.CreateResp', { roomId: 'r1' }), '0a027231');                                      // field1 = roomId
  assert.equal(hex('mission.RefreshDailyActivityResp', { newQuestID: 'N', oldQuestID: 'O' }), '12014e1a014f'); // field2, field3
  assert.equal(hex('account.GetAceIdResp', { aceIds: ['a', 'b'] }), '0a01610a0162');                        // repeated field1 string
  assert.equal(hex('account.GetUserIdResp', { mappings: [{ accountId: 'a', userId: 'u' }] }), '12060a0161120175'); // field2 msg{1,2}
  // PartyInfo: 1 partyId, 3 leaderId, 4 repeated PartyMember{1 userId}
  assert.equal(hex('party.JoinResp', { party: { partyId: 'p', leaderId: 'l', members: [{ userId: 'u' }] } }),
    '120b0a01701a016c22030a0175');
  // Progress: 1 trigger, 2 challengeGroupId, 3 repeated EventInfo{1 eventId,2 int32}, 4/5 bool, 6 int32
  assert.equal(hex('challenge.Progress', { trigger: 't', challengeGroupId: 'g', events: [{ eventId: 'e', f2: 5 }], f4: true, f5: true, f6: 3 }),
    '0a01741201671a050a01651005200128013003');
  // AvailableCharacterEquipment: 1 CharacterId, 2 pods, 3 mobilityModule, 4 meleeWeapon, 5 weapons
  assert.equal(hex('assets.AvailableCharacterEquipment', { CharacterId: 'c', pods: ['p'], mobilityModule: ['m'], meleeWeapon: ['w'], weapons: ['g'] }),
    '0a01631201701a016d2201772a0167');
  // TextFilterRes: 1 text, 2 res, 3 int32
  assert.equal(hex('chat.TextFilterRes', { text: 't', res: 'r', f3: 1 }), '0a01741201721801');
  // Product: 1 id, 2 repeated PaymentMethod{1 int32,2 int64,3 float(fixed32)}, 3 bool
  assert.equal(hex('store.Product', { id: 'i', paymentMethods: [{ f1: 1, f2: 500, f3: 1.5 }], f3: true }),
    '0a0169120a080110f4031d0000c03f1801');
  // BlackMarketProduct: 1 Product, 2 pool；response: 2 repeated, 3 int64
  assert.equal(hex('store.QueryPersonalBlackMarketResponse', { products: [{ product: { id: 'p' }, pool: 'x' }], f3: 9 }),
    '12080a030a01701201781809');
  // QueryAssetsInMatchResp: 1 userId, 2 repeated equipment, 3 int32
  assert.equal(hex('assets.QueryAssetsInMatchResp', { userId: 'u', equipments: [{ CharacterId: 'c', weapons: ['w'] }], f3: 2 }),
    '0a017512060a01632a01771802');
});

test('encode→decode 往返：全部 55 个已确证消息、所有字段类型（string/int/bool/float/bytes/repeated/message）', () => {
  function sampleOne(f) {
    switch (f.type) {
      case 'string': return 'x';
      case 'int32': return 7;
      case 'int64': return 9;
      case 'bool': return true;
      case 'float': return 1.5;
      case 'fixed32': return 3;
      case 'bytes': return Buffer.from('ab');
      case 'message': return sampleMessage(f.message);
      default: throw new Error('sample: ' + f.type);
    }
  }
  function sampleMessage(name) {
    const obj = {};
    for (const f of M[name].fields) {
      obj[f.key] = f.repeated ? [sampleOne(f), sampleOne(f)] : sampleOne(f);
    }
    return obj;
  }
  for (const name of Object.keys(M)) {
    const sample = sampleMessage(name);
    const buf = codec.encodeMessage(name, sample);
    assert.ok(buf.length > 0, name + ' encoded empty');
    assert.deepEqual(codec.decodeMessage(name, buf), sample, name + ' roundtrip');
  }
});

test('proto3 默认值不落盘；未知字段号在回读时安全跳过', () => {
  assert.equal(codec.encodeMessage('chat.CreateResp', {}).length, 0);
  assert.equal(codec.encodeMessage('chat.CreateResp', { roomId: '', f2: 0 }).length, 0);
  assert.equal(codec.encodeMessage('party.LeaveResp', { f1: 0 }).length, 0);
  assert.equal(codec.encodeMessage('store.Product', { id: '', paymentMethods: [], f3: false }).length, 0);
  // 在合法响应后追加 field 99 varint=123、field 100 len=2 "hi" → 回读只取已确证字段
  const known = codec.encodeMessage('chat.CreateResp', { roomId: 'r1' });
  const unknown = Buffer.from('980601a206026869', 'hex'); // 99<<3|0=0x318 -> 98 06 ; 100<<3|2=0x322 -> a2 06
  const decoded = codec.decodeMessage('chat.CreateResp', Buffer.concat([known, unknown]));
  assert.deepEqual(decoded, { roomId: 'r1' });
});

test('未确证消息/字段不会被编码（codec 拒绝未知 message，只认 schema 表）', () => {
  assert.throws(() => codec.encodeMessage('chat.QueryJoinedResp', { roomId: 'x' }), /unknown message/);
  // chat.CreateResp 没有 field3：传 f3 被忽略（不会臆造字段）
  assert.equal(codec.encodeMessage('chat.CreateResp', { roomId: 'r1', f3: 9 }).toString('hex'), '0a027231');
});
