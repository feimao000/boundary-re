# -*- coding: utf-8 -*-
"""triage.py - static profiler for a dead-game binary.
Usage: python tools/triage.py <file> [--json out.json] [--no-scan]"""
import sys, os, json, math, struct, hashlib, argparse, collections

def entropy(b):
    if not b: return 0.0
    c = collections.Counter(b); n = len(b)
    return -sum((v/n)*math.log2(v/n) for v in c.values())

MAGIC = [(b'MZ','PE'), (b'\x7fELF','ELF'), (b'\xfe\xed\xfa\xce','MACHO'), (b'\xfe\xed\xfa\xcf','MACHO64'),
         (b'\xce\xfa\xed\xfe','MACHO'), (b'\xcf\xfa\xed\xfe','MACHO64'), (b'\xca\xfe\xba\xbe','FAT')]

PE_MACHINE = {0x14c:'x86', 0x8664:'x64', 0xaa64:'arm64', 0x1c0:'arm', 0x1c4:'armnt', 0x200:'ia64'}
ELF_MACHINE = {3:'x86', 62:'x64', 183:'arm64', 40:'arm', 243:'riscv'}

# MSVC Rich header product-id -> toolchain label (partial, extends as seen)
RICH = {0:'VS97', 1:'VS97', 2:'VS97', 3:'VS6', 4:'VS6', 5:'VS6', 6:'VS6', 7:'VS6', 8:'VS2002',
        9:'VS2003', 10:'VS2005', 11:'VS2005', 12:'VS2005', 13:'VS2008', 14:'VS2008', 15:'VS2008',
        16:'VS2010', 17:'VS2010', 18:'VS2012', 19:'VS2012', 20:'VS2013', 21:'VS2013', 22:'VS2013',
        23:'VS2015', 24:'VS2015', 25:'VS2015', 26:'VS2017', 27:'VS2017', 28:'VS2019', 29:'VS2019',
        30:'VS2022', 31:'VS2022', 32:'VS2022'}

def parse_rich(data):
    out = {}
    i = data.find(b'Rich')
    if i < 4: return out
    key = struct.unpack('<I', data[i+4:i+8])[0]
    j = data.find(struct.pack('<I', 0x536E6144 ^ key))
    if j < 0: return out
    p = j + 16
    prods = collections.Counter()
    while p + 8 <= i:
        cid, cnt = struct.unpack('<II', data[p:p+8])
        prod, build = (cid ^ key) >> 16, (cid ^ key) & 0xffff
        prods[(prod, build)] += cnt
        p += 8
    out['products'] = [{'id':k[0], 'label':RICH.get(k[0],'?'), 'build':k[1], 'count':v} for k,v in prods.most_common()]
    return out

def scan_rtti(data):
    names = set()
    for pre in (b'.?AV', b'.?AU'):
        s = 0
        while True:
            k = data.find(pre, s)
            if k < 0: break
            e = data.find(b'@@', k)
            if 0 < e - k < 300:
                try: names.add(data[k:e+2].decode('ascii'))
                except Exception: pass
            s = k + 4
    return sorted(names)

def prologues(buf, base):
    """heuristic function starts (x86/x64)"""
    pats = [b'\x48\x89\x5c\x24', b'\x48\x89\x74\x24', b'\x48\x83\xec', b'\x48\x81\xec',
            b'\x40\x53', b'\x40\x55', b'\x40\x56', b'\x40\x57', b'\x55\x8b\xec',
            b'\x8b\xff\x55\x8b\xec', b'\x55\x48\x8b\xec', b'\x48\x8b\xc4']
    hits = set()
    for p in pats:
        s = 0
        while True:
            k = buf.find(p, s)
            if k < 0: break
            hits.add(base + k); s = k + 1
    return hits

def call_targets(code_bytes, base, bits):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32, CS_MODE_64
    md = Cs(CS_ARCH_X86, CS_MODE_64 if bits == 64 else CS_MODE_32)
    md.detail = False
    tg = set(); n = 0
    try:
        for ins in md.disasm(code_bytes, base):
            n += 1
            if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
                try: tg.add(int(ins.op_str, 16))
                except Exception: pass
    except Exception: pass
    return tg, n

def triage(path):
    data = open(path, 'rb').read()
    rep = {'file': os.path.abspath(path), 'size': len(data),
           'sha256': hashlib.sha256(data).hexdigest(),
           'entropy': round(entropy(data[:1<<20]), 3), 'format': 'raw'}
    for m, f in MAGIC:
        if data.startswith(m): rep['format'] = f; break

    if rep['format'] == 'PE':
        import pefile
        pe = pefile.PE(data=data, fast_load=False)
        rep['arch'] = PE_MACHINE.get(pe.FILE_HEADER.Machine, hex(pe.FILE_HEADER.Machine))
        rep['pe'] = {
            'timestamp': pe.FILE_HEADER.TimeDateStamp,
            'timestamp_utc': __import__('datetime').datetime.fromtimestamp(
                pe.FILE_HEADER.TimeDateStamp, __import__('datetime').timezone.utc).isoformat()
                if pe.FILE_HEADER.TimeDateStamp else None,
            'characteristics': hex(pe.FILE_HEADER.Characteristics),
            'dll_characteristics': hex(pe.OPTIONAL_HEADER.DllCharacteristics),
            'subsystem': pe.OPTIONAL_HEADER.Subsystem,
            'imagebase': hex(pe.OPTIONAL_HEADER.ImageBase),
            'entrypoint': hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint),
            'is_dll': bool(pe.FILE_HEADER.Characteristics & 0x2000),
            'aslr': bool(pe.OPTIONAL_HEADER.DllCharacteristics & 0x40),
            'dep': bool(pe.OPTIONAL_HEADER.DllCharacteristics & 0x100),
            'is_dotnet': False,
        }
        secs = []
        for s in pe.sections:
            raw = s.get_data()
            secs.append({'name': s.Name.rstrip(b'\x00').decode('latin1'),
                         'va': hex(s.VirtualAddress), 'vsize': s.Misc_VirtualSize,
                         'rawsize': s.SizeOfRawData, 'entropy': round(entropy(raw), 3),
                         'exec': bool(s.Characteristics & 0x20000000),
                         'write': bool(s.Characteristics & 0x80000000)})
        rep['sections'] = secs
        # debug / pdb
        try:
            pe.parse_data_directories(directories=[
                pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_DEBUG'],
                pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT'],
                pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
                pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_RESOURCE'],
                pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG']])
        except Exception: pass
        pdb = []
        for e in getattr(pe, 'DIRECTORY_ENTRY_DEBUG', []) or []:
            ent = getattr(e, 'entry', None)
            if ent is not None and getattr(ent, 'PdbFileName', None):
                pdb.append({'pdb': ent.PdbFileName.rstrip('\x00') if isinstance(ent.PdbFileName,str) else ent.PdbFileName.decode('latin1','ignore').rstrip('\x00'),
                            'guid_age': hex(getattr(ent,'PdbSig',0)) + '/' + str(getattr(ent,'PdbAge',0)),
                            'timestamp': getattr(ent,'TimeDateStamp',0)})
        rep['pdb'] = pdb
        dd = getattr(pe.OPTIONAL_HEADER, 'DATA_DIRECTORY', [])
        rep['is_dotnet'] = bool(dd[14].VirtualAddress) if len(dd) > 14 else False
        imp = []
        for e in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', []) or []:
            imp.append({'dll': e.dll.decode('latin1'), 'count': len(e.imports)})
        rep['imports'] = imp
        rep['import_total'] = sum(i['count'] for i in imp)
        exp = []
        for e in getattr(pe, 'DIRECTORY_ENTRY_EXPORT', []) or []:
            for s in getattr(e, 'symbols', []):
                if s.name: exp.append(s.name.decode('latin1'))
        rep['exports_total'] = len(exp)
        rep['exports_sample'] = exp[:200]
        rep['rich'] = parse_rich(data)
        # packing heuristics
        red = []
        if rep['import_total'] <= 10: red.append('imports<=10 (possible packer or static CRT)')
        hi = [s['name'] for s in secs if s['exec'] and s['entropy'] > 7.2]
        if hi: red.append('high-entropy exec sections: ' + ','.join(hi))
        names = {s['name'] for s in secs}
        if any(n.startswith('UPX') for n in names): red.append('UPX section names present')
        if rep['is_dotnet']: red.append('CLR/.NET assembly')
        rep['red_flags'] = red
        bits = 64 if rep['arch'] == 'x64' else 32
        code = b''; code_base = 0
        for s in secs:
            if s['exec']:
                va = int(s['va'], 16)
                buf = data[pe.get_offset_from_rva(va): pe.get_offset_from_rva(va)+s['rawsize']] if s['rawsize'] else b''
                if not code: code, code_base = buf, va
    elif rep['format'] == 'ELF':
        from elftools.elf.elffile import ELFFile
        import io
        ef = ELFFile(io.BytesIO(data))
        rep['arch'] = ELF_MACHINE.get(ef['e_machine'], str(ef['e_machine']))
        rep['elf'] = {'type': ef['e_type'], 'entry': hex(ef['e_entry']), 'class': ef.elfclass,
                      'endian': ef['e_ident']['EI_DATA']}
        secs = []
        for sec in ef.iter_sections():
            raw = sec.data() if sec['sh_type'] != 'SHT_NOBITS' else b''
            secs.append({'name': sec.name, 'addr': hex(sec['sh_addr']), 'size': sec['sh_size'],
                         'entropy': round(entropy(raw), 3),
                         'exec': bool(sec['sh_flags'] & 0x4)})
        rep['sections'] = secs
        syms = 0; dyn = 0; comment = None
        for sec in ef.iter_sections():
            if sec.name in ('.symtab','.dynsym'):
                n = sec.num_symbols(); syms += n
                if sec.name == '.dynsym': dyn = n
            if sec.name == '.comment':
                try: comment = sec.data().decode('latin1').replace('\x00',' ').strip()
                except Exception: pass
        rep['symbols'] = {'total': syms, 'dynsym': dyn, 'comment': comment}
        bits = 64 if ef.elfclass == 64 else 32
        code = b''; code_base = 0
        for sec in ef.iter_sections():
            if sec['sh_flags'] & 0x4 and sec['sh_type'] == 'SHT_PROGBITS':
                code = sec.data(); code_base = sec['sh_addr']; break
    else:
        rep['arch'] = 'unknown'; bits = 32; code = data; code_base = 0

    rep['rtti_type_names'] = scan_rtti(data)
    rep['rtti_count'] = len(rep['rtti_type_names'])
    if code:
        tg, nins = call_targets(code, code_base, bits)
        pr = prologues(code, code_base)
        rep['code'] = {'bytes': len(code), 'instructions': nins,
                       'call_targets': len(tg), 'prologue_candidates': len(pr),
                       'est_functions': len(tg | pr)}
    rep['strings_interesting'] = sorted({s for s in _strings(data) if _interesting(s)})[:200]
    return rep

def _strings(data, minlen=5):
    out = set(); cur = bytearray()
    for b in data:
        if 32 <= b < 127: cur.append(b)
        else:
            if len(cur) >= minlen: out.add(cur.decode('latin1'))
            cur = bytearray()
    if len(cur) >= minlen: out.add(cur.decode('latin1'))
    return out

KEY = ('http', '\\', '/', '.dll', '.exe', '.dat', '.pak', '.bnd', '.xml', '.ini', '.cfg', '.txt',
       '.png', '.dds', '.tga', '.wav', '.ogg', '.bik', '.mp3', '.lua', '.py', '.json',
       'error', 'fail', 'cannot', 'invalid', 'version', 'debug', 'assert')
def _interesting(s):
    low = s.lower()
    return any(k in low for k in KEY) and len(s) < 200

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file'); ap.add_argument('--json'); ap.add_argument('--no-scan', action='store_true')
    a = ap.parse_args()
    r = triage(a.file)
    if a.no_scan: r.pop('strings_interesting', None)
    out = a.json or os.path.join(os.path.dirname(os.path.abspath(a.file)), '..', 'reports',
                                 os.path.basename(a.file) + '.triage.json')
    out = os.path.abspath(out)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    json.dump(r, open(out, 'w', encoding='utf-8'), indent=1, ensure_ascii=False)
    print(json.dumps({k: v for k, v in r.items() if k not in ('strings_interesting','exports_sample')},
                     indent=1, ensure_ascii=False)[:6000])
    print('\n>>> full report:', out)

if __name__ == '__main__':
    main()
