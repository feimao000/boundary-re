import pefile
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_o2diag.exe"
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
# jne3 (2B each)
for rva in (0x2F55CD9,0x2F55CE3,0x2F55CEB):
    o=r2o(rva); assert d[o:o+2]==b'\x75\x17' or d[o:o+2][0]==0x75; d[o:o+2]=b'\x90\x90'
# jle 6B NOP
o=r2o(0x2F55C36); assert d[o:o+6]==bytes.fromhex("0f8eb6000000"); d[o:o+6]=b'\x90'*6
open(OUT,'wb').write(d)
print("o2diag built (jne3 + jle NOP)")
