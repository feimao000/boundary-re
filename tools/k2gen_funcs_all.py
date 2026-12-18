import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
# k2gen_funcs_all.py -- all-function drafts for all 31 scanned classes
import sys,os,re
sys.path.insert(0, os.path.join(_RE, "out")); sys.path.insert(0, os.path.join(_RE, "tools"))
import k2disasm as K, k2mem, k2scan, k2struct, k2cpp
import uasset_parse as UP, uasset_exports as UE
R=_RE
res=k2scan.scan_dir(R+r"\out\bp_extract", k2mem)
outroot=R+r"\out\k2cpp\funcs"
usedmap={}
total=0; totstmt=0; classes=0
for r in res:
    cls=os.path.splitext(os.path.basename(r['uasset']))[0]
    ua=r['uasset']; ux=r['uexp']
    d=open(ua,"rb").read(); o=UP.parse_summary(d); names=UP.read_names(d,o); exps=UE.read_exports(d,o,names)
    ue=open(ux,"rb").read()
    K.NAMES=names; K.IMPORTS=[i[3] for i in UP.read_imports(d,o,names)]; K.EXPORTS=[(x["name"],x["off"],x["size"]) for x in exps]
    od=os.path.join(outroot,cls); os.makedirs(od,exist_ok=True)
    n=0; st=0
    for e in exps:
        seg=ue[e['off']-len(d):e['off']-len(d)+e['size']]
        best=None
        for ep,buf,ser in k2scan.find_script(seg):
            try:
                ms,_,tot=k2mem.analyze(seg[ep:ep+ser])
                if tot==buf and (best is None or buf>best[0]): best=(buf,ms)
            except Exception: pass
        if not best or not best[1] or 'ENDOFSCRIPT' not in best[1][-1][1]: continue
        ms=best[1]; labels=set()
        for o2,s in ms:
            for k,t in k2struct.targets_of(s): labels.add(t)
        lines=[]
        for o2,s in ms:
            if o2 in labels: lines.append("L_%d:"%o2)
            lines.append("    "+k2cpp.conv_stmt(s))
        fn=re.sub(r'[^A-Za-z0-9_.-]','_',e['name'])[:100]
        us=usedmap.setdefault(cls,set()); basefn=fn; k2_=2
        while fn in us: fn=basefn+'_%d'%k2_; k2_+=1
        us.add(fn)
        for i2 in range(len(lines)-1):
            if lines[i2].strip()=='return;' and '/*TODO*/' in lines[i2+1]:
                expr=lines[i2+1].split('/*TODO*/')[1].strip()
                if expr.endswith(';'): expr=expr[:-1]
                lines[i2]='    return '+expr+';'
                lines[i2+1]=''
        open(os.path.join(od,fn+".cpp"),"w",encoding="utf-8").write("\n".join(lines)+"\n")
        n+=1; st+=len(ms)
    total+=n; totstmt+=st; classes+=1
    print("%-30s funcs=%3d stmts=%4d"%(cls,n,st))
print("TOTAL classes",classes,"funcs",total,"stmts",totstmt)
