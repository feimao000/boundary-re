import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
# k2pipe.py — generic per-asset K2 ubergraph rewrite driver
import sys, os
sys.path.insert(0, os.path.join(_RE, "out"))
sys.path.insert(0, os.path.join(_RE, "tools"))
import uasset_parse as UP, uasset_exports as UE
import k2disasm as K, k2mem, k2struct, k2cpp

OUTD=os.path.join(_RE, "out", "k2cpp")
def set_ctx(uasset):
    d=open(uasset,"rb").read(); o=UP.parse_summary(d); names=UP.read_names(d,o)
    imps=UP.read_imports(d,o,names); exps=UE.read_exports(d,o,names)
    K.NAMES=names; K.IMPORTS=[i[3] for i in imps]; K.EXPORTS=[(e["name"],e["off"],e["size"]) for e in exps]
    return names, imps, exps

def rewrite(uasset, uexp, off, ser, name):
    names,imps,exps=set_ctx(uasset)
    d=open(uexp,"rb").read(); sc=d[off:off+ser]
    ms,tomem,tot=k2mem.analyze(sc)
    labels=set()
    for o,s in ms:
        for k,t in k2struct.targets_of(s): labels.add(t)
    lines=["// %s :: ExecuteUbergraph stub->C++ (stage D draft; mem-offset labels)" % name]
    todo=0
    for o,s in ms:
        if o in labels: lines.append("L_%d:"%o)
        c=k2cpp.conv_stmt(s); lines.append("    "+c)
        if '/*TODO*/' in c: todo+=1
    p=os.path.join(OUTD,name+".ubergraph.cpp")
    open(p,"w",encoding="utf-8").write("\n".join(lines)+"\n")
    unresolved=[(o,k,t) for o,s in ms for k,t in k2struct.targets_of(s) if t not in {x for x,_ in ms}]
    print("%-22s names=%d stmts=%d labels=%d mem_total=%d/%d todo=%d unresolved=%d -> %s" % (name,len(names),len(ms),len(labels),tot,ser,todo,len(unresolved),os.path.basename(p)))
    return ms,labels

if __name__=="__main__":
    R=_RE
    rewrite(R+r"\_handoff\05-assets\pakchunk1\Blueprints\Environments\BP_PBLensflare.uasset", None, 0,0,"skip") if False else None
    rewrite(R+r"\work\game\ProjectBoundary\Content\Paks\pakchunk1-WindowsClient\ProjectBoundary\Content\Maps\EA\Domination\Warehouse\SEQ\Warehouse_Sequence.umap",
            R+r"\work\game\ProjectBoundary\Content\Paks\pakchunk1-WindowsClient\ProjectBoundary\Content\Maps\EA\Domination\Warehouse\SEQ\Warehouse_Sequence.uexp", 232, 246, "Warehouse_Sequence")
    rewrite(R+r"\out\bp_extract\ProjectBoundary\Content\Online\GameMode\PBGameMode_Menu_BP.uasset",
            R+r"\out\bp_extract\ProjectBoundary\Content\Online\GameMode\PBGameMode_Menu_BP.uexp", 526, 756, "PBGameMode_Menu_BP")
    rewrite(R+r"\work\game\ProjectBoundary\Content\Paks\pakchunk1-WindowsClient\ProjectBoundary\Content\Maps\UI_Map\UI_DispChar_Map.uasset",
            R+r"\work\game\ProjectBoundary\Content\Paks\pakchunk1-WindowsClient\ProjectBoundary\Content\Maps\UI_Map\UI_DispChar_Map.uexp", 79, 21, "UI_DispChar_Map")
