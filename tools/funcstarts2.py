# -*- coding: utf-8 -*-
"""funcstarts2.py - 完整线性扫描（跳过非法字节）+ padding 过滤"""
import pefile, struct, io, json, time
from capstone import Cs, CS_ARCH_X86, CS_MODE_64, CS_OP_IMM

EXE = r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d = open(EXE,'rb').read(); pe = pefile.PE(EXE, fast_load=True); B = pe.OPTIONAL_HEADER.ImageBase
S = [(s.Name.rstrip(b'\0').decode(), s.PointerToRawData, s.SizeOfRawData, B+s.VirtualAddress, B+s.VirtualAddress+s.SizeOfRawData) for s in pe.sections]
raw, size, lo, hi = next((raw,size,lo,hi) for nm,raw,size,lo,hi in S if nm=='.text')
code = d[raw:raw+size]

md = Cs(CS_ARCH_X86, CS_MODE_64); md.detail = True
t0 = time.time()
calls = set(); ins_total = 0; pos = 0
while pos < len(code):
    last = None
    for ins in md.disasm(code[pos:], lo+pos):
        ins_total += 1
        if ins.mnemonic in ('call','jmp') and ins.operands and ins.operands[0].type == CS_OP_IMM:
            t = ins.operands[0].imm
            if lo <= t < hi: calls.add(t)
        last = ins.address + ins.size
    pos = (last - lo) + 1 if last else pos + 1
print("指令总数 %d  直接 call/jmp 目标 %d  用时 %.1fs" % (ins_total, len(calls), time.time()-t0))

# padding 过滤：起点前一个字节是 int3/ret/nop 或 0x00 填充
def prev_byte(va):
    o = va - lo
    return code[o-1] if o > 0 else 0
PAD = {0xCC, 0xC3, 0x90, 0x00, 0xC2}
starts = set()
for t in calls:
    starts.add(t)
# vtable 引用（只留 8 字节对齐且前置 padding 的）
vt = set()
for nm,raw2,size2,lo2,hi2 in S:
    if nm not in ('.rdata','.data','_RDATA'): continue
    buf = d[raw2:raw2+size2]
    for off in range(0, size2-8, 8):
        v = struct.unpack_from('<Q', buf, off)[0]
        if lo <= v < hi and (v & 0xf) == 0: vt.add(v)
vt_pad = {v for v in vt if prev_byte(v) in PAD}
print("vtable 对齐引用 %d，其中前置 padding %d" % (len(vt), len(vt_pad)))
starts |= vt_pad
# 序言且前置 padding
PAT = [b'\x48\x89\x5c\x24', b'\x48\x89\x74\x24', b'\x48\x83\xec', b'\x48\x81\xec',
       b'\x40\x53', b'\x40\x55', b'\x40\x56', b'\x40\x57', b'\x48\x8b\xc4', b'\x4c\x8b\xdc']
pro = set()
for p in PAT:
    i = code.find(p)
    while i >= 0:
        va = lo + i
        if prev_byte(va) in PAD: pro.add(va)
        i = code.find(p, i+1)
print("前置 padding 的序言 %d" % len(pro))
starts |= pro
starts = {s for s in starts if lo <= s < hi}
print("最终函数起点 %d" % len(starts))
with io.open('out/func_starts.tsv','w',encoding='utf-8',newline='\n') as f:
    f.write('rva\n')
    for s in sorted(starts): f.write('0x%X\n' % (s-B))
json.dump({'instructions':ins_total,'starts':len(starts),'call_targets':len(calls),
           'vt_pad':len(vt_pad),'prologues':len(pro)}, io.open('out/func_starts_stats.json','w'), indent=1)
print("written out/func_starts.tsv")
