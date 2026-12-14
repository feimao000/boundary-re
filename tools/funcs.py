# -*- coding: utf-8 -*-
"""funcs.py - function inventory + callgraph + string-xref naming hints -> SQLite.
Usage: python tools/funcs.py <binary> [--db db/<name>.sqlite] [--min-size N]"""
import sys, os, json, struct, sqlite3, argparse, collections

STR_MIN = 4
def printable(b):
    if len(b) < STR_MIN: return None
    try: s = b.decode('ascii')
    except Exception: return None
    if all(32 <= ord(c) < 127 for c in s): return s
    return None

def load(path):
    data = open(path, 'rb').read()
    info = {'path': os.path.abspath(path), 'raw': data}
    if data[:2] == b'MZ':
        import pefile
        pe = pefile.PE(data=data, fast_load=True)
        pe.parse_data_directories(directories=[
            pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT'],
            pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT']])
        info['kind'] = 'PE'
        info['bits'] = 64 if pe.FILE_HEADER.Machine == 0x8664 else 32
        info['base'] = pe.OPTIONAL_HEADER.ImageBase
        info['entry'] = info['base'] + pe.OPTIONAL_HEADER.AddressOfEntryPoint
        secs = []
        for s in pe.sections:
            secs.append({'name': s.Name.rstrip(b'\x00').decode('latin1'),
                         'va': info['base'] + s.VirtualAddress,
                         'raw': pe.get_offset_from_rva(s.VirtualAddress),
                         'vsize': max(s.Misc_VirtualSize, s.SizeOfRawData),
                         'rva': s.VirtualAddress,
                         'flags': s.Characteristics})
        info['sections'] = secs
        info['raw_base_delta'] = 0
        imps = {}
        for e in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', []) or []:
            for i in e.imports:
                if i.address: imps[info['base'] + (i.address - info['base'])] = (e.dll.decode('latin1'), (i.name or b'').decode('latin1'))
        info['imports'] = imps
        exps = {}
        for e in getattr(pe, 'DIRECTORY_ENTRY_EXPORT', []) or []:
            for s in getattr(e, 'symbols', []):
                exps[info['base'] + s.address] = (s.name or b'').decode('latin1')
        info['exports'] = exps
    elif data[:4] == b'\x7fELF':
        from elftools.elf.elffile import ELFFile
        import io
        ef = ELFFile(io.BytesIO(data))
        info['kind'] = 'ELF'; info['bits'] = ef.elfclass
        info['base'] = min((s['sh_addr'] for s in ef.iter_sections() if s['sh_addr']), default=0)
        info['entry'] = ef['e_entry']
        secs = []
        for s in ef.iter_sections():
            if s['sh_type'] == 'SHT_NOBITS': continue
            secs.append({'name': s.name, 'va': s['sh_addr'], 'raw': s['sh_offset'],
                         'vsize': s['sh_size'], 'rva': s['sh_addr'], 'flags': s['sh_flags']})
        info['sections'] = secs
        info['raw_base_delta'] = 0
        info['imports'] = {}; info['exports'] = {}
    else:
        raise SystemExit('unsupported format')
    return info

def is_exec(sec):
    if 'flags' not in sec: return False
    if info_kind == 'PE': return bool(sec['flags'] & 0x20000000)
    return bool(sec['flags'] & 0x4)

def read_va(info, va, n):
    for s in info['sections']:
        if s['va'] <= va < s['va'] + s['vsize']:
            off = s['raw'] + (va - s['va'])
            return info['raw'][off:off+n]
    return b''

def main():
    global info_kind
    ap = argparse.ArgumentParser()
    ap.add_argument('file'); ap.add_argument('--db'); ap.add_argument('--min-size', type=int, default=8)
    a = ap.parse_args()
    info = load(a.file); info_kind = info['kind']
    name = os.path.splitext(os.path.basename(a.file))[0]
    db = a.db or os.path.join('db', name + '.sqlite')
    os.makedirs(os.path.dirname(db) or '.', exist_ok=True)

    from capstone import Cs, CS_ARCH_X86, CS_MODE_32, CS_MODE_64, CS_OP_IMM, CS_OP_MEM, CS_GRP_JUMP, CS_GRP_CALL
    md = Cs(CS_ARCH_X86, CS_MODE_64 if info['bits'] == 64 else CS_MODE_32)
    md.detail = True
    from capstone.x86_const import X86_REG_RIP
    RIP_REG = X86_REG_RIP

    execs = [s for s in info['sections'] if is_exec(s)]
    if not execs: raise SystemExit('no executable section')

    starts = set(info['exports'].keys())
    starts.add(info['entry'])
    calls = collections.defaultdict(set)      # caller -> callees
    insn_of = {}                              # addr -> (mnemonic, size)
    strxref = collections.defaultdict(set)    # func -> strings
    insn_count = {}
    thunks = set()
    brk = set()                               # call/jmp targets = candidate starts

    # pass 1: linear sweep, collect targets + string refs
    per_insn = []
    for s in execs:
        buf = info['raw'][s['raw']: s['raw'] + s['vsize']]
        try:
            for ins in md.disasm(buf, s['va']):
                per_insn.append((ins.address, ins.mnemonic, ins.op_str, ins.size, ins))
                if ins.mnemonic in ('call','jmp') and ins.operands and ins.operands[0].type == CS_OP_IMM:
                    t = ins.operands[0].imm
                    brk.add(t)
                    calls[ins.address].add(t)
        except Exception: pass

    # prologue heuristic on top of call targets
    PAT = [b'\x48\x89\x5c\x24', b'\x48\x89\x74\x24', b'\x48\x83\xec', b'\x48\x81\xec', b'\x40\x53', b'\x40\x55',
           b'\x55\x8b\xec', b'\x8b\xff\x55\x8b\xec', b'\x55\x48\x8b\xec', b'\x48\x8b\xc4', b'\x53\x8b\xdc',
           b'\x56\x8b\xf4', b'\x83\xec\x10', b'\x81\xec']
    for s in execs:
        buf = info['raw'][s['raw']: s['raw'] + s['vsize']]
        for p in PAT:
            i = buf.find(p)
            while i >= 0:
                brk.add(s['va'] + i); i = buf.find(p, i+1)

    code_ranges = [(s['va'], s['va'] + s['vsize']) for s in execs]
    def in_code(x): return any(lo <= x < hi for lo, hi in code_ranges)
    starts |= {t for t in brk if in_code(t)}

    # attribute each insn to nearest preceding start; capture string refs
    starts_sorted = sorted(starts)
    import bisect
    cur = None
    for addr, mn, ops, size, ins in per_insn:
        i = bisect.bisect_right(starts_sorted, addr) - 1
        if i >= 0: cur = starts_sorted[i]
        if cur is None: continue
        insn_count[cur] = insn_count.get(cur, 0) + 1
        if mn == 'jmp' and 'rip' in ops or (mn == 'jmp' and ops.startswith('qword ptr [')):
            thunks.add(cur)
        # string refs: lea reg, [rip + X]  /  mov reg, offset X (32bit)
        for op in ins.operands:
            tgt = None
            if op.type == CS_OP_MEM and op.mem.base == RIP_REG:
                tgt = ins.address + ins.size + op.mem.disp
            elif op.type == CS_OP_MEM and info['bits'] == 32 and op.mem.base == 0 \
                    and op.mem.index == 0 and op.mem.disp:
                tgt = op.mem.disp
            elif op.type == CS_OP_IMM and info['bits'] == 64 and op.imm > 0x10000:
                tgt = op.imm
            if tgt is None: continue
            raw = read_va(info, tgt, 96)
            if not raw: continue
            z = raw.find(b'\x00')
            s_ = printable(raw[:z] if z >= 0 else raw)
            if s_: strxref[cur].add(s_)

    # build function table
    rows = []
    for i, st in enumerate(starts_sorted):
        nxt = starts_sorted[i+1] if i+1 < len(starts_sorted) else None
        size = (nxt - st) if nxt and nxt - st < 0x8000 else 0
        if size and size < a.min_size: continue
        rows.append({
            'addr': st, 'size': size, 'insns': insn_count.get(st, 0),
            'calls_out': len(calls.get(st, ())), 'is_thunk': st in thunks,
            'export': info['exports'].get(st, ''),
            'strings': sorted(strxref.get(st, set()))[:12],
        })
    # called_by
    called_by = collections.Counter()
    for c, ts in calls.items():
        for t in ts: called_by[t] += 1

    con = sqlite3.connect(db)
    con.execute('''CREATE TABLE IF NOT EXISTS funcs(addr INTEGER PRIMARY KEY, size INT, insns INT,
                   calls_out INT, called_by INT, is_thunk INT, export TEXT, strings TEXT, score REAL)''')
    con.execute('DELETE FROM funcs')
    for r in rows:
        r['called_by'] = called_by.get(r['addr'], 0)
        # naming-hint score: strings + fan-in + size
        sc = min(len(r['strings']), 6)*2.0 + min(r['called_by'], 20)*0.4 + (1.5 if r['export'] else 0) \
             + min(r['insns'], 300)/300.0*2 - (3 if r['is_thunk'] else 0)
        r['score'] = round(sc, 2)
        con.execute('INSERT INTO funcs VALUES(?,?,?,?,?,?,?,?,?)',
                    (r['addr'], r['size'], r['insns'], r['calls_out'], r['called_by'],
                     1 if r['is_thunk'] else 0, r['export'], json.dumps(r['strings'], ensure_ascii=False), r['score']))
    con.execute('''CREATE TABLE IF NOT EXISTS edges(caller INTEGER, callee INTEGER)''')
    con.execute('DELETE FROM edges')
    con.executemany('INSERT INTO edges VALUES(?,?)',
                    [(c, t) for c, ts in calls.items() for t in ts if in_code(t)])
    con.commit()

    named = sum(1 for r in rows if r['strings'])
    print('db        :', os.path.abspath(db))
    print('functions :', len(rows), ' (with string hints: %d, exports: %d, thunks: %d)' %
          (named, sum(1 for r in rows if r['export']), sum(1 for r in rows if r['is_thunk'])))
    print('edges     :', sum(len(v) for v in calls.values()))
    print('\ntop 15 by naming-hint score:')
    for r in sorted(rows, key=lambda x: -x['score'])[:15]:
        print('  %08x  size=%-5d insns=%-4d in=%-3d %-28s %s' % (
            r['addr'], r['size'], r['insns'], r['called_by'],
            (r['export'][:28] if r['export'] else ''),
            ('|'.join(r['strings'][:2]))[:70]))

if __name__ == '__main__':
    main()
