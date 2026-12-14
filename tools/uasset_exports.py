#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# uasset_exports.py -- 解析 cooked .uasset 的导出表（stride=104 已实测验证 79/79）
# 布局: ClassIndex i32 | SuperIndex i32 | TemplateIndex i32 | OuterIndex i32
#       ObjectName (i32,i32) | ObjectFlags u32 | SerialSize i64 | SerialOffset i64 | 尾 64B(可选字段)
import struct, sys
sys.path.insert(0, r"tools")
from uasset_parse import parse_summary, read_names

STRIDE = 104
def read_exports(d, o, names):
    out = []
    for i in range(o["exp_count"]):
        p = o["exp_offset"] + i * STRIDE
        cls, sup, tpl, outr, nidx, nnum = struct.unpack_from("<6i", d, p)
        flags, = struct.unpack_from("<I", d, p + 24)
        size, off = struct.unpack_from("<qq", d, p + 28)
        nm = names[nidx] if 0 <= nidx < len(names) else "<bad %d>" % nidx
        out.append(dict(idx=i, cls=cls, sup=sup, tpl=tpl, outr=outr,
                        name=nm, flags=flags, size=size, off=off))
    return out

def main():
    if len(sys.argv) < 2:
        sys.exit("usage: uasset_exports.py <file.uasset> [limit]")
    d = open(sys.argv[1], "rb").read()
    o = parse_summary(d); names = read_names(d, o)
    exps = read_exports(d, o, names)
    print("exports=%d stride=%d" % (len(exps), STRIDE))
    lim = int(sys.argv[2]) if len(sys.argv) > 2 else 20
    for e in exps[:lim]:
        print("  #%-3d cls=%-4d outr=%-4d %-48s flags=0x%X size=%-6d off=0x%X" % (
            e["idx"], e["cls"], e["outr"], e["name"][:48], e["flags"], e["size"], e["off"]))

if __name__ == "__main__":
    main()
