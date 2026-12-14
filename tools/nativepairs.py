# -*- coding: utf-8 -*-
"""nativepairs.py - 从 exe 静态提取 FNameNativePtrPair 表 -> symbols.tsv
表项: { const char* Name; FNativeFuncPtr Thunk; }
再反汇编 thunk 找 native 实现（jmp/call rel32 目标）"""
import pefile, struct, io, json, collections
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

EXE = r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d = open(EXE, 'rb').read()
pe = pefile.PE(EXE, fast_load=True); BASE = pe.OPTIONAL_HEADER.ImageBase
SECS = [(s.Name.rstrip(b'\0').decode('latin1'), s.PointerToRawData, s.SizeOfRawData,
         BASE + s.VirtualAddress, BASE + s.VirtualAddress + s.SizeOfRawData) for s in pe.sections]

def sec_of(va):
    for nm, raw, size, lo, hi in SECS:
        if lo <= va < hi: return nm, raw + (va - lo)
    return None, None
def read_va(va, n):
    nm, off = sec_of(va)
    return d[off:off+n] if off is not None else b''
def is_str(va, maxlen=128):
    nm, _ = sec_of(va)
    if nm not in ('.rdata', '.data', '_RDATA'): return None
    b = read_va(va, maxlen)
    z = b.find(b'\0')
    if z <= 0: return None
    s = b[:z]
    if not all(32 <= c < 127 for c in s): return None
    if not (s[0:1].isalpha() or s[0:1] == b'_'): return None
    return s.decode('latin1')

TEXT = next(( (lo,hi) for nm,raw,size,lo,hi in SECS if nm=='.text' ), None)
md = Cs(CS_ARCH_X86, CS_MODE_64)

pairs = {}
scan_secs = [(nm, raw, size, lo) for nm, raw, size, lo, hi in SECS if nm in ('.rdata','.data','_RDATA')]
for nm, raw, size, lo in scan_secs:
    for off in range(0, size - 16, 8):
        name_va = struct.unpack_from('<Q', d, raw+off)[0]
        code_va = struct.unpack_from('<Q', d, raw+off+8)[0]
        if not (TEXT[0] <= code_va < TEXT[1]): continue
        s = is_str(name_va)
        if not s: continue
        pairs.setdefault(s, set()).add(code_va)

print("提取到 name->thunk 对: %d 个唯一名字" % len(pairs))

# 从 thunk 里找 native 实现
def native_of(thunk):
    code = read_va(thunk, 64)
    for ins in md.disasm(code, thunk):
        if ins.mnemonic in ('jmp','call') and ins.op_str.startswith('0x'):
            try: t = int(ins.op_str, 16)
            except Exception: continue
            if TEXT[0] <= t < TEXT[1] and t != thunk: return t, ins.mnemonic
        if ins.mnemonic == 'ret': break
    return None, None

rows = []
for name, thunks in pairs.items():
    for th in sorted(thunks):
        nat, how = native_of(th)
        rows.append((name, th, nat, how))
print("展开后条目: %d（含 native 解析成功 %d）" % (len(rows), sum(1 for r in rows if r[2])))

rows.sort(key=lambda r: r[0])
with io.open('out/symbols.tsv', 'w', encoding='utf-8', newline='\n') as f:
    f.write('name\tthunk_va\tthunk_rva\tnative_va\tnative_rva\thop\tsource\tconfidence\n')
    for name, th, nat, how in rows:
        f.write('%s\t0x%X\t0x%X\t%s\t%s\t%s\tFNameNativePtrPair\t%s\n' % (
            name, th, th-BASE,
            ('0x%X' % nat) if nat else '', ('0x%X' % (nat-BASE)) if nat else '',
            how or '', 'high' if nat else 'thunk-only'))
json.dump({'unique_names': len(pairs), 'rows': len(rows),
           'with_native': sum(1 for r in rows if r[2])},
          io.open('out/symbols_stats.json','w'), indent=1)
print("\n样本:")
for r in rows[:12]:
    print("  %-34s thunk=0x%X native=%s" % (r[0], r[1], ('0x%X'%r[2]) if r[2] else '-'))
