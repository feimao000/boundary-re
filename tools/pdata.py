# -*- coding: utf-8 -*-
"""pdata.py - 解析 x64 .pdata (RUNTIME_FUNCTION) 得到权威函数边界"""
import pefile, struct, io, bisect
EXE=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d=open(EXE,'rb').read(); pe=pefile.PE(EXE,fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase
S=[(s.Name.rstrip(b'\0').decode(),s.PointerToRawData,s.SizeOfRawData,B+s.VirtualAddress) for s in pe.sections]
def sec(name):
    for nm,r,s,va in S:
        if nm==name: return r,s,va
    return None
r,size,va = sec('.pdata')
n = size//12
funcs=[]
for i in range(n):
    bg,en,uw = struct.unpack_from('<III', d, r+i*12)
    if bg==0 and en==0: continue
    funcs.append((bg,en,uw))
funcs.sort()
print(".pdata 条目: %d" % len(funcs))
print("RVA 范围: 0x%X .. 0x%X" % (funcs[0][0], funcs[-1][1]))
# 保存
with io.open('out/functions_pdata.tsv','w',encoding='utf-8',newline='\n') as f:
    f.write('start_rva\tend_rva\tsize\tunwind_rva\n')
    for bg,en,uw in funcs:
        f.write('0x%X\t0x%X\t%d\t0x%X\n' % (bg,en,en-bg,uw))
# 查询锚点
starts=[f[0] for f in funcs]
def lookup(rva):
    i=bisect.bisect_right(starts, rva)-1
    if i>=0 and funcs[i][0]<=rva<funcs[i][1]: return funcs[i]
    return None
print("\n=== 锚点归属函数 ===")
for rva in (0x2F55A8D, 0x2F55A99, 0x2F55B7C, 0x2F55CD5, 0x2F62570, 0x2F62BA0, 0x18BA7E0, 0x18C3680, 0x18C3720, 0x19EE750):
    f=lookup(rva)
    if f: print("  RVA 0x%-8X -> 函数 [0x%X, 0x%X) 大小 %d" % (rva, f[0], f[1], f[1]-f[0]))
    else: print("  RVA 0x%-8X -> 不在任何 .pdata 函数内（叶子函数/无展开信息）" % rva)
