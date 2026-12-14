# -*- coding: utf-8 -*-
"""fnamepool.py - 静态解析 UE4.27 FNameEntry 块，恢复名字表
FNameEntryHeader: bit0=bIsWide, bit1..15=Len ; 之后是 chars + '\0'"""
import pefile, struct, sys, json, io, re

EXE = r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"

def load_sections():
    pe = pefile.PE(EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    out = []
    for s in pe.sections:
        nm = s.Name.rstrip(b'\0').decode('latin1')
        if nm in ('.rdata', '.data'):
            out.append((nm, s.PointerToRawData, s.SizeOfRawData, base + s.VirtualAddress))
    return out

def try_block(buf, off, min_entries=16, max_scan=0x20000):
    """从 off 开始按 FNameEntry 格式连续解析，返回 (成功条数, [(name, entry_off)])"""
    entries = []
    p = off
    end = min(len(buf), off + max_scan)
    while p + 3 <= end and len(entries) < 512:
        h = struct.unpack_from('<H', buf, p)[0]
        wide = h & 1
        ln = h >> 1
        if ln == 0 or ln > 200:
            break
        if wide:
            need = p + 4 + ln*2
            if need > end: break
            raw = buf[p+4:p+4+ln*2]
            try: s = raw.decode('utf-16le')
            except Exception: break
            if not all(32 <= ord(c) < 0x3000 for c in s): break
            p = need
        else:
            need = p + 2 + ln + 1
            if need > end: break
            raw = buf[p+2:p+2+ln]
            if not all(32 <= c < 127 for c in raw): break
            s = raw.decode('latin1')
            p = need
        entries.append((s, p))
        if buf[p-1] != 0: break
    return entries

def main():
    secs = load_sections()
    d = open(EXE,'rb').read()
    known = {'OnRep_PartNetworkConfig','K2_RestoreFocus','BroadcastFireMultiProjectile',
             'GetCurrentWeapon','ApplyRadialForce','AcceptInvitation'}
    blocks = []
    for nm, raw, size, va in secs:
        buf = d[raw:raw+size]
        # 用已知名字做引导：先定位到已知名字，再向前回溯到条目边界
        for kn in known:
            b = kn.encode('latin1')
            i = buf.find(b)
            while i >= 0:
                # 回溯：条目头应在 i-2 且 len 匹配
                cand = i - 2
                if cand >= 0:
                    h = struct.unpack_from('<H', buf, cand)[0]
                    if (h >> 1) == len(kn) and (h & 1) == 0:
                        # 向前走 64 条看能连多少
                        st = cand
                        for _ in range(64):
                            if st - 2 < 0: break
                            hh = struct.unpack_from('<H', buf, st-2)[0]
                            l2 = hh >> 1
                            if l2 == 0 or l2 > 200 or (hh & 1): break
                            st -= (2 + l2 + 1)
                        e = try_block(buf, st, 8)
                        if len(e) >= 8:
                            blocks.append((nm, raw, size, va, st, len(e), e[0][0], e[-1][0]))
                i = buf.find(b, i+1)
    # 去重
    seen=set(); uniq=[]
    for b in blocks:
        k=(b[0],b[4])
        if k in seen: continue
        seen.add(k); uniq.append(b)
    print("候选 FName 块: %d" % len(uniq))
    for nm, raw, size, va, st, n, first, last in uniq[:12]:
        print("  %-7s raw=0x%07X VA=0x%09X  entries=%d  首个=%s  末个=%s" % (nm, raw+st, va+st, n, first[:24], last[:24]))
    json.dump([{'sec':b[0],'raw_off':b[1]+b[4],'va':b[3]+b[4],'entries':b[5]} for b in uniq],
              io.open('out/fname_blocks.json','w'), indent=1)
    print("\n写入 out/fname_blocks.json")

if __name__ == '__main__':
    main()
