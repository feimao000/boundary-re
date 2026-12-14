# scanpak2.py -- 全 pak Kismet 扫描（类过滤: 仅 Function）
import struct, pickle, sys, os, io, json
sys.path.insert(0, r"tools")
from uasset_parse import parse_summary, read_names, read_imports
from kismet_extract import extract_bc, refs

pak_path, pkl_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
entries, paths = pickle.load(open(pkl_path, "rb"))
by_path = {}
for idx,(off,sz,fl) in enumerate(entries): by_path[paths.get(idx,"")] = idx
f = open(pak_path, "rb")
result = {}; nfunc = 0; nasset = 0; skipped_class = 0
for idx,(off,sz,fl) in enumerate(entries):
    p = paths.get(idx,"")
    if not p.lower().endswith(".uasset"): continue
    uexp_path = p[:-7] + ".uexp"
    if uexp_path not in by_path: continue
    f.seek(off); raw = f.read(min(sz, 8<<20))
    m = raw.find(b"\xc1\x83\x2a\x9e")
    if m < 0: continue
    d = raw[m:m+sz]
    try:
        o = parse_summary(d); names = read_names(d,o); imports = read_imports(d,o,names)
    except Exception:
        continue
    o2,s2,_ = entries[by_path[uexp_path]]
    f.seek(o2); uexp = f.read(s2+48)[48:48+s2]
    U = len(d); got = []
    for i in range(o["exp_count"]):
        q = o["exp_offset"] + i*104
        cls,sup,tpl,outr,nidx,nnum = struct.unpack_from("<6i", d, q)
        ssz,soff = struct.unpack_from("<qq", d, q+28)
        if cls >= 0:
            skipped_class += 1; continue
        j = -cls-1
        if j >= len(imports) or imports[j][3] != "Function":
            skipped_class += 1; continue
        rel = soff - U
        if rel < 0 or rel+ssz > len(uexp): continue
        bc = extract_bc(uexp[rel:rel+ssz])
        if bc and len(bc) >= 3:
            got.append({"export":i,"name":names[nidx] if 0<=nidx<len(names) else "?",
                        "bc_len":len(bc),"bc":bc.hex(),"refs":refs(bc,names,20)})
    if got:
        nasset += 1; nfunc += len(got); result[p] = {"names":names,"funcs":got}
        print("%-64s %2d" % (p[:64], len(got)))
f.close()
json.dump(result, io.open(out_path,"w",encoding="utf-8"), ensure_ascii=False)
print("=== 资产 %d, 函数 %d, 跳过非Function导出 %d ===" % (nasset,nfunc,skipped_class))
