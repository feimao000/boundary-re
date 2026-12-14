# -*- coding: utf-8 -*-
"""funcstarts.py - 自建函数起点集合（不依赖 Ghidra 自动分析）"""
import pefile, struct, io, json, collections
from capstone import Cs, CS_ARCH_X86, CS_MODE_64, CS_OP_IMM, CS_GRP_CALL

EXE = r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d = open(EXE,'rb').read(); pe = pefile.PE(EXE, fast_load=True); B = pe.OPTIONAL_HEADER.ImageBase
S = [(s.Name.rstrip(b'\0').decode(), s.PointerToRawData, s.SizeOfRawData, B+s.VirtualAddress, B+s.VirtualAddress+s.SizeOfRawData) for s in pe.sections]
TEXT = next((raw,size,lo,hi) for nm,raw,size,lo,hi in S if nm=='.text')

starts = set()
# 1) 入口点 + TLS/导出（导出名表）
starts.add(B + pe.OPTIONAL_HEADER.AddressOfEntryPoint)
try:
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT']])
    for e in getattr(pe,'DIRECTORY_ENTRY_EXPORT',[]) or []:
        for s in getattr(e,'symbols',[]): starts.add(B + s.address)
except Exception: pass

# 2) 线性扫描 .text 取直接 call/jmp 目标
raw, size, lo, hi = TEXT
code = d[raw:raw+size]
md = Cs(CS_ARCH_X86, CS_MODE_64); md.detail = True
call_targets = set()
n_ins = 0
for ins in md.disasm(code, lo):
    n_ins += 1
    if ins.mnemonic in ('call','jmp') and ins.operands and ins.operands[0].type == CS_OP_IMM:
        t = ins.operands[0].imm
        if lo <= t < hi: call_targets.add(t)
print("指令数: %d   直接 call/jmp 目标: %d" % (n_ins, len(call_targets)))
starts |= call_targets

# 3) 序言特征
PAT = [b'\x48\x89\x5c\x24', b'\x48\x89\x74\x24', b'\x48\x89\x4c\x24', b'\x48\x83\xec', b'\x48\x81\xec',
       b'\x40\x53', b'\x40\x55', b'\x40\x56', b'\x40\x57', b'\x48\x8b\xc4', b'\x4c\x8b\xdc',
       b'\x48\x8b\xd4', b'\x48\x8d\x6c\x24', b'\x48\x8d\xa4\x24', b'\x53\x55\x56\x57']
pro = set()
for p in PAT:
    i = code.find(p)
    while i >= 0:
        pro.add(lo+i); i = code.find(p, i+1)
print("序言候选: %d" % len(pro))
starts |= pro

# 4) vtable 槽（.rdata 中指向 .text 的指针）
vt = set()
for nm,raw2,size2,lo2,hi2 in S:
    if nm not in ('.rdata','.data','_RDATA'): continue
    buf = d[raw2:raw2+size2]
    for off in range(0, size2-8, 8):
        v = struct.unpack_from('<Q', buf, off)[0]
        if lo <= v < hi: vt.add(v)
print("vtable/数据引用到 .text 的指针: %d" % len(vt))
starts |= vt

starts = {s for s in starts if lo <= s < hi}
with io.open('out/func_starts.tsv','w',encoding='utf-8',newline='\n') as f:
    f.write('rva\n')
    for s in sorted(starts): f.write('0x%X\n' % (s-B))
print("函数起点候选总数: %d -> out/func_starts.tsv" % len(starts))
json.dump({'starts':len(starts),'call_targets':len(call_targets),'prologues':len(pro),'vt_refs':len(vt)},
          io.open('out/func_starts_stats.json','w'), indent=1)

