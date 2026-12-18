import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import sys
sys.path.insert(0, os.path.join(_RE, "tools"))
import uasset_parse as UP, uasset_exports as UE
def load_ctx(uasset):
    d=open(uasset,"rb").read(); o=UP.parse_summary(d); names=UP.read_names(d,o)
    imps=UP.read_imports(d,o,names)
    exps=UE.read_exports(d,o,names)
    return d,o,names,imps,exps
if __name__=="__main__":
    import json
    da,o,names,imps,exps=load_ctx(os.path.join(_RE, "out", "bp_extract", "ProjectBoundary", "Content", "Online", "GameMode", "PBGameMode_Menu_BP.uasset"))
    print(len(names),len(imps),len(exps))
    print("imps sample",imps[:5])
    print("exps",[(e["name"],e["off"],e["size"]) for e in exps][:10])
