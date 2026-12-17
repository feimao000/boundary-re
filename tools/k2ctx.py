import sys
sys.path.insert(0, r"C:\Users\33735\Desktop\Daily\RE\tools")
import uasset_parse as UP, uasset_exports as UE
def load_ctx(uasset):
    d=open(uasset,"rb").read(); o=UP.parse_summary(d); names=UP.read_names(d,o)
    imps=UP.read_imports(d,o,names)
    exps=UE.read_exports(d,o,names)
    return d,o,names,imps,exps
if __name__=="__main__":
    import json
    da,o,names,imps,exps=load_ctx(r"C:\Users\33735\Desktop\Daily\RE\out\bp_extract\ProjectBoundary\Content\Online\GameMode\PBGameMode_Menu_BP.uasset")
    print(len(names),len(imps),len(exps))
    print("imps sample",imps[:5])
    print("exps",[(e["name"],e["off"],e["size"]) for e in exps][:10])
