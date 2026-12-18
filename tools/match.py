import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
# -*- coding: utf-8 -*-
"""match.py - C 阶段逐函数匹配对拍
用法: python tools/match.py <source.cpp> <native_rva> [--symbol NAME]
流程: cl.exe 编译 -> 从 .obj 取该函数机器码 -> 与 exe 原函数按指令序列归一化比对
"""
import subprocess, os, sys, struct, tempfile, json, re, io, argparse
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

ROOT = _RE
EXE  = os.path.join(ROOT, r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe")
CL   = (os.environ.get("PB_CL") or "cl.exe")
LLVMOBJDUMP = (os.environ.get("PB_LLVM_OBJDUMP") or "llvm-objdump.exe")

def exe_bytes(rva, n):
    d = open(EXE,'rb').read()
    pe = pefile.PE(EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    va = base + rva
    for s in pe.sections:
        lo = base + s.VirtualAddress; hi = lo + s.SizeOfRawData
        if lo <= va < hi:
            off = s.PointerToRawData + (va - lo)
            return d[off:off+n]
    return b''

def func_size(rva, fallback=0x400):
    """从 Ghidra 导出的 functions.tsv 取函数大小"""
    tsv = os.path.join(ROOT, 'out', 'functions.tsv')
    if os.path.exists(tsv):
        for ln in io.open(tsv, encoding='utf-8', errors='replace'):
            p = ln.rstrip('\n').split('\t')
            if len(p) >= 3:
                try:
                    if int(p[1], 16) == rva: return int(p[2])
                except Exception: pass
    return fallback

def norm_disasm(code, va):
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    out = []
    for i in md.disasm(code, va):
        m = i.mnemonic
        ops = i.op_str
        # 归一化：去掉绝对地址，保留结构
        ops = re.sub(r'0x[0-9a-f]+', 'IMM', ops)
        out.append('%s %s' % (m, ops))
        if m in ('ret','int3') and len(out) > 4: break
    return out

def compile_src(src, extra_flags):
    objd = tempfile.mkdtemp(prefix='match_')
    obj  = os.path.join(objd, 'out.obj')
    inc  = os.path.join(ROOT, r"_handoff\01-sdk")
    inc2 = os.path.join(ROOT, r"_handoff\07-skeleton\SDKHelper")
    cmd = [CL, '/nologo', '/c', '/std:c++20', '/EHsc', '/utf-8', '/O2', '/GS-', '/guard:cf',
           '/I', inc, '/I', inc2, '/Fo' + obj, src] + extra_flags
    r = subprocess.run(cmd, capture_output=True, text=True)
    return obj, r

def obj_func_bytes(obj, symbol):
    """用 llvm-objdump 反汇编 .obj，取指定符号的机器码"""
    r = subprocess.run([LLVMOBJDUMP, '-d', '--no-show-raw-insn', obj],
                       capture_output=True, text=True)
    raw = subprocess.run([LLVMOBJDUMP, '-d', obj], capture_output=True, text=True).stdout
    lines = raw.splitlines()
    out = []; inside = False
    for ln in lines:
        if '>:' in ln:
            inside = (symbol in ln)
            continue
        if inside:
            m = re.match(r'\s*([0-9a-f]+):\s*((?:[0-9a-f]{2} )+)', ln)
            if m: out.append(bytes.fromhex(m.group(2).replace(' ','')))
            elif ln.strip() == '': break
    return b''.join(out)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src'); ap.add_argument('rva'); ap.add_argument('--symbol', default=None)
    ap.add_argument('--flags', default='')
    a = ap.parse_args()
    rva = int(a.rva, 16)
    sym = a.symbol or os.path.splitext(os.path.basename(a.src))[0]
    size = func_size(rva)
    orig = exe_bytes(rva, size)
    print("original @0x%X size=%d" % (rva, size))

    obj, r = compile_src(a.src, a.flags.split())
    if r.returncode != 0:
        print("COMPILE FAILED:\n" + (r.stdout or '') + (r.stderr or '')); return
    mine = obj_func_bytes(obj, sym)
    print("compiled bytes: %d" % len(mine))
    if not mine:
        print("WARN: 未从 obj 找到符号 %s" % sym); return

    exact = orig[:len(mine)] == mine
    no = norm_disasm(orig, rva)
    nm = norm_disasm(mine, rva)
    same = sum(1 for x,y in zip(no,nm) if x==y)
    pct = 100.0*same/max(len(no),len(nm),1)
    print("byte-exact : %s" % exact)
    print("insn match : %d/%d = %.1f%%  (mine %d insns)" % (same, len(no), pct, len(nm)))
    for i,(x,y) in enumerate(zip(no,nm)):
        if x != y:
            print("  first diff #%d:\n    orig: %s\n    mine: %s" % (i,x,y)); break
    json.dump({'rva':rva,'byte_exact':exact,'insn_pct':pct,'orig_size':size,
               'mine_size':len(mine)}, io.open(os.path.join(ROOT,'out','last_match.json'),'w'), indent=1)

if __name__ == '__main__':
    main()
