import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import re,os
d=os.path.join(_RE, "out", "k2cpp", "stub8_disasm", "PlayerController_BP")
entry={}
for f in os.listdir(d):
    if not f.endswith('.dis.txt'): continue
    t=open(os.path.join(d,f),encoding='utf-8',errors='ignore').read()
    m=re.search(r'ExecuteUbergraph_PlayerController_BP\(int (\d+)\)', t)
    if m: entry[f[:-8]]=int(m.group(1))
print("entries with literal:",len(entry))
cpp=open(os.path.join(_REPO, "ue", "Source", "ProjectBoundary", "PBRecompPlayerControllerBP.cpp"),encoding='utf-8').read()
cases=sorted(set(int(x) for x in re.findall(r'case (\d+):', cpp)))
print("switch cases:",cases)
bad=[c for c in cases if c not in entry.values()]
print("cases not real entry values:",bad)
wired={}
for name,n in entry.items():
    # routing fn body calls ExecuteUbergraph_PlayerController_BP(n)
    pat=r'::'+re.escape(name)+r'\([^)]*\)\s*(?:\{[^{}]*\})'
    for m in re.finditer(pat, cpp, re.S):
        body=m.group(0)
        mm=re.search(r'ExecuteUbergraph_PlayerController_BP\((\d+)\)', body)
        if mm: wired[name]=int(mm.group(1))
mis=[(k,v,entry[k]) for k,v in wired.items() if v!=entry[k]]
print("routing-call wrong entry:",mis)
print("wired count (routing with call):",len(wired))
print("wired entries:", sorted(wired.values()))
print("remaining:", len(entry)-len(wired))
print("switch cases wired:", len(set(cases)&set(entry.values())), sorted(set(cases)&set(entry.values())))

