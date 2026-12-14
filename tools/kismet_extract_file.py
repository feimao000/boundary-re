#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# kismet_extract_file.py -- 直接从工程 Content 下的 uasset/uexp 文件提取蓝图字节码
import struct, sys, os, json, io
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__))))

from uasset_parse import parse_summary, read_names

def extract_bc(seg):
    """在导出数据里定位 Script 数组 [i32 count][bytes]。
    策略: 从候选起点扫描, 要求 count 合理且字节码恰好以 0x53(EndOfScript) 结尾。"""
    n = len(seg)
    best = None
    for q in range(0, n - 8):
        cnt = struct.unpack_from("<i", seg, q)[0]
        if cnt < 3 or cnt > 300000: continue
        end = q + 4 + cnt
        if end > n: continue
        if seg[end - 1] != 0x53: continue
        # 必须以 EndOfScript 结尾, 且第一个字节是合法 opcode
        if seg[q + 4] not in (0x04, 0x0B, 0x4C, 0x1B, 0x1C, 0x00, 0x01, 0x0F, 0x4D, 0x0D, 0x00):
            continue
        cand = seg[q + 4:end]
        if best is None or len(cand) > len(best):
            best = cand
    return best

def extract_asset(uasset_path, uexp_path, root_for_name):
    A = io.open(uasset_path, "rb").read()
    U = io.open(uexp_path, "rb").read()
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
            funcs.append({"name": nm, "size": ssz, "bc_len": len(bc), "bc": bc.hex()})
    return names, funcs

def main():
    root = sys.argv[1]
    out_json = sys.argv[2]
    result = {}
    nasset = 0; nfunc = 0
    for dirpath, dirs, files in os.walk(root):
        for fn in files:
            if not fn.endswith(".uasset"): continue
            up = os.path.join(dirpath, fn)
            xp = up[:-7] + ".uexp"
            if not os.path.exists(xp): continue
            try:
                names, funcs = extract_asset(up, xp, root)
            except Exception:
                continue
            if funcs:
                rel = os.path.relpath(up, root).replace("\\", "/")[:-7]
                result["/Game/" + rel] = {"names": names, "funcs": funcs}
                nasset += 1; nfunc += len(funcs)
    io.open(out_json, "w", encoding="utf-8").write(json.dumps(result, ensure_ascii=False))
    print("资产=%d 函数=%d -> %s" % (nasset, nfunc, out_json))

if __name__ == "__main__":
    main()
