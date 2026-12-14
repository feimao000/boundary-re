import pefile
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_verify.exe"
RVA=0x2F55C33; LEN=0x2F55CB0-0x2F55C33
code=open("tools/patch_verify.bin","rb").read()
d=bytearray(open(SRC,'rb').read()); pe=pefile.PE(SRC,fast_load=True)
def r2o(r):
    for s in pe.sections:
        lo=s.VirtualAddress; hi=lo+max(s.Misc_VirtualSize,s.SizeOfRawData)
        if lo<=r<hi: return s.PointerToRawData+(r-lo)
o=r2o(RVA)
print("区域 file 0x%X 原字节前16: %s" % (o, d[o:o+16].hex(' ')))
d[o:o+len(code)]=code
d[o+len(code):o+LEN]=b'\x90'*(LEN-len(code))
open(OUT,'wb').write(d)
d2=open(OUT,'rb').read()
print("写入校验: %s" % (d2[o:o+len(code)]==code))
print("文件大小: %d -> %d" % (len(open(SRC,'rb').read()), len(d2)))
