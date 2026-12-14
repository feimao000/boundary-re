import pefile
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final9.exe"
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
# = final7 的 9 字节
fo=0x2F55236; assert d[fo:fo+6]==bytes.fromhex("0f8eb6000000"); d[fo+2]=0xB1
for rva in (0x2F5758E,0x2F575A1):
    o=r2o(rva); assert d[o:o+2]==b'\x0f\x85'
    import struct as st
    tgt=0x2F57636
    newb=b'\xe9'+st.pack('<i',tgt-(rva+5))+b'\x90'
    d[o:o+6]=newb
# + 1 字节: 0x2F5A036 的 flag=0 -> flag=1 (imm32 首字节)
o=r2o(0x2F5A03C)
assert d[o]==0x00, hex(d[o])
d[o]=0x01
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
diffs=[i for i in range(len(a)) if a[i]!=b[i]]
print("total diff bytes:", len(diffs))
