import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
# native_lookup.py -- locate the decompiled native body for a PBRecomp placeholder name.
# usage: python native_lookup.py <regex over class.method> [--lines N]
# symbols_verified.tsv columns: class method name thunk_rva native_rva hop confidence source
# Lesson (round 1 audit): native_rva often points at a 164-byte TLS lazy-init stub (e.g. 0x1BADA00
# for OnConfirm); the real body is the callee inside the exec thunk (thunk_rva file).
import sys, re, os
OUT = os.path.join(_RE, "out")
IDX = {}
for ln in open(os.path.join(OUT, "src_index.tsv"), encoding="utf-8", errors="ignore"):
    p = ln.rstrip("\n").split("\t")
    if len(p) >= 3 and p[0].startswith("0x"):
        IDX[int(p[0], 16)] = (int(p[1]), p[2])
def findfile(rva):
    for s in IDX:
        pass
    # exact start lookup only (functions_pdata boundaries not loaded here)
    if rva in IDX: return IDX[rva][1]
    return None
def head(fn, n):
    try:
        L = open(os.path.join(OUT, "src_pdata", fn), encoding="utf-8", errors="ignore").read().splitlines()
    except Exception as e:
        print("   (cannot read %s: %s)" % (fn, e)); return
    print("\n".join(L[:n]))
    calls = sorted(set(re.findall(r"(?:FUN_|func_0x|code_r0x)[0-9a-fA-F]+", "\n".join(L))))
    print("   calls:", ", ".join(calls[:24]))
pat = sys.argv[1]; n = 46
if "--lines" in sys.argv: n = int(sys.argv[sys.argv.index("--lines")+1])
for ln in open(os.path.join(OUT, "symbols_verified.tsv"), encoding="utf-8", errors="ignore"):
    p = ln.rstrip("\n").split("\t")
    if len(p) < 7: continue
    if not re.search(pat, p[0] + "." + p[1]): continue
    print("== %s.%s  thunk=%s native=%s hop=%s conf=%s" % (p[0], p[1], p[3], p[4], p[5], p[6]))
    for tag, r in (("thunk", int(p[3],16)), ("native", int(p[4],16))):
        fn = findfile(r)
        if not fn: print("   %s 0x%X: no src_index file" % (tag, r)); continue
        print("   %s 0x%X -> %s (size %d)" % (tag, r, fn, IDX[r][0]))
        if tag == "thunk": head(fn, n)
