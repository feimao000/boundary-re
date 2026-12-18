# k2gen_8stub.py -- per-function k2cpp drafts for the 8 remaining stub classes
import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import sys, os, re
sys.path.insert(0, os.path.join(_RE, "out"))
sys.path.insert(0, os.path.join(_RE, "tools"))
import k2disasm as K, k2mem, k2scan, k2struct, k2cpp
import uasset_parse as UP, uasset_exports as UE

R = _RE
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
outroot = R + r"\out\k2cpp\stub8"
summary = []
for cls in CLASSES:
    hits = []
    for r, _, fs in os.walk(R + r"\out\bp_extract"):
        if cls + ".uexp" in fs:
            hits.append(os.path.join(r, cls))
    if not hits:
        summary.append("%-34s NOT FOUND" % cls)
        continue
    ua, ux = hits[0] + ".uasset", hits[0] + ".uexp"
    d = open(ua, "rb").read(); o = UP.parse_summary(d)
    names = UP.read_names(d, o); exps = UE.read_exports(d, o, names)
    ue = open(ux, "rb").read()
    K.NAMES = names
    K.IMPORTS = [i[3] for i in UP.read_imports(d, o, names)]
    K.EXPORTS = [(x["name"], x["off"], x["size"]) for x in exps]
    od = os.path.join(outroot, cls); os.makedirs(od, exist_ok=True)
    n = 0; st = 0; fails = []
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
            continue
        ms = best[1]; labels = set()
        for o2, s in ms:
            for k, t in k2struct.targets_of(s): labels.add(t)
        lines = []
        for o2, s in ms:
            if o2 in labels: lines.append("L_%d:" % o2)
            lines.append("    " + k2cpp.conv_stmt(s))
        fn = re.sub(r"[^A-Za-z0-9_.-]", "_", e["name"])[:100]
        open(os.path.join(od, fn + ".cpp"), "w", encoding="utf-8").write("\n".join(lines) + "\n")
        n += 1; st += len(ms)
    summary.append("%-34s funcs=%3d stmts=%4d exports=%d -> %s" % (cls, n, st, len(exps), od))
print("\n".join(summary))
