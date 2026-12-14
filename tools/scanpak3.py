# scanpak3.py -- 全游戏 Kismet 扫描（通用 pak 索引 + 容错）
import struct, sys, os, io, json
sys.path.insert(0, r"tools")
from pakindex import Pak
from uasset_parse import parse_summary, read_names, read_imports
from kismet_extract import extract_bc, refs

pak_path, out_path = sys.argv[1], sys.argv[2]
p = Pak(pak_path).parse()
ents = p.entries()
by_path = {}
for i,(path,off,sz,fl) in enumerate(ents): by_path[path] = i
f = open(pak_path, "rb")
result = {}; nfunc = 0; nasset = 0
for i,(path,off,sz,fl) in enumerate(ents):
    if not path.lower().endswith(".uasset") or not off or not sz: continue
    uexp_path = path[:-7] + ".uexp"
    if uexp_path not in by_path: continue
    try:
        f.seek(off); raw = f.read(min(sz+64, 8<<20))
        m = raw.find(b"\xc1\x83\x2a\x9e")
        if m < 0: continue
        d = raw[m:m+sz]
        o = parse_summary(d); names = read_names(d,o); imports = read_imports(d,o,names)
        j = by_path[uexp_path]; _,o2,s2,_ = ents[j]
        if not s2 or s2 > 64<<20: continue
        # FPakEntry 头部为 48 + 1(加密标志) + 4*块数; 本游戏全部 pak 实测为 53
        _HDR = 53
        f.seek(o2); uexp = f.read(min(s2+_HDR, 64<<20))[_HDR:_HDR+s2]
        U = len(d); got = []
        for k in range(o["exp_count"]):
            q = o["exp_offset"] + k*104
            if q < 0 or q+40 > len(d): break
            cls,sup,tpl,outr,nidx,nnum = struct.unpack_from("<6i", d, q)
            ssz,soff = struct.unpack_from("<qq", d, q+28)
            if cls >= 0: continue
            jj = -cls-1
            if jj >= len(imports) or imports[jj][3] != "Function": continue
            rel = soff - U
            if rel < 0 or rel+ssz > len(uexp): continue
            bc = extract_bc(uexp[rel:rel+ssz])
            if bc and len(bc) >= 3:
                got.append({"export":k,"name":names[nidx] if 0<=nidx<len(names) else "?",
                            "bc_len":len(bc),"bc":bc.hex(),"refs":refs(bc,names,20)})
        if got:
            nasset += 1; nfunc += len(got); result[path] = {"names":names,"funcs":got}
            print("%-64s %2d" % (path[:64], len(got)))
    except Exception as ex:
        continue
f.close()
json.dump(result, io.open(out_path,"w",encoding="utf-8"), ensure_ascii=False)
print("=== %s: 资产 %d, 函数 %d ===" % (os.path.basename(pak_path), nasset, nfunc))
