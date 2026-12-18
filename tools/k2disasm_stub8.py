# k2disasm_stub8.py -- raw PC-tagged disasm of every script-bearing function for the 8 stub classes
import sys, os, re
sys.path.insert(0, r"C:\Users\33735\Desktop\Daily\RE\out")
sys.path.insert(0, r"C:\Users\33735\Desktop\Daily\RE\tools")
import k2disasm as K, k2mem, k2scan
import uasset_parse as UP, uasset_exports as UE

R = r"C:\Users\33735\Desktop\Daily\RE"
CLASSES = [
    "FL_PlaySoundFunction",
    "PBCustomizeUIManager_BP",
    "PBMainMenuManager_BP",
    "UI_MenuTitle_Small",
    "UMG_SettingPageBase",
    "UMG_SettingBase",
    "UMG_InGameUI_HitTargetFeedbackFork",
    "PlayerController_BP",
]
outroot = R + r"\out\k2cpp\stub8_disasm"
for cls in CLASSES:
    hits = []
    for r, _, fs in os.walk(R + r"\out\bp_extract"):
        if cls + ".uexp" in fs:
            hits.append(os.path.join(r, cls))
    if not hits:
        print("%s NOT FOUND" % cls); continue
    ua, ux = hits[0] + ".uasset", hits[0] + ".uexp"
    d = open(ua, "rb").read(); o = UP.parse_summary(d)
    names = UP.read_names(d, o); exps = UE.read_exports(d, o, names)
    ue = open(ux, "rb").read()
    K.NAMES = names
    K.IMPORTS = [i[3] for i in UP.read_imports(d, o, names)]
    K.EXPORTS = [(x["name"], x["off"], x["size"]) for x in exps]
    od = os.path.join(outroot, cls); os.makedirs(od, exist_ok=True)
    n = 0; bad = []
    for e in exps:
        seg = ue[e["off"] - len(d):e["off"] - len(d) + e["size"]]
        best = None
        for ep, buf, ser in k2scan.find_script(seg):
            try:
                ms, _, tot = k2mem.analyze(seg[ep:ep + ser])
                if tot == buf and (best is None or buf > best[0]): best = (buf, ms)
            except Exception:
                pass
        if not best or not best[1] or "ENDOFSCRIPT" not in best[1][-1][1]:
            bad.append(e["name"]); continue
        lines = []
        for o2, s in best[1]:
            lines.append("[%04d] %s" % (o2, s))
        fn = re.sub(r"[^A-Za-z0-9_.-]", "_", e["name"])[:100]
        open(os.path.join(od, fn + ".dis.txt"), "w", encoding="utf-8").write("\n".join(lines) + "\n")
        n += 1
    print("%-34s dis=%3d noscript=%d -> %s" % (cls, n, len(bad), od))
