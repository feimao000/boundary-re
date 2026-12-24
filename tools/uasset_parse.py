#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# uasset_parse.py -- UE4.27 cooked .uasset 解析器 (D 阶段基础工具)
# 已解: 包摘要核心字段 / 名字表(FString+u32 hash) / 导入表
# 待补: 导出表 / .uexp 关联 / UFunction Script(Kismet) 提取
import struct, sys

class R:
    def __init__(self, d): self.d = d; self.p = 0
    def u32(self):
        v = struct.unpack_from("<I", self.d, self.p)[0]; self.p += 4; return v
    def i32(self):
        v = struct.unpack_from("<i", self.d, self.p)[0]; self.p += 4; return v
    def fstr(self):
        n = self.i32()
        if n == 0: return ""
        if n > 0:
            s = self.d[self.p:self.p+n-1].decode("utf-8", "replace"); self.p += n
        else:
            n = -n
            s = self.d[self.p:self.p+2*n-2].decode("utf-16le", "replace"); self.p += 2*n
        return s
    def guid(self):
        g = self.d[self.p:self.p+16]; self.p += 16; return g.hex()

def parse_summary(d):
    r = R(d); o = {}
    o["tag"] = r.u32()
    if o["tag"] != 0x9E2A83C1: raise ValueError("bad magic 0x%X" % o["tag"])
    o["legacy"] = r.i32()
    if o["legacy"] != 0: o["legacy_ue3"] = r.i32()
    o["ue4"] = r.i32(); o["licensee"] = r.i32()
    if o["legacy"] != 0:
        cc = r.i32()
        for _ in range(cc): r.guid(); r.i32()
    o["total_header"] = r.i32(); o["folder"] = r.fstr(); o["flags"] = r.u32()
    o["name_count"] = r.i32(); o["name_offset"] = r.i32()
    o["gath_count"] = r.i32(); o["gath_offset"] = r.i32()
    o["exp_count"] = r.i32(); o["exp_offset"] = r.i32()
    o["imp_count"] = r.i32(); o["imp_offset"] = r.i32()
    o["dep_offset"] = r.i32(); o["thumb_offset"] = r.i32(); o["guid"] = r.guid()
    return o

def read_names(d, o):
    r = R(d); r.p = o["name_offset"]; names = []
    for _ in range(o["name_count"]):
        names.append(r.fstr()); r.u32()   # 每个名字后跟 4 字节哈希
    return names

def read_imports(d, o, names):
    # FObjectImport: ClassPackage(FName 8B) ClassName(FName 8B) OuterIndex(4B) ObjectName(FName 8B) = 28B
    out = []
    def nm(idx):
        # FName index 0 is names[0] (e.g. "/Game/Online/GameState/PBGameState_BP"),
        # NOT the literal "None". "None" simply lives at some other name index.
        # Treating 0 as "None" silently dropped the parent-package import of
        # PBGameState_Rush_BP (outer=-24 -> package name[0]); fixed 2026-12-24.
        if idx < 0: return "<imp %d>" % (-idx - 1)
        return names[idx] if idx < len(names) else "<bad %d>" % idx
    for i in range(o["imp_count"]):
        p = o["imp_offset"] + i * 28
        ci = struct.unpack_from("<i", d, p)[0]
        mi = struct.unpack_from("<i", d, p + 8)[0]
        oi = struct.unpack_from("<i", d, p + 16)[0]
        ni = struct.unpack_from("<i", d, p + 20)[0]
        out.append((nm(ci), nm(mi), oi, nm(ni)))
    return out

def main():
    if len(sys.argv) < 2: sys.exit(__doc__ if False else "usage: uasset_parse.py <file.uasset>")
    d = open(sys.argv[1], "rb").read()
    o = parse_summary(d); names = read_names(d, o); imps = read_imports(d, o, names)
    print("file=%s size=%d" % (sys.argv[1], len(d)))
    print("ue4=%d licensee=%d flags=0x%X header=%d" % (o["ue4"], o["licensee"], o["flags"], o["total_header"]))
    print("names=%d@0x%X exports=%d@0x%X imports=%d@0x%X" % (
        o["name_count"], o["name_offset"], o["exp_count"], o["exp_offset"], o["imp_count"], o["imp_offset"]))
    print("package=%r" % (names[0] if names else "?"))
    for i, (cp, cn, outer, on) in enumerate(imps[:6]):
        print("  import[%d]: %s.%s outer=%d obj=%s" % (i, cp, cn, outer, on))

if __name__ == "__main__":
    main()
