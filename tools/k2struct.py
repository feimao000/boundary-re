import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
# k2struct.py -- structured (label/CFG) view of a K2 script using MEMORY offsets (k2mem)
import re, sys
sys.path.insert(0, os.path.join(_RE, "out"))
import k2disasm as K, k2mem

def targets_of(text):
    """return list of (kind, target) for a statement text"""
    out=[]
    m=re.search(r'jump -> (\d+)', text)
    if m: out.append(('jump', int(m.group(1))))
    m=re.search(r'\) goto (\d+)\s*$', text)
    if m: out.append(('ifnot', int(m.group(1))))
    m=re.match(r'pushexec (\d+)', text)
    if m: out.append(('push', int(m.group(1))))
    return out

def structure(memstmts):
    offs=[o for o,_ in memstmts]; byoff={o:i for i,o in enumerate(offs)}
    labels={}
    for i,(o,s) in enumerate(memstmts):
        for kind,t in targets_of(s):
            labels.setdefault(t, set()).add(kind)
    out=[]
    for i,(o,s) in enumerate(memstmts):
        if o in labels: out.append("L%d:   # %s" % (o, ",".join(sorted(labels[o]))))
        out.append("[%04d] %s" % (o, s))
    # CFG stats
    edges=0; unres=[]
    for i,(o,s) in enumerate(memstmts):
        for kind,t in targets_of(s):
            edges+=1
            if t not in byoff: unres.append((o,kind,t))
    return "\n".join(out), labels, unres

if __name__=="__main__":
    uexp=open(K.UEXP,"rb").read(); d=uexp[13482-K.BASE:13482-K.BASE+4634]; sc=d[1511:1511+3111]
    ms,tomem,tot=k2mem.analyze(sc)
    txt,labels,unres=structure(ms)
    print("statements",len(ms),"labels",len(labels),"unresolved targets",unres[:10],len(unres))
    print(txt[:1500])
    open(os.path.join(_RE, "out", "k2struct_pbstate.txt"),"w",encoding="utf-8").write(txt)
