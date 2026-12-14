from keystone import Ks, KS_ARCH_X86, KS_MODE_64
import struct, pefile
B=0x140000000; CAVE=0x583640; FAIL=0x2F55CF2; JLE=0x2F55C36
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_e.exe"
ks=Ks(KS_ARCH_X86, KS_MODE_64)
enc,cnt=ks.asm(f"jmp 0x{B+FAIL:x}", B+CAVE)
code=bytes(enc); assert len(code)==5 and code[0]==0xE9
rel=struct.unpack_from('<i',code,1)[0]
assert B+CAVE+5+rel==B+FAIL
print("stub E: jmp 0x2F55CF2 (5 bytes), rel32 ok")
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
co=r2o(CAVE); jo=r2o(JLE)
d[co:co+5]=code
rel2=(B+CAVE)-(B+JLE+5)
d[jo:jo+5]=b'\xe9'+struct.pack('<i',rel2); d[jo+5]=0x90
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
print("diff bytes:", sum(1 for i in range(len(a)) if a[i]!=b[i]))
