import pefile, struct as st
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final10.exe"
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
# final9 全部
fo=0x2F55236; assert d[fo:fo+6]==bytes.fromhex("0f8eb6000000"); d[fo+2]=0xB1
for rva in (0x2F5758E,0x2F575A1):
    o=r2o(rva); tgt=0x2F57636
    d[o:o+6]=b'\xe9'+st.pack('<i',tgt-(rva+5))+b'\x90'
o=r2o(0x2F5A03C); assert d[o]==0x00; d[o]=0x01
# 新增: 0x2F576AB xor al,al -> mov al,1
o=r2o(0x2F576AB); assert d[o:o+2]==b'\x32\xc0', d[o:o+2].hex()
d[o:o+2]=b'\xb0\x01'
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
diffs=[i for i in range(len(a)) if a[i]!=b[i]]
print("total diff bytes:", len(diffs))
