from keystone import Ks, KS_ARCH_X86, KS_MODE_64
import struct, pefile
B=0x140000000; CAVE=0x583640; SHA1=0x19A59D0; BACK=0x2F55CB0; FAIL=0x2F55CF2; JLE=0x2F55C36
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final3.exe"
ks=Ks(KS_ARCH_X86, KS_MODE_64)
asm = f"""
test rbx, rbx
jz   fail
mov  rcx, [rbx+0x40]
test rcx, rcx
jz   fail
movsxd rdx, dword ptr [rbx+0x48]
cmp  rdx, 0
jle  fail
shl  rdx, 2
lea  r8, [rbx+0x18]
call 0x{B+SHA1:x}
jmp  0x{B+BACK:x}
fail:
jmp  0x{B+FAIL:x}
"""
enc,cnt = ks.asm(asm, B+CAVE)
code=bytes(enc)
print("stub v3: %d bytes, %d insns" % (len(code),cnt))
print(code.hex(' '))
# 校验所有 rel32 目标
import re
# 找 E8/E9 并验证
i=0; ok=set()
while i < len(code):
    if code[i] in (0xE8,0xE9):
        rel=struct.unpack_from('<i',code,i+1)[0]
        tgt=B+CAVE+i+5+rel
        if tgt in (B+SHA1,B+BACK,B+FAIL): ok.add(tgt)
    i+=1
print("rel32 目标验证:", {hex(t) for t in ok}, "包含全部:", ok=={B+SHA1,B+BACK,B+FAIL})
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
co=r2o(CAVE); jo=r2o(JLE)
assert d[co:co+len(code)]==b'\xcc'*len(code)
assert d[jo:jo+6]==bytes.fromhex("0f8eb6000000")
d[co:co+len(code)]=code
rel=(B+CAVE)-(B+JLE+5)
d[jo:jo+5]=b'\xe9'+struct.pack('<i',rel); d[jo+5]=0x90
open(OUT,'wb').write(d)
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
print("diff bytes:", sum(1 for i in range(len(a)) if a[i]!=b[i]))
