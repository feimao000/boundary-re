import pefile, struct
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final7.exe"
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
fo=0x2F55236
assert d[fo:fo+6]==bytes.fromhex("0f8eb6000000"), d[fo:fo+6].hex()
d[fo+2]=0xB1   # jle -> 0x2F55CED
for rva in (0x2F5758E,0x2F575A1):
    o=r2o(rva)
    old=bytes(d[o:o+6])
    assert old[:2]==b'\x0f\x85', (hex(rva),old.hex())
    nxt=rva+6
    tgt=0x2F57636
    rel=tgt-(nxt+5-5)-5  # E9: next = rva+5
    rel=tgt-(rva+5)
    assert -128<=rel<=127 or True
    newb=b'\xe9'+struct.pack('<i',rel)+b'\x90'
    d[o:o+6]=newb
    print("0x%X: %s -> %s (jmp 0x2F57636)" % (rva,old.hex(),newb.hex()))
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
diffs=[i for i in range(len(a)) if a[i]!=b[i]]
print("diff bytes:", len(diffs))
