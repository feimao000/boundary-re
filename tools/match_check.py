# match_check.py -- C 阶段匹配校验器
# 用法: python match_check.py <rva> <source.cpp> [--size N]
# 流程: cl.exe /O2 编译 -> 提取 .text 字节 -> 与原始函数字节比对（掩码 rel32 位移）
import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import subprocess, sys, os, re, tempfile, struct

CL = (os.environ.get("PB_CL") or "cl.exe")
DUMPBIN = (os.environ.get("PB_DUMPBIN") or "dumpbin.exe")
EXE = r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"

def orig_bytes(rva, size):
    import pefile
    d = open(EXE, "rb").read(); pe = pefile.PE(EXE, fast_load=True); B = pe.OPTIONAL_HEADER.ImageBase
    for s in pe.sections:
        lo = B + s.VirtualAddress; hi = lo + max(s.Misc_VirtualSize, s.SizeOfRawData)
        if lo <= B + rva < hi:
            off = s.PointerToRawData + (B + rva - lo)
            return d[off:off+size]
    raise ValueError("rva")

def compile_bytes(src):
    d = tempfile.mkdtemp()
    obj = os.path.join(d, "m.obj")
    r = subprocess.run([CL, "/c", "/O2", "/GS-", "/nologo", "/Fo"+obj, src], capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stdout); print(r.stderr); raise SystemExit("compile failed")
    r = subprocess.run([DUMPBIN, "/disasm", "/nologo", obj], capture_output=True, text=True)
    out = r.stdout
    # 解析 dumpbin 输出的十六进制字节
    data = bytearray()
    for line in out.splitlines():
        m = re.match(r"^\s+[0-9A-F]+:\s+((?:[0-9A-F]{2}\s+)+)", line)
        if m:
            for b in m.group(1).split():
                data.append(int(b, 16))
            continue
        # dumpbin 长指令的续行: 只有十六进制字节、无地址
        m2 = re.match(r"^\s+([0-9A-F]{2}(?:\s+[0-9A-F]{2})*)\s*$", line)
        if m2:
            for b in m2.group(1).split():
                data.append(int(b, 16))
    return bytes(data)

def mask_rel_call_bytes(a, b):
    """掩码所有重定位: E8/E9 rel32, 以及 48 8D/8B xx rel32 (lea/mov rip 相对)"""
    a = bytearray(a); b = bytearray(b)
    i = 0
    while i < len(a) - 4:
        if a[i] in (0xE8, 0xE9) and b[i] == a[i]:
            for k in range(1, 5):
                a[i+k] = 0; b[i+k] = 0
            i += 5
            continue
        if a[i] in (0x48, 0x4C) and a[i+1] in (0x8D, 0x8B) and (a[i+2] & 0xC7) == 0x05 and b[i] == a[i] and b[i+1] == a[i+1] and b[i+2] == a[i+2]:
            for k in range(3, 7):
                a[i+k] = 0; b[i+k] = 0
            i += 7
            continue
        i += 1
    return bytes(a) == bytes(b), bytes(a), bytes(b)

def main():
    rva = int(sys.argv[1], 16); src = sys.argv[2]
    size = int(sys.argv[3]) if len(sys.argv) > 3 else None
    ob = orig_bytes(rva, size) if size else orig_bytes(rva, 64)
    if size is None:
        ob = orig_bytes(rva, len(compile_bytes(src)))
    cb = compile_bytes(src)
    print("原始 (%d B): %s" % (len(ob), ob.hex(" ")))
    print("编译 (%d B): %s" % (len(cb), cb.hex(" ")))
    if len(ob) != len(cb):
        print("长度不同: %d vs %d -> 不匹配" % (len(ob), len(cb))); return 1
    ok, ma, mb = mask_rel_call_bytes(ob, cb)
    print("掩码比较: %s" % ("MATCH" if ok else "DIFF"))
    if not ok:
        for i in range(len(ob)):
            if ma[i] != mb[i]: print("  差异 @%d: %02X vs %02X" % (i, ma[i], mb[i]))
    return 0 if ok else 1

if __name__ == "__main__":
    sys.exit(main())
