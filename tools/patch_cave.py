import struct, pefile
SRC = r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT = r"out\patched_stub.exe"
B   = 0x140000000
CAVE_RVA  = 0x583640          # 16 对齐，落在 0xCC 洞里
VT_SLOT   = 0x48EBF10 + 0x38
CAVE_VA   = B + CAVE_RVA

stub = open("tools/stub.bin","rb").read()
d = bytearray(open(SRC,'rb').read())
pe = pefile.PE(SRC, fast_load=True)
def rva2off(rva):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize, s.SizeOfRawData)
        if lo<=rva<hi: return s.PointerToRawData+(rva-lo)
    return None
co = rva2off(CAVE_RVA); vo = rva2off(VT_SLOT)
print("洞穴 file 0x%X 原字节: %s" % (co, d[co:co+16].hex(' ')))
assert d[co:co+len(stub)] == b'\xcc'*len(stub), "洞穴不是全 CC"
d[co:co+len(stub)] = stub
old = struct.unpack_from('<Q', d, vo)[0]
struct.pack_into('<Q', d, vo, CAVE_VA)
open(OUT,'wb').write(d)
print("洞穴 RVA 0x%X VA 0x%X 写入 %d 字节" % (CAVE_RVA, CAVE_VA, len(stub)))
print("vtable 槽: 0x%X -> 0x%X" % (old, CAVE_VA))
# 回读校验
d2=open(OUT,'rb').read()
print("回读: 桩=%s 槽=%s" % (d2[co:co+len(stub)]==stub, struct.unpack_from('<Q',d2,vo)[0]==CAVE_VA))
print("文件大小: 原 %d -> 新 %d" % (len(open(SRC,'rb').read()), len(d2)))
