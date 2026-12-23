'use strict';

// ─────────────────────────────────────────────────────────────────────────────
// response-codec.js — 由 schema_response_fields.json 驱动的 protobuf 编解码器
//
// 字段号证据全部来自原版 shipping exe 的 generated protobuf 序列化函数
// （见 schema_response_fields.json 的 evidence / 每消息 serializerRva）。
// 这里只做「按已确证字段号手写 wire 编码 + 回读解码」，不猜任何字段号：
//   - 未在 schema 中的 message 直接抛错；
//   - 未在 schema 中的字段号会被编码器忽略（不会臆造）；
//   - proto3 默认值（0 / "" / false / 空 repeated）不落盘，与 generated 代码一致。
//
// 字段命名：
//   string 字段 key = proto_schema_strings.txt 中的原名（exe 的 UTF-8 verify 字面量）；
//   非 string 字段在 generated 代码里没有名字字面量 → 使用 f<字段号> 合成 key。
// ─────────────────────────────────────────────────────────────────────────────

const fs = require('node:fs');
const path = require('node:path');

const SCHEMA = JSON.parse(fs.readFileSync(path.join(__dirname, 'schema_response_fields.json'), 'utf8'));
const MESSAGES = SCHEMA.messages;

const WIRE_BY_TYPE = { string: 2, bytes: 2, message: 2, int32: 0, int64: 0, bool: 0, float: 5, fixed32: 5 };

function writeVarint(n, out) {
  let v = BigInt(n);
  if (v < 0n) v = (1n << 64n) + v; // int32 负数按 10 字节补码写（proto3 int32 语义）
  do {
    let b = Number(v & 0x7fn);
    v >>= 7n;
    if (v > 0n) b |= 0x80;
    out.push(b);
  } while (v > 0n);
}

function readVarint(buf, pos) {
  let result = 0n, shift = 0n, b;
  do {
    if (pos >= buf.length) throw new Error('truncated varint');
    b = buf[pos++];
    result |= BigInt(b & 0x7f) << shift;
    shift += 7n;
  } while (b & 0x80);
  return { value: result, pos };
}

function encodeField(field, value, parts) {
  const wire = WIRE_BY_TYPE[field.type];
  if (wire === undefined) throw new Error('unsupported field type ' + field.type);
  if (field.type === 'string') {
    const s = String(value);
    if (s === '') return; // proto3 default
    const b = Buffer.from(s, 'utf8');
    writeVarint((field.no << 3) | 2, parts);
    writeVarint(b.length, parts);
    for (const x of b) parts.push(x);
  } else if (field.type === 'bytes') {
    const b = Buffer.isBuffer(value) ? value : Buffer.from(value || []);
    if (b.length === 0) return;
    writeVarint((field.no << 3) | 2, parts);
    writeVarint(b.length, parts);
    for (const x of b) parts.push(x);
  } else if (field.type === 'message') {
    if (value === null || value === undefined) return;
    const body = encodeMessage(field.message, value);
    writeVarint((field.no << 3) | 2, parts);
    writeVarint(body.length, parts);
    for (const x of body) parts.push(x);
  } else if (field.type === 'bool') {
    if (!value) return;
    writeVarint((field.no << 3) | 0, parts);
    parts.push(1);
  } else if (field.type === 'float') {
    const n = Number(value);
    if (!Number.isFinite(n) || n === 0) return;
    writeVarint((field.no << 3) | 5, parts);
    const b = Buffer.alloc(4); b.writeFloatLE(n, 0);
    for (const x of b) parts.push(x);
  } else if (field.type === 'fixed32') {
    const n = Number(value) >>> 0;
    if (n === 0) return;
    writeVarint((field.no << 3) | 5, parts);
    const b = Buffer.alloc(4); b.writeUInt32LE(n, 0);
    for (const x of b) parts.push(x);
  } else { // int32 / int64
    const n = Number(value);
    if (n === 0) return;
    writeVarint((field.no << 3) | 0, parts);
    writeVarint(Math.trunc(n), parts);
  }
}

/**
 * Encode a response body by message name using confirmed field numbers.
 * @param {string} messageName e.g. 'chat.CreateResp'
 * @param {object} obj values keyed by field.key (string name or f<N>)
 * @returns {Buffer}
 */
function encodeMessage(messageName, obj) {
  const spec = MESSAGES[messageName];
  if (!spec) throw new Error('response-codec: unknown message ' + messageName);
  const src = obj || {};
  const parts = [];
  for (const field of spec.fields) {
    let value = src[field.key];
    if (value === undefined && field.name) value = src[field.name];
    if (value === undefined || value === null) continue;
    if (field.repeated) {
      if (!Array.isArray(value)) throw new Error(`${messageName}.${field.key}: repeated field expects array`);
      for (const item of value) {
        if (item === undefined || item === null) continue;
        encodeField(field, item, parts);
      }
    } else {
      encodeField(field, value, parts);
    }
  }
  return Buffer.from(parts);
}

function skipField(buf, pos, wire) {
  if (wire === 0) return readVarint(buf, pos).pos;
  if (wire === 1) return pos + 8;
  if (wire === 2) { const r = readVarint(buf, pos); return r.pos + Number(r.value); }
  if (wire === 5) return pos + 4;
  throw new Error('unsupported wire type ' + wire);
}

/**
 * Decode a body back into {key: value}; repeated fields are arrays; nested messages recurse.
 * Unknown field numbers are skipped (proto3 forward compatibility).
 */
function decodeMessage(messageName, buf) {
  const spec = MESSAGES[messageName];
  if (!spec) throw new Error('response-codec: unknown message ' + messageName);
  const byNo = new Map(spec.fields.map(f => [f.no, f]));
  const out = {};
  const b = Buffer.isBuffer(buf) ? buf : Buffer.from(buf || []);
  let pos = 0;
  while (pos < b.length) {
    const t = readVarint(b, pos); pos = t.pos;
    const no = Number(t.value >> 3n), wire = Number(t.value & 7n);
    const field = byNo.get(no);
    if (!field || WIRE_BY_TYPE[field.type] !== wire) { pos = skipField(b, pos, wire); continue; }
    let value;
    if (wire === 2) {
      const r = readVarint(b, pos); pos = r.pos;
      const len = Number(r.value);
      const chunk = b.subarray(pos, pos + len); pos += len;
      if (field.type === 'string') value = chunk.toString('utf8');
      else if (field.type === 'bytes') value = Buffer.from(chunk);
      else value = decodeMessage(field.message, chunk);
    } else if (wire === 0) {
      const r = readVarint(b, pos); pos = r.pos;
      value = field.type === 'bool' ? (r.value !== 0n) : Number(r.value);
    } else { // wire 5
      value = field.type === 'float' ? b.readFloatLE(pos) : b.readUInt32LE(pos);
      pos += 4;
    }
    if (field.repeated) { (out[field.key] || (out[field.key] = [])).push(value); }
    else out[field.key] = value;
  }
  return out;
}

module.exports = {
  SCHEMA,
  MESSAGES,
  encodeMessage,
  decodeMessage,
  encodeResponse: encodeMessage,
  decodeResponse: decodeMessage,
};
