import pefile
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final8.exe"
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
# v7 的 9 字节
fo=0x2F55236; assert d[fo:fo+6]==bytes.fromhex("0f8eb6000000"); d[fo+2]=0xB1
for rva in (0x2F5758E,0x2F575A1):
    o=r2o(rva); assert d[o:o+2]==b'\x0f\x85'; 
    rel=__import__("struct").unpack_from("<i",d,o+2)[0]
    tgt=rva+6+rel
    assert tgt==0x2F57636
    newb=b'\xe9'+__import__("struct").pack("<i",tgt-(rva+5))+b'\x90'
    d[o:o+6]=newb
# 0x2F591C0 入口: mov dword [rcx+0x24A],1 ; mov al,1 ; ret
o=r2o(0x2F591C0)
patch=bytes.fromhex("c7814a02000001000000") + b"\xb0\x01" + b"\xc3"
d[o:o+len(patch)]=patch
print("0x2F591C0 入口替换 %d 字节: mov dword[rcx+0x24A],1; mov al,1; ret" % len(patch))
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
diffs=[i for i in range(len(a)) if a[i]!=b[i]]
print("total diff bytes:", len(diffs))