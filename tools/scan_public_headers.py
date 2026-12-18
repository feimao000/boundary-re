import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import io, os, json
ENGINE = os.path.join(_UE427, "Engine")
roots = [os.path.join(ENGINE, "Source", "Runtime"), os.path.join(ENGINE, "Plugins")]
paths = set(); n = 0
for r0 in roots:
    for dirpath, dirs, files in os.walk(r0):
        if "ThirdParty" in dirpath: continue
        norm = dirpath.replace("/", "\\")
        if "\\Public\\" in norm:
            base = norm.split("\\Public\\", 1)[1]
            for fn in files:
                if fn.endswith(".h"):
                    paths.add((base + "\\" + fn).replace("\\", "/")); n += 1
        elif "\\Classes\\" in norm:
            base = norm.split("\\Classes\\", 1)[1]
            for fn in files:
                if fn.endswith(".h"):
                    paths.add((base + "\\" + fn).replace("\\", "/")); n += 1
io.open(os.path.join(_RE, "out", "engine_public_headers.json"),"w").write(json.dumps(sorted(paths)))
print("public headers: %d" % len(paths))
