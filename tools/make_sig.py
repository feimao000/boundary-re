import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
# -*- coding: utf-8 -*-
"""make_sig.py - 为任意 pak 生成结构合法的 .sig
格式: [12字节头: magic 0x73832DAA | ver 1 | 0x200] [516字节未知/保留] [cnt x u32 CRC32(64KB块)]
cnt = ceil(pakSize / 65536)
"""
import struct, zlib, sys, os

CHUNK = 0x10000
HDR_TOTAL = 528
def crc_table(pak):
    d = open(pak,'rb').read()
    n = (len(d) + CHUNK - 1)//CHUNK
    out = bytearray()
    for i in range(n):
        out += struct.pack('<I', zlib.crc32(d[i*CHUNK:(i+1)*CHUNK]) & 0xffffffff)
    return bytes(out), n, len(d)

def make(pak, out, fill=b'\x00', template=None):
    tbl, n, size = crc_table(pak)
    if template:
        hdr = bytearray(open(template,'rb').read(HDR_TOTAL))
        hdr[0:12] = struct.pack('<III', 0x73832DAA, 1, 0x200)
    else:
        hdr = bytearray(struct.pack('<III', 0x73832DAA, 1, 0x200) + fill*(HDR_TOTAL-12))
    open(out,'wb').write(bytes(hdr) + tbl)
    print("  %s: pak=%d  chunks=%d  表=%d B  sig总长=%d" % (os.path.basename(out), size, n, len(tbl), HDR_TOTAL+len(tbl)))

if __name__ == '__main__':
    g = os.path.join(_GAME, "ProjectBoundary", "Content", "Paks")
    print("=== 验证：用生成器复现官方 CRC 表 ===")
    for name in ('pakchunk5-WindowsClient','pakchunk2optional-WindowsClient'):
        tbl,n,size = crc_table(os.path.join(g,name+'.pak'))
        off = open(os.path.join(g,name+'.sig'),'rb').read()[HDR_TOTAL:]
        print("  %-30s chunks=%-6d 我的表==官方表: %s" % (name, n, tbl==off))
