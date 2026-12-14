from keystone import Ks, KS_ARCH_X86, KS_MODE_64
import struct, pefile
B=0x140000000; CAVE=0x583640; CONV=0x2F55CFF; JLE=0x2F55C36
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final4.exe"
ks=Ks(KS_ARCH_X86, KS_MODE_64)
asm = f"""
xor sil, sil
jmp 0x{B+CONV:x}
"""
enc,cnt = ks.asm(asm, B+CAVE)
code=bytes(enc)
assert len(code)==8 and code[:3]==bytes.fromhex("4030f6") and code[3]==0xE9
rel=struct.unpack_from('<i',code,4)[0]
assert B+CAVE+8+rel == B+CONV, "jmp target"
print("stub v4 verified:", code.hex(' '))
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
co=r2o(CAVE); jo=r2o(JLE)
assert d[co:co+8]==b'\xcc'*8
assert d[jo:jo+6]==bytes.fromhex("0f8eb6000000")
d[co:co+len(code)]=code
rel=(B+CAVE)-(B+JLE+5)
d[jo:jo+5]=b'\xe9'+struct.pack('<i',rel); d[jo+5]=0x90
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
print("diff bytes:", sum(1 for i in range(len(a)) if a[i]!=b[i]))
