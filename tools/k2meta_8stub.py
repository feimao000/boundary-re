# k2meta_8stub.py -- dump class metadata (parent, props w/ types, functions w/ params) for the 8 stub assets
import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import sys, os, struct
sys.path.insert(0, os.path.join(_RE, "out"))
sys.path.insert(0, os.path.join(_RE, "tools"))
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
for cls in CLASSES:
    hits = []
    for r, _, fs in os.walk(R + r"\out\bp_extract"):
        if cls + ".uexp" in fs:
            hits.append(os.path.join(r, cls))
    if not hits:
        print("== %s NOT FOUND" % cls); continue
    ua = hits[0] + ".uasset"
    d = open(ua, "rb").read(); o = UP.parse_summary(d)
    names = UP.read_names(d, o)
    imps = UP.read_imports(d, o, names)
    exps = UE.read_exports(d, o, names)
    print("== %s  (names=%d imports=%d exports=%d)" % (cls, len(names), len(imps), len(exps)))
    # parent: imports containing *_C reference (the BP parent class) -- first *_C import
    pc = [i[3] for i in imps if i[3].endswith("_C")]
    print("  parent candidates: %s" % ", ".join(pc[:6]))
    for e in exps:
        nm = e["name"]
        # function exports carry FunctionFlags key; property exports are fields
        print("  export %-70s off=%-7d size=%d keys=%s" % (nm[:70], e["off"], e["size"], e.get("keys", "")))
    print()
