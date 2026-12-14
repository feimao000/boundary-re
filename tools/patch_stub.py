import lief, pefile, struct, shutil, os
SRC = r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
TMP = r"out\patched_stage1.exe"
OUT = r"out\patched_stub.exe"
B   = 0x140000000
VT_SLOT_RVA = 0x48EBF10 + 0x38

stub = open("tools/stub.bin","rb").read()
print("stub %d bytes" % len(stub))

bin_ = lief.parse(SRC)
sec = lief.PE.Section(".stub")
sec.content = list(stub) + [0xCC]*64
sec.characteristics = (lief.PE.Section.CHARACTERISTICS.CNT_CODE |
                       lief.PE.Section.CHARACTERISTICS.MEM_EXECUTE |
                       lief.PE.Section.CHARACTERISTICS.MEM_READ)
bin_.add_section(sec)
bin_.write(TMP)
print("已写 %s" % TMP)

pe = pefile.PE(TMP, fast_load=True)
newsec = pe.sections[-1]
stub_rva = newsec.VirtualAddress
stub_va  = B + stub_rva
print("新段 %s RVA=0x%X VA=0x%X raw=0x%X 大小=%d" % (
    newsec.Name.rstrip(b'\x00').decode(), stub_rva, stub_va, newsec.PointerToRawData, newsec.SizeOfRawData))
# 校验桩确实写入
o = newsec.PointerToRawData
raw = open(TMP,'rb').read()
print("段落内容匹配: %s" % (raw[o:o+len(stub)] == stub))

# 计算 vtable 槽的文件偏移
def rva2off(pe, rva):
    for s in pe.sections:
        lo = s.VirtualAddress; hi = lo + max(s.Misc_VirtualSize, s.SizeOfRawData)
        if lo <= rva < hi:
            return s.PointerToRawData + (rva - lo)
    return None
off = rva2off(pe, VT_SLOT_RVA)
old = struct.unpack_from('<Q', raw, off)[0]
print("vtable+0x38 file 0x%X: 旧值 0x%X (RVA 0x%X)" % (off, old, old-B))
d = bytearray(raw)
struct.pack_into('<Q', d, off, stub_va)
open(OUT,'wb').write(d)
print("已写 %s" % OUT)
print("新值 0x%X (RVA 0x%X)" % (stub_va, stub_rva))
