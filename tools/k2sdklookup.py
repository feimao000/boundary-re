import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
# k2sdklookup.py -- find the SDK owner class of a UFunction/method name from the Dumper-7 headers
import os, re, sys
SDK = os.path.join(_RE, "work", "ProjectRebound-src", "ProjectReboundMainDLL", "SDK")
_cache={}
def _load(fn):
    if fn not in _cache: _cache[fn]=open(os.path.join(SDK,fn),encoding="utf-8",errors="ignore").read()
    return _cache[fn]
def owners(name):
    """return list of (class, line) where a declaration with this name appears"""
    outs=[]; rx=re.compile(r'(?<![\w])'+re.escape(name)+r'\s*\(')
    for fn in os.listdir(SDK):
        if not fn.endswith(".hpp"): continue
        t=_load(fn)
        for m in rx.finditer(t):
            # skip calls? only look at declaration-ish lines (contains '(' and ';')
            line=t[t.rfind("\n",0,m.start())+1:t.find("\n",m.start())]
            if ';' not in line: continue
            owner=None
            for mm in re.finditer(r'(?m)^class\s+([A-Za-z0-9_]+)', t[:m.start()]): owner=mm.group(1)
            outs.append((owner,fn,line.strip()[:200]))
    return outs
if __name__=="__main__":
    for nm in sys.argv[1:] or ["EqualEqual_IntInt","IsValid","K2_SetTimerDelegate","Format","SetScalarParameterValue"]:
        for o in owners(nm)[:5]: print("%-22s %-22s %s"%(nm,o[0],o[2][:150]))
        print()
