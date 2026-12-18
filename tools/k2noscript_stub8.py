# k2noscript_stub8.py -- list exports WITHOUT captured scripts per class
import sys, os, re
sys.path.insert(0, r"C:\Users\33735\Desktop\Daily\RE\out")
sys.path.insert(0, r"C:\Users\33735\Desktop\Daily\RE\tools")
import k2disasm as K, k2mem, k2scan
import uasset_parse as UP, uasset_exports as UE

R = r"C:\Users\33735\Desktop\Daily\RE"
CLASSES = ["UMG_SettingBase", "UMG_SettingPageBase", "UI_MenuTitle_Small",
           "UMG_InGameUI_HitTargetFeedbackFork", "PlayerController_BP",
           "FL_PlaySoundFunction", "PBMainMenuManager_BP"]
for cls in CLASSES:
    hits = []
    for r, _, fs in os.walk(R + r"\out\bp_extract"):
        if cls + ".uexp" in fs:
            hits.append(os.path.join(r, cls))
    ua, ux = hits[0] + ".uasset", hits[0] + ".uexp"
    d = open(ua, "rb").read(); o = UP.parse_summary(d)
    names = UP.read_names(d, o); exps = UE.read_exports(d, o, names)
    ue = open(ux, "rb").read()
    K.NAMES = names
    K.IMPORTS = [i[3] for i in UP.read_imports(d, o, names)]
    K.EXPORTS = [(x["name"], x["off"], x["size"]) for x in exps]
    got = []
    for e in exps:
        seg = ue[e["off"] - len(d):e["off"] - len(d) + e["size"]]
        best = None
        for ep, buf, ser in k2scan.find_script(seg):
            try:
                ms, _, tot = k2mem.analyze(seg[ep:ep + ser])
                if tot == buf and (best is None or buf > best[0]): best = (buf, ms)
            except Exception:
                pass
        if best and best[1] and "ENDOFSCRIPT" in best[1][-1][1]:
            got.append(e["name"])
        elif e["name"].endswith("_C") or e["name"].startswith("Default__"):
            pass
        else:
            print("%-34s NOSCRIPT %-70s size=%d" % (cls, e["name"], e["size"]))
