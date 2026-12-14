#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# extract_one_bp.py -- 从 pak 中提取单个蓝图资产并导出字节码（语料格式）
import sys, os, io, json, struct
sys.path.insert(0, "tools")
from pakindex import Pak
from uasset_parse import parse_summary, read_names
from kismet_extract import extract_bc, refs

def main():
    pak_path, asset_rel, out_json = sys.argv[1], sys.argv[2], sys.argv[3]
    p = Pak(pak_path).parse()
    ents = {e[0]: e for e in p.entries()}
    if asset_rel not in ents:
        cand = [k for k in ents if k.endswith(asset_rel)]
        if not cand:
            print("asset not found: " + asset_rel); return 1
        asset_rel = cand[0]
    ue_rel = asset_rel[:-7] + ".uexp"
    ea = ents[asset_rel]; ee = ents.get(ue_rel)
    p.f.seek(ea[1] + 53); A = p.f.read(ea[2])
    U = b""
    if ee:
        p.f.seek(ee[1] + 53); U = p.f.read(ee[2])
    p.f.close()
    o = parse_summary(A); names = read_names(A, o)
    UL = len(A)
    funcs = []
    for i in range(o["exp_count"]):
        q = o["exp_offset"] + i * 104
        cls, sup, tpl, outr, nidx, nnum = struct.unpack_from("<6i", A, q)
        ssz, soff = struct.unpack_from("<qq", A, q + 28)
        nm = names[nidx] if 0 <= nidx < len(names) else "?"
        rel = soff - UL
        if rel < 0 or rel + ssz > len(U): continue
        seg = U[rel:rel + ssz]
        bc = extract_bc(seg)
        if bc and len(bc) >= 3:
            funcs.append({"export": i, "name": nm, "size": ssz, "bc_len": len(bc),
                          "bc": bc.hex(), "refs": refs(bc, names)})
    res = {asset_rel: {"names": names, "funcs": funcs}}
    io.open(out_json, "w", encoding="utf-8").write(json.dumps(res, ensure_ascii=False, indent=1))
    print("%s: 导出 %d, 含字节码函数 %d" % (asset_rel, o["exp_count"], len(funcs)))
    for f in funcs:
        print("   %-56s %4dB" % (f["name"][:56], f["bc_len"]))
    return 0

if __name__ == "__main__":
    sys.exit(main())

