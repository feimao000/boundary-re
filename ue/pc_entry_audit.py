import re,os
d=r"C:\Users\33735\Desktop\Daily\RE\out\k2cpp\stub8_disasm\PlayerController_BP"
entry={}
for f in os.listdir(d):
    if not f.endswith('.dis.txt'): continue
    t=open(os.path.join(d,f),encoding='utf-8',errors='ignore').read()
    m=re.search(r'ExecuteUbergraph_PlayerController_BP\(int (\d+)\)', t)
    if m: entry[f[:-8]]=int(m.group(1))
print("entries with literal:",len(entry))
cpp=open(r"C:\Users\33735\Desktop\Daily\boundary-re\ue\Source\ProjectBoundary\PBRecompPlayerControllerBP.cpp",encoding='utf-8').read()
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

