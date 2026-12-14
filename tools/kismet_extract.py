#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# kismet_extract.py -- 从 cooked .uasset/.uexp 提取蓝图函数的 Kismet 字节码
# 判据: 字节码数组 = [i32 count][bytes]，bytes 以 ... 0x04/0x0B 0x53 结尾
#       (EX_Return / EX_Nothing / EX_EndOfScript)
# 用法: python kismet_extract.py <assets_dir> <pak_path> <pak_index.pkl>
import struct, pickle, sys, os, json, io

def find_uexp(pak, entries, paths, uasset_path):
    base = uasset_path[:-7]
    for idx,(off,sz,fl) in enumerate(entries):
        if paths.get(idx,"").lower() == (base+".uexp").lower():
            f=open(pak,'rb'); f.seek(off); d=f.read(sz+48)[48:48+sz]; f.close()
            return d
    return None

def extract_bc(seg):
    """在导出数据中定位 Kismet 字节码数组（反向单次扫描）"""
    cands = [seg.rfind(b"\x04\x53"), seg.rfind(b"\x0b\x53"), seg.rfind(b"\x2f\x53")]
    p = max(cands)
    if p < 0:
        return None
    target = p + 2  # 两字节模式: p 处为 0x04/0x0B/0x2F, p+1 处为 0x53
    best = None
    for q in range(p - 3, -1, -1):
        n = struct.unpack_from("<i", seg, q)[0]
        if 0 < n <= 200000 and q + 4 + n == target:
            best = seg[q+4:target]
            break
    return best

def refs(bc, names, limit=40):
    out=[]
    for i in range(len(bc)-8):
        idx,num = struct.unpack_from("<2i", bc, i)
        if 0 <= idx < len(names) and num == 0 and names[idx] != "None":
            s=names[idx]
            if s and s not in out: out.append(s)
        if len(out)>=limit: break
    return out

def main():
    assets_dir, pak_path, pkl = sys.argv[1], sys.argv[2], sys.argv[3]
    entries, paths = pickle.load(open(pkl,"rb"))
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from uasset_parse import parse_summary, read_names
    result={}
    for fn in sorted(os.listdir(assets_dir)):
        if not fn.lower().endswith(".uasset"): continue
        up=os.path.join(assets_dir, fn)
        d=open(up,'rb').read()
        try:
            o=parse_summary(d); names=read_names(d,o)
        except Exception:
            continue
        # 找对应 uexp（基名精确匹配，避免 Actor_ 前缀误匹配）
        asset_rel=None
        for pp in paths.values():
            if pp.lower().endswith(".uasset") and pp.lower().split("/")[-1]==fn.lower():
                asset_rel=pp; break
        if asset_rel is None: continue
        uexp_rel=asset_rel[:-7]+".uexp"
        uexp=None
        for idx,(off,sz,fl) in enumerate(entries):
            if paths.get(idx,"")==uexp_rel:
                f=open(pak_path,'rb'); f.seek(off); uexp=f.read(sz+48)[48:48+sz]; f.close()
                break
        if uexp is None: continue
        U=len(d)
        funcs=[]
        for i in range(o["exp_count"]):
            q=o["exp_offset"]+i*104
            cls,sup,tpl,outr,nidx,nnum=struct.unpack_from("<6i",d,q)
            ssz,soff=struct.unpack_from("<qq",d,q+28)
            nm=names[nidx] if 0<=nidx<len(names) else "?"
            rel=soff-U
            if rel<0 or rel+ssz>len(uexp): continue
            seg=uexp[rel:rel+ssz]
            bc=extract_bc(seg)
            if bc and len(bc)>=3:
                funcs.append({"export":i,"name":nm,"size":ssz,"bc_len":len(bc),
                              "bc":bc.hex(),"refs":refs(bc,names)})
        if funcs:
            result[fn]={"names":names,"funcs":funcs}
            print("%-50s %d 个含字节码函数" % (fn, len(funcs)))
            for r in funcs[:6]:
                print("   #%-2d %-42s bc=%dB refs=%s" % (r["export"],r["name"][:42],r["bc_len"],r["refs"][:5]))
    json.dump(result, io.open(r"out/kismet_functions.json","w",encoding="utf-8"), ensure_ascii=False, indent=1)
    print("写出 out/kismet_functions.json")

if __name__=="__main__":
    main()
