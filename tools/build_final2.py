from keystone import Ks, KS_ARCH_X86, KS_MODE_64
import struct, pefile
B=0x140000000; CAVE=0x583640; SHA1=0x19A59D0; BACK=0x2F55CB0; JLE=0x2F55C36
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final2.exe"
ks=Ks(KS_ARCH_X86, KS_MODE_64)
asm = f"""
mov  rcx, [rbx+0x40]
movsxd rdx, dword ptr [rbx+0x48]
shl  rdx, 2
lea  r8, [rbx+0x18]
call 0x{B+SHA1:x}
jmp  0x{B+BACK:x}
"""
enc,cnt = ks.asm(asm, B+CAVE)
code=bytes(enc)
# 修正偏移: 4+4+4+4=16 处 E8(5B), 21 处 E9(5B), 共 26
assert code[16]==0xE8 and code[21]==0xE9 and len(code)==26
assert B+CAVE+21+struct.unpack_from('<i',code,17)[0] == B+SHA1
assert B+CAVE+26+struct.unpack_from('<i',code,22)[0] == B+BACK
print("stub v2 verified: 26 bytes, RIP-relative only")
print(code.hex(' '))
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
co=r2o(CAVE); jo=r2o(JLE)
d[co:co+len(code)]=code
rel=(B+CAVE)-(B+JLE+5)
d[jo:jo+5]=b'\xe9'+struct.pack('<i',rel); d[jo+5]=0x90
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
print("diff bytes:", sum(1 for i in range(len(a)) if a[i]!=b[i]))
