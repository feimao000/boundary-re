from keystone import Ks, KS_ARCH_X86, KS_MODE_64
import struct, pefile
B=0x140000000; CAVE=0x583640; CONV=0x2F55CFF; FAIL=0x2F55CF2; JLE=0x2F55C36
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final5.exe"
ks=Ks(KS_ARCH_X86, KS_MODE_64)
asm = f"""
cmp eax, -1
jne fail
xor sil, sil
jmp 0x{B+CONV:x}
fail:
jmp 0x{B+FAIL:x}
"""
enc,cnt = ks.asm(asm, B+CAVE)
code=bytes(enc)
print("stub v5: %d bytes, %d insns" % (len(code),cnt), code.hex(' '))
# 验证所有跳转目标
i=0
while i<len(code):
    if code[i]==0xE9:
        t=B+CAVE+i+5+struct.unpack_from('<i',code,i+1)[0]
        assert t in (B+CONV,B+FAIL), (hex(i),hex(t))
        print("  E9 @+%d -> 0x%X ok" % (i,t))
    elif code[i]==0xE8:
        t=B+CAVE+i+5+struct.unpack_from('<i',code,i+1)[0]
        print("  E8 @+%d -> 0x%X" % (i,t))
    i+=1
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
