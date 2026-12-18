'use strict';

// 门服用大端 u32 表示正文长度。保留头部，便于按原字节回显心跳和握手。
const MAX_BODY = 16 * 1024 * 1024;
const HEADER = 4;

function frameReader(onFrame) {
  const header = Buffer.alloc(HEADER);
  let used = 0;
  let size = HEADER;
  let frame = header;

  return function receive(chunk) {
    let offset = 0;
    while (offset < chunk.length) {
      const count = Math.min(size - used, chunk.length - offset);
      if (frame.length < used + count) {
        // 只为实际收到的字节扩容，避免大帧分多次到达时反复复制全部数据。
        const next = Buffer.allocUnsafe(Math.min(size, Math.max(frame.length * 2, used + count)));
        frame.copy(next, 0, 0, used);
        frame = next;
      }
      chunk.copy(frame, used, offset, offset + count);
      used += count;
      offset += count;
      if (used < size) continue;

      if (size === HEADER) {
        const length = header.readUInt32BE();
        if (!length || length > MAX_BODY) throw new RangeError('Invalid gate frame length');
        size = HEADER + length;
        continue;
      }

      const packet = frame;
      used = 0;
      size = HEADER;
      frame = header;
      onFrame(packet);
    }
  };
}

module.exports = { frameReader };
