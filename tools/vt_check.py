import pefile, struct
EXE=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d=open(EXE,'rb').read(); pe=pefile.PE(EXE,fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase
S=[(s.Name.rstrip(b'\0').decode(),s.PointerToRawData,s.SizeOfRawData,B+s.VirtualAddress,B+s.VirtualAddress+s.SizeOfRawData) for s in pe.sections]
def off(rva):
    for nm,r,s,l,h in S:
        if l<=B+rva<h: return r+(B+rva-l),nm
    return None,None
o,nm=off(0x48EBF10)
print("vtable RVA 0x48EBF10 -> %s file 0x%X" % (nm,o))
print("\n槽位:")
for slot in (0x00,0x08,0x10,0x18,0x20,0x28,0x30,0x38,0x40):
    v=struct.unpack_from('<Q',d,o+slot)[0]
    print("  +0x%02X -> RVA 0x%-9X %s" % (slot, v-B, 'CODE' if B+0x1000<=v<B+0x4178000 else '?'))
print("\n=== 关键：+0x38 槽 ===")
v=struct.unpack_from('<Q',d,o+0x38)[0]-B
print("  静态值 = RVA 0x%X  (期望 0x131B120: %s)" % (v, v==0x131B120))
