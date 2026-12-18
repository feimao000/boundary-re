import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import io, os, re, json

root = os.path.join(_UE427, "Engine", "Source")
pat = re.compile(r"UCLASS\((?:[^()]|\([^()]*\))*\)(?:\s*(?://[^\n]*|/\*.*?\*/))*\s*class\s+(?:[A-Z]\w*_API\s+)?([UA]\w+)", re.S)
names = set(); nfiles = 0
for dirpath, dirs, files in os.walk(root):
    if "ThirdParty" in dirpath: continue
    for fn in files:
        if not fn.endswith(".h"): continue
        p = os.path.join(dirpath, fn)
        try: t = io.open(p, encoding="utf-8", errors="ignore").read()
        except Exception: continue
        nfiles += 1
        for m in pat.finditer(t): names.add(m.group(1))
# 引擎插件目录也扫（GameplayAbilities 等）
root2 = os.path.join(_UE427, "Engine", "Plugins", "Runtime")
for dirpath, dirs, files in os.walk(root2):
    if "ThirdParty" in dirpath: continue
    for fn in files:
        if not fn.endswith(".h"): continue
        p = os.path.join(dirpath, fn)
        try: t = io.open(p, encoding="utf-8", errors="ignore").read()
        except Exception: continue
        for m in pat.finditer(t): names.add(m.group(1))
out = os.path.join(_RE, "out", "engine_uclass_names.json")
io.open(out, "w").write(json.dumps(sorted(names)))
print("files=%d UCLASS names=%d" % (nfiles, len(names)))
for probe in ("UGameplayEffect","UGameplayAbility","AActor","UUserWidget"):
    print("   %s: %s" % (probe, probe in names))
