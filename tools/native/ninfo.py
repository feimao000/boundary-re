# ninfo.py -- native analysis helper for ProjectBoundary reverse engineering.
# usage:
#   python ninfo.py <method-regex> [--rows]      list symbol rows
#   python ninfo.py <method-regex> --thunk       disasm each thunk row + candidate real bodies
#   python ninfo.py --at 0x16986b0 [--dis N]     decompile head / disasm at an RVA
#   python ninfo.py --src 0x16986b0              print full decompiled source for containing function
import sys, os, re, struct, bisect, subprocess
OUT = r"C:\Users\33735\Desktop\Daily\RE\out"
EXE = r"C:\Users\33735\Desktop\Daily\RE\work\game\ProjectBoundary\Binaries\Win64\ProjectBoundarySteam-Win64-Shipping.exe"
# known exec-thunk param helper / decoy bodies (never the real semantic body)
HELPERS = {
    0x1BC15D0, 0x1BAE500, 0x1BADA00, 0x1BADD70, 0x1BAE710, 0x1B6A4D0, 0x1BD5980, 0x1BAD950,
    0x1BB7FA0, 0x1BDF2F0, 0x1BAE030, 0x1BB7EF0, 0x1BADAB0, 0x1BD59B0, 0x1BD59E0, 0x1BD5A00,
    0x1BDA000, 0x1BD5A20, 0x1BD5A40, 0x1BD5A60, 0x1BD5A80, 0x1BD5AA0, 0x1BD5AC0,
}
FUNCS = []          # (start, end, size)
_KEYS = []          # sorted start list for bisect
IDX = {}            # start -> (size, cpp)
SYMS = []           # rows
_exe = None
_md = None
_secs = []


def load():
    global FUNCS, IDX, SYMS, _KEYS
    for ln in open(os.path.join(OUT, "functions_pdata.tsv"), encoding="utf-8", errors="ignore"):
        p = ln.rstrip("\n").split("\t")
        if len(p) >= 3 and p[0].startswith("0x"):
            FUNCS.append((int(p[0], 16), int(p[1], 16), int(p[2])))
    FUNCS.sort()
    _KEYS = [f[0] for f in FUNCS]
    for ln in open(os.path.join(OUT, "src_index.tsv"), encoding="utf-8", errors="ignore"):
        p = ln.rstrip("\n").split("\t")
        if len(p) >= 3 and p[0].startswith("0x"):
            IDX[int(p[0], 16)] = (int(p[1]), p[2])
    for ln in open(os.path.join(OUT, "symbols_verified.tsv"), encoding="utf-8", errors="ignore"):
        p = ln.rstrip("\n").split("\t")
        if len(p) >= 8 and p[0] != "class":
            SYMS.append(p)


def load_exe():
    global _exe, _md, _secs
    if _exe is None:
        import capstone
        _exe = open(EXE, "rb").read()
        pe = struct.unpack_from("<I", _exe, 0x3c)[0]
        nsec = struct.unpack_from("<H", _exe, pe + 6)[0]
        opt = pe + 24
        m = struct.unpack_from("<H", _exe, pe + 20)[0]
        sect = opt + m
        secs = []
        for i in range(nsec):
            o = sect + i * 40
            vs, va, rs, ro = struct.unpack_from("<IIII", _exe, o + 8)
            secs.append((va, vs, ro, rs))
        _secs = secs
        _md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    return _exe, _md


def r2o(rva):
    load_exe()
    for va, vs, ro, rs in _secs:
        if va <= rva < va + vs:
            return ro + (rva - va), min(vs - (rva - va), rs - (rva - va) if rs else 0x100000)
    return None, 0


def disasm(rva, n=128, count=0):
    exe, md = load_exe()
    o, avail = r2o(rva)
    if o is None:
        return []
    out = []
    for ins in md.disasm(exe[o:o + n], 0x140000000 + rva):
        out.append(ins)
        if count and len(out) >= count:
            break
    return out


def containing(rva):
    i = bisect.bisect_right(_KEYS, rva) - 1
    if i >= 0 and FUNCS[i][0] <= rva < FUNCS[i][1]:
        return FUNCS[i]
    # fall back: next function start (rva is mid-code inside a merged chunk)
    if i + 1 < len(FUNCS):
        return FUNCS[i + 1]
    return None


def src_for(rva):
    f = containing(rva)
    if not f:
        return None
    if rva >= f[1]:
        return None
    s = f[0]
    fn = IDX.get(s, (0, None))[1]
    if not fn:
        # try same size lookup near
        for k in range(1, 6):
            if s + k in IDX:
                fn = IDX[s + k][1]
                break
    if not fn:
        return None
    return fn


def full_decomp(rva, maxbytes=3000):
    """Concatenate the per-.pdata-chunk decompiles that cover the function starting at rva."""
    exe, md = load_exe()
    o, avail = r2o(rva)
    lim = min(maxbytes, avail)
    end = rva
    for ins in md.disasm(exe[o:o + lim], 0x140000000 + rva):
        end = ins.address - 0x140000000 + ins.size
        if ins.mnemonic in ("ret", "int3"):
            break
    out = []
    for s, (sz, fn) in sorted(IDX.items()):
        if rva <= s < end:
            p = os.path.join(OUT, "src_pdata", fn)
            if os.path.exists(p):
                L = open(p, encoding="utf-8", errors="ignore").read().splitlines()
                out.append("// ---- chunk %s (0x%X..0x%X)" % (fn, s, s + sz))
                out.extend(L[3:])
    return "\n".join(out) if out else "(no decomp chunks for 0x%X..0x%X)" % (rva, end)


def decomp(rva, maxlines=None):
    fn = src_for(rva)
    if not fn:
        return "(no src for 0x%X)" % rva
    p = os.path.join(OUT, "src_pdata", fn)
    if not os.path.exists(p):
        p = os.path.join(OUT, "src_named", fn)
    if not os.path.exists(p):
        return "(missing %s)" % fn
    L = open(p, encoding="utf-8", errors="ignore").read().splitlines()
    return "\n".join(L if maxlines is None else L[:maxlines])


def call_targets(rva, size=None, maxbytes=600):
    exe, md = load_exe()
    o, avail = r2o(rva)
    f = containing(rva)
    lim = min(size or maxbytes, avail)
    tg = []
    for ins in md.disasm(exe[o:o + lim], 0x140000000 + rva):
        if ins.mnemonic in ("call", "jmp") and ins.op_str.startswith("0x"):
            t = int(ins.op_str, 16) - 0x140000000
            tg.append((ins.address - 0x140000000, t, ins.mnemonic))
        if ins.mnemonic == "ret":
            break
    return tg


def rows_for(pat):
    rx = re.compile(pat)
    return [r for r in SYMS if rx.search(r[0] + "." + r[1])]


def main():
    load()
    a = sys.argv[1:]
    if not a:
        print(__doc__); return
    if a[0] == "--at":
        rva = int(a[1], 16)
        n = int(a[a.index("--dis") + 1]) if "--dis" in a else 0
        if n:
            for ins in disasm(rva, n):
                print("%X: %-8s %s" % (ins.address - 0x140000000, ins.mnemonic, ins.op_str))
        else:
            print(decomp(rva, 160))
        return
    if a[0] == "--src":
        rva = int(a[1], 16)
        print(decomp(rva))
        return
    if a[0] == "--full":
        rva = int(a[1], 16)
        print(full_decomp(rva))
        return
    if a[0] == "--dis":
        rva = int(a[1], 16)
        n = int(a[2]) if len(a) > 2 else 256
        for ins in disasm(rva, n):
            print("%X: %-8s %s" % (ins.address - 0x140000000, ins.mnemonic, ins.op_str))
            if ins.mnemonic == "ret":
                break
        return
    pat = a[0]
    rows = rows_for(pat)
    for r in rows:
        print("== %s.%s thunk=%s native=%s hop=%s" % (r[0], r[1], r[3], r[4], r[5]))
        if "--rows" not in a:
            continue
        th = int(r[3], 16)
        f = containing(th)
        print("   thunk func:", "0x%X..0x%X size=%d" % f if f else None)
        if f:
            tg = call_targets(th, f[2] - (th - f[0]))
            real = [(x, y, m) for x, y, m in tg if y not in HELPERS and y != th and abs(y - th) > 0x1000]
            for at, t, m in tg:
                print("   %s @0x%X -> 0x%X %s" % (m, at, t, "HELPER" if t in HELPERS else ("REAL?" if (t >= 0x14000 and t < 0x1C00000) else "")))
            if "--bodies" in a:
                for at, t, m in real:
                    ff = containing(t)
                    print("   --- body 0x%X %s size=%s" % (t, "OK" if ff else "NOCONTAIN", ff[2] if ff else "?"))
                    print("\n".join(decomp(t, 30).splitlines()[:30]))


if __name__ == "__main__":
    main()
