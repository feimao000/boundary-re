# -*- coding: utf-8 -*-
"""verify_pak.py - UE4 pak 结构自检（含 AES-256-ECB index 解密与 SHA-1 校验）
用法: python tools/verify_pak.py <pak> [pak2 ...]
"""
import struct, sys, hashlib, os, collections
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

KEY = bytes.fromhex('3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E')
MAGIC = 0x5A6F12E1

def ent(b):
    if not b: return 0.0
    c = collections.Counter(b); n = len(b)
    return -sum((v/n)*__import__('math').log2(v/n) for v in c.values())

def aes_ecb_dec(ct):
    n = len(ct)//16*16
    if n == 0: return b''
    d = Cipher(algorithms.AES(KEY), modes.ECB()).decryptor()
    return d.update(ct[:n]) + d.finalize()

def verify(path):
    print("=" * 78)
    print("FILE: %s  (%d bytes)" % (path, os.path.getsize(path)))
    d = open(path,'rb').read(); n = len(d)
    pos = d.rfind(struct.pack('<I', MAGIC))
    if pos < 0:
        print("  [FAIL] 找不到 FPakInfo magic 0x5A6F12E1"); return
    magic, ver = struct.unpack_from('<Ii', d, pos)
    idx_off, idx_size = struct.unpack_from('<qq', d, pos+8)
    fhash = d[pos+24:pos+44]
    footer_end = pos + 44
    print("  footer   : @0x%X (EOF-%d)  magic=0x%X version=%d" % (pos, n-pos, magic, ver))
    print("  indexOff : %d (0x%X)  16对齐=%s" % (idx_off, idx_off, idx_off % 16 == 0))
    print("  indexSize: %d (0x%X)  16对齐=%s" % (idx_size, idx_size, idx_size % 16 == 0))
    print("  indexHash: %s" % fhash.hex())
    print("  EOF 零填充: %d 字节" % (n - footer_end))
    region = d[idx_off:pos]
    print("  indexOff..footer 实际长度: %d (16对齐=%s)" % (len(region), len(region) % 16 == 0))
    gap = pos - (idx_off + idx_size)
    print("  gap(off+size -> footer): %d" % gap)

    # 尝试两种解释：解密 / 明文
    cands = [("AES-256-ECB", aes_ecb_dec(region)), ("明文", region)]
    chosen = None
    for name, pt in cands:
        if len(pt) < idx_size: continue
        h = hashlib.sha1(pt[:idx_size]).digest()
        ok = (h == fhash)
        print("  候选[%s]: SHA1(前 %d 字节)=%s  匹配=%s" % (name, idx_size, h.hex(), ok))
        if ok and chosen is None: chosen = (name, pt)
    if not chosen:
        print("  [FAIL] 两种解释都不匹配 footer 的 indexHash -> 结构不自洽")
        return
    name, pt = chosen
    print("  => 采用: %s" % name)
    # 统计
    m539 = []
    i = pt.find(struct.pack('<I', 0x539))
    while i >= 0:
        m539.append(i); i = pt.find(struct.pack('<I',0x539), i+1)
    print("  明文长度 %d  熵 %.2f" % (len(pt), ent(pt[:4096])))
    print("  0x539 magic 次数: %d  位置: %s" % (len(m539), [hex(x) for x in m539[:8]]))
    print("  .uasset=%d  .uexp=%d  .umap=%d" % (pt.count(b'.uasset'), pt.count(b'.uexp'), pt.count(b'.umap')))
    ln = struct.unpack_from('<i', pt, 0)[0] if len(pt) >= 4 else -1
    if 0 < ln < 300:
        print("  首字段 FString(%d): %r" % (ln, pt[4:4+ln]))
    print("  明文尾部 16 字节: %s" % pt[-16:].hex(' '))
    return dict(path=path, ok=True, mode=name, idx_off=idx_off, idx_size=idx_size,
                region=len(region), gap=gap, m539=len(m539),
                uasset=pt.count(b'.uasset'), ptlen=len(pt))

if __name__ == '__main__':
    for p in sys.argv[1:]:
        verify(p)
