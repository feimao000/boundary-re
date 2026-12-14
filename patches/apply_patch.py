#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
apply_patch.py -- 对原版 Boundary exe 应用 12 字节挂载补丁 (生成 patched_final10 等价物)

用法:
    python apply_patch.py <原版exe> [输出exe]

前提: 原版 SHA256 = 181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843
"""
import sys, pefile

PATCHES = [
    # (RVA, 原字节, 新字节, 说明)
    (0x2F55C38, "b6", "b1",
     "挂载流: RSA恢复失败(-1)时 jle 改跳成功置位 (0x2F55CED)"),
    (0x2F5758E, "0f85a2000000", "e9a300000090",
     "FPakFile 初始化第二验签 fatal(1) 跳过"),
    (0x2F575A1, "0f858f000000", "e99000000090",
     "FPakFile 初始化第二验签 fatal(2) 跳过"),
    (0x2F5A03C, "00", "01",
     "LoadAndVerifySignature 失败路径 bIsSignatureVerified 写 1"),
    (0x2F576AB, "32c0", "b001",
     "读取门标志 FPakFile+0x249 强制 = 1"),
]

def rva2off(pe, rva):
    for s in pe.sections:
        lo = s.VirtualAddress
        hi = lo + max(s.Misc_VirtualSize, s.SizeOfRawData)
        if lo <= rva < hi:
            return s.PointerToRawData + (rva - lo)
    raise ValueError("RVA 越界: 0x%X" % rva)

def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    src = sys.argv[1]
    out = sys.argv[2] if len(sys.argv) > 2 else \
        src.rsplit(".", 1)[0] + ".patched.exe"
    d = bytearray(open(src, "rb").read())
    pe = pefile.PE(src, fast_load=True)
    for rva, old_hex, new_hex, desc in PATCHES:
        old = bytes.fromhex(old_hex); new = bytes.fromhex(new_hex)
        off = rva2off(pe, rva)
        cur = bytes(d[off:off+len(old)])
        assert cur == old, "0x%X 字节不匹配: %s (期望 %s)" % (rva, cur.hex(), old.hex())
        d[off:off+len(new)] = new
        print("[OK] RVA 0x%X: %s" % (rva, desc))
    open(out, "wb").write(d)
    import hashlib
    print("\n输出: %s" % out)
    print("SHA256: %s" % hashlib.sha256(bytes(d)).hexdigest())

if __name__ == "__main__":
    main()