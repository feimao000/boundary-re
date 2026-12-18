import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
# k2scan.py -- find ExecuteUbergraph scripts in a directory of (uasset,uexp) pairs
import sys,os,struct
sys.path.insert(0, os.path.join(_RE, "tools"))
import uasset_parse as UP, uasset_exports as UE

def find_script(seg):
    n=len(seg)
    for p in range(max(0,n-8-20000), n-7):
        try: buf,ser=struct.unpack_from('<ii', seg, p)
        except Exception: break
        if not (0<buf<=20000 and 0<ser<=20000): continue
        if p+8+ser>n or n-(p+8+ser)>64: continue
        yield p+8,buf,ser

def scan_dir(root, k2mem_mod):
    out=[]
    for r,_,fs in os.walk(root):
        for f in fs:
            if not f.endswith(".uexp"): continue
            base=os.path.join(r,f[:-5]); ua=base+".uasset"
            if not os.path.exists(ua): ua=base+".umap"
            if not os.path.exists(ua): continue
            try:
                d=open(ua,"rb").read(); o=UP.parse_summary(d); names=UP.read_names(d,o); exps=UE.read_exports(d,o,names)
                ue=open(os.path.join(r,f),"rb").read()
                k2mem_mod.K.NAMES=names
                imps=UP.read_imports(d,o,names)
                k2mem_mod.K.IMPORTS=[i[3] for i in imps]
                k2mem_mod.K.EXPORTS=[(x["name"],x["off"],x["size"]) for x in exps]
                for e in exps:
                    if 'ExecuteUbergraph' not in e['name']: continue
                    start=e['off']-len(d); seg=ue[start:start+e['size']]
                    best=None
                    for ep,buf,ser in find_script(seg):
                        try:
                            ms,_,tot=k2mem_mod.analyze(seg[ep:ep+ser])
                            if tot==buf and (best is None or buf>best[1]): best=(ep,buf,ser,len(ms))
                        except Exception: pass
                    if best:
                        out.append(dict(uasset=ua,uexp=os.path.join(r,f),off=start+best[0],ser=best[2],buf=best[1],name=e['name'],stmts=best[3]))
            except Exception: pass
    return out
