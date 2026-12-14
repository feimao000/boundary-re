import struct, pefile
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final.exe"
B=0x140000000; CAVE_RVA=0x583640; JLE_RVA=0x2F55C36
stub=open("tools/patch_verify.bin","rb").read()
assert len(stub)==40, len(stub)
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
co=r2o(CAVE_RVA); jo=r2o(JLE_RVA)
assert d[co:co+len(stub)]==b'\xcc'*len(stub), "cave not clean"
assert d[jo:jo+6]==bytes.fromhex("0f8eb6000000"), "jle bytes mismatch"
d[co:co+len(stub)]=stub
rel=(B+CAVE_RVA)-(B+JLE_RVA+5)
d[jo:jo+5]=b'\xe9'+struct.pack('<i',rel); d[jo+5]=0x90
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
diffs=[i for i in range(len(a)) if a[i]!=b[i]]
print("size ok:", len(a)==len(b))
print("diff bytes:", len(diffs), " @", [hex(x) for x in diffs[:4]], "...", [hex(x) for x in diffs[-4:]])
print("rel32 = %d (0x%X)" % (rel, rel & 0xffffffff))
