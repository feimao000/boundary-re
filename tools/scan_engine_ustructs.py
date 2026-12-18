import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import io, os, re, json

ENGINE = os.path.join(_UE427, "Engine")
roots = [os.path.join(ENGINE, "Source", "Runtime"),
         os.path.join(ENGINE, "Plugins")]
s_pat = re.compile(r"USTRUCT\((?:[^()]|\([^()]*\))*\)(?:\s*(?://[^\n]*|/\*.*?\*/))*\s*struct\s+(?:[A-Z]\w*_API\s+)?(F\w+)", re.S)
c_pat = re.compile(r"^class\s+(?:[A-Z]\w*_API\s+)?(F\w+)\b", re.M)

u_pat = re.compile(r"UCLASS\((?:[^()]|\([^()]*\))*\)"
                    r"(?:\s*(?://[^\n]*|/\*.*?\*/))*"
                    r"\s*class\s+(?:[A-Z]\w*_API\s+)?([UA]\w+)", re.S)
fmap = {}; umap = {}; nfiles = 0
for r0 in roots:
    for dirpath, dirs, files in os.walk(r0):
        if "ThirdParty" in dirpath: continue
        for fn in files:
            if not fn.endswith(".h"): continue
            p = os.path.join(dirpath, fn)
            try: t = io.open(p, encoding="utf-8", errors="ignore").read()
            except Exception: continue
            nfiles += 1
            inc = None
            norm = p.replace("/", "\\")
            if "\\Public\\" in norm:
                inc = norm.split("\\Public\\", 1)[1]
            elif "\\Classes\\" in norm:
                inc = "Classes\\" + norm.split("\\Classes\\", 1)[1]
            if inc is None: continue
            inc = inc.replace("\\", "/")
            for m in s_pat.finditer(t):
                fmap.setdefault(m.group(1), inc)
            for m in u_pat.finditer(t):
                umap.setdefault(m.group(1), inc)
            for m in c_pat.finditer(t):
                if m.group(1).startswith("F"):
                    fmap.setdefault(m.group(1), inc)
                else:
                    umap.setdefault(m.group(1), inc)

fj = os.path.join(_RE, "out", "engine_ustruct_names.json")
uj = os.path.join(_RE, "out", "engine_uclass_names.json")
io.open(fj, "w").write(json.dumps(sorted(fmap)))
io.open(uj, "w").write(json.dumps(sorted(umap)))
mj = os.path.join(_RE, "out", "engine_type_includes.json")
io.open(mj, "w").write(json.dumps({"F": fmap, "UA": umap}, indent=0))
print("files=%d F=%d UA=%d" % (nfiles, len(fmap), len(umap)))
print("FProperty in fmap:", "FProperty" in fmap)
print("FProperty in umap:", "FProperty" in umap)
print("c_pat hits in UnrealType:", len(re.findall(c_pat, io.open(os.path.join(_UE427, "Engine", "Source", "Runtime", "CoreUObject", "Public", "UObject", "UnrealType.h"), encoding="utf-8", errors="ignore").read())))
for probe in ("UCurveVector","UBehaviorTree","FGameplayAbilityTargetDataHandle","UNiagaraSystem","UTexture2D"):
    print("   %-38s -> %s" % (probe, umap.get(probe) or fmap.get(probe)))

# 全量 class 名（含未标 UCLASS 的引擎类），仅用于防重名
all_pat = re.compile(r"^class\s+(?:[A-Z]\w*_API\s+)?([UA]\w+)\b", re.M)
allnames = set()
for r0 in roots:
    for dirpath, dirs, files in os.walk(r0):
        if "ThirdParty" in dirpath: continue
        for fn in files:
            if not fn.endswith(".h"): continue
            try: tt = io.open(os.path.join(dirpath, fn), encoding="utf-8", errors="ignore").read()
            except Exception: continue
            for m in all_pat.finditer(tt): allnames.add(m.group(1))
io.open(os.path.join(_RE, "out", "engine_class_names_all.json"), "w").write(json.dumps(sorted(allnames)))
print("all class names: %d" % len(allnames))
