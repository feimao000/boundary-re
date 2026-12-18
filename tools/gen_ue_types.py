import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import io, re, os, json

SDK = os.path.join(_RE, "_handoff", "01-sdk")
OUT = os.path.join(_UE, "Source", "ProjectBoundary")

def read(p): return io.open(p, encoding="utf-8", errors="replace").read()

ENUM_RE = re.compile(r"enum class (\w+) : (\w+)\s*\{([^}]*)\};", re.S)
def parse_enums(text):
    out = {}
    for m in ENUM_RE.finditer(text):
        name, base, body = m.group(1), m.group(2), m.group(3)
        vals = []
        for line in body.splitlines():
            line = line.split("//")[0].strip().rstrip(",")
            if not line: continue
            mm = re.match(r"^(\w+)\s*=\s*(-?\w+)$", line)
            if mm: vals.append((mm.group(1), mm.group(2)))
        if name not in out and vals:
            out[name] = (base, vals)
    return out

STRUCT_HEAD = re.compile(r"^struct (F\w+)(?: final)?(?:\s*:\s*public (\w+))?\s*$", re.M)
def parse_structs(text):
    out = {}
    for m in STRUCT_HEAD.finditer(text):
        name, base = m.group(1), m.group(2)
        start = m.end()
        end = text.find("};", start)
        if end < 0: continue
        members = []
        for line in text[start:end].splitlines():
            core = line.split("//")[0].strip()
            if not core.endswith(";"): continue
            core = core[:-1].strip()
            mm = re.match(r"^(.+?)\s(\w+)(\[\d+\])?$", core)
            if not mm: continue
            typ, mname, arr = mm.group(1), mm.group(2), bool(mm.group(3))
            typ = typ.replace("class ", "").replace("struct ", "").strip()
            if mname.startswith("Pad_"): continue
            members.append((typ, mname, arr))
        if name not in out:
            out[name] = (base, members)
    return out

_CM = json.load(io.open(os.path.join(_RE, "out", "class_members.json")))
CLASS_RE = re.compile(r"^class ([UA]\w+)(?: final)?(?:\s*:\s*public ([\w:]+))?", re.M)
def parse_classes(text):
    out = {}
    for m in CLASS_RE.finditer(text):
        name, base = m.group(1), m.group(2)
        if name not in out:
            out[name] = base or ("UObject" if name.startswith("U") else "AActor")
    return out

text_s = read(os.path.join(SDK, "ProjectBoundary_structs.hpp"))
text_c = read(os.path.join(SDK, "ProjectBoundary_classes.hpp"))

enums = parse_enums(text_s) | parse_enums(text_c)
structs = parse_structs(text_s)
classes = parse_classes(text_c)
for _cn, _cd in _CM.items():
    _b, _mem = _cd[0], _cd[1]
    if _cn not in classes or True:
        classes[_cn] = _b

print("enums=%d structs=%d classes=%d" % (len(enums), len(structs), len(classes)))

ENGINE_INC = {
 "UTexture":"Engine/Texture.h","UTexture2D":"Engine/Texture2D.h",
 "UMaterialInterface":"Materials/MaterialInterface.h","UMaterialInstance":"Materials/MaterialInstance.h",
 "UMaterialInstanceConstant":"Materials/MaterialInstanceConstant.h",
 "UCurveFloat":"Curves/CurveFloat.h","UCurveLinearColor":"Curves/CurveLinearColor.h",
 "USoundBase":"Sound/SoundBase.h","USoundCue":"Sound/SoundCue.h","USoundWave":"Sound/SoundWave.h",
 "UStaticMesh":"Engine/StaticMesh.h","USkeletalMesh":"Engine/SkeletalMesh.h",
 "UAnimSequenceBase":"Animation/AnimSequenceBase.h","UAnimMontage":"Animation/AnimMontage.h",
 "UParticleSystem":"Particles/ParticleSystem.h",
 "UUserWidget":"Blueprint/UserWidget.h",
 "AActor":"GameFramework/Actor.h","UActorComponent":"Components/ActorComponent.h",
 "USceneComponent":"Components/SceneComponent.h","UPrimitiveComponent":"Components/PrimitiveComponent.h",
 "UDataAsset":"Engine/DataAsset.h","UPrimaryDataAsset":"Engine/DataAsset.h",
 "UBlueprintFunctionLibrary":"Kismet/BlueprintFunctionLibrary.h",
 "UPhysicalMaterial":"PhysicalMaterials/PhysicalMaterial.h",
 "UCurveTable":"Engine/CurveTable.h","UDataTable":"Engine/DataTable.h",
 "UStringTable":"Internationalization/StringTable.h",
}
ENGINE_F = {"FTableRowBase","FText","FString","FName","FLinearColor","FColor","FVector","FVector2D",
 "FVector4","FRotator","FQuat","FTransform","FGuid","FIntPoint","FIntVector","FBox","FSphere",
 "FDateTime","FTimespan","FFloatRange","FInt32Range","FFloatInterval","FInt32Interval",
 "FGameplayTag","FGameplayTagContainer","FMargin","FSlateBrush","FVector_NetQuantize",
 "FVector_NetQuantize100","FVector_NetQuantizeNormal","FVector_NetQuantize10",
 "FSlateWidgetStyle","FSlateColor","FSlateFontInfo","FSlateRect","FSlateBackground"}
ENGINE_F = ENGINE_F | set(json.load(io.open(os.path.join(_RE, "out", "engine_ustruct_names.json"))))

F_INC = {"FTableRowBase":"Engine/DataTable.h","FTransform":"Math/Transform.h","FColor":"Math/Color.h",
 "FLinearColor":"Math/Color.h","FRotator":"Math/Rotator.h","FVector2D":"Math/Vector2D.h",
 "FGuid":"Math/Guid.h","FDateTime":"Misc/DateTime.h","FTimespan":"Misc/DateTime.h",
 "FGameplayTag":"GameplayTagContainer.h","FGameplayTagContainer":"GameplayTagContainer.h",
 "FSlateBrush":"Styling/SlateBrush.h","FSlateWidgetStyle":"Styling/SlateWidgetStyle.h","FSlateColor":"Styling/SlateColor.h","FSlateFontInfo":"Fonts/SlateFontInfo.h","FSlateRect":"Layout/Visibility.h","FMargin":"Styling/SlateBrush.h"}

ENGINE_UC = set(json.load(io.open(os.path.join(_RE, "out", "engine_uclass_names.json"))))

_map = json.load(io.open(os.path.join(_RE, "out", "engine_type_includes.json")))
_fmap = _map["F"]; _umap = _map["UA"]
ENGINE_F = ENGINE_F | set(_fmap) | set(_umap)

CORE_F_INC = {
 "FText":"Internationalization/Text.h","FString":"Containers/UnrealString.h",
 "FName":"UObject/NameTypes.h","FVector":"Math/Vector.h","FVector2D":"Math/Vector2D.h",
 "FVector4":"Math/Vector4.h","FRotator":"Math/Rotator.h","FQuat":"Math/Quat.h",
 "FTransform":"Math/Transform.h","FGuid":"Math/Guid.h","FColor":"Math/Color.h",
 "FLinearColor":"Math/Color.h","FIntPoint":"Math/IntPoint.h","FIntVector":"Math/IntVector.h",
 "FBox":"Math/Box.h","FSphere":"Math/Sphere.h","FMatrix":"Math/Matrix.h",
 "FPlane":"Math/Plane.h","FDateTime":"Misc/DateTime.h","FTimespan":"Misc/Timespan.h",
 "FFloatRange":"Math/Range.h","FInt32Range":"Math/Range.h","FMargin":"Layout/Margin.h",
 "FSlateBrush":"Styling/SlateBrush.h","FSlateColor":"Styling/SlateColor.h",
 "FSlateFontInfo":"Fonts/SlateFontInfo.h","FSlateWidgetStyle":"Styling/SlateWidgetStyle.h",
 "FGameplayTag":"GameplayTagContainer.h","FGameplayTagContainer":"GameplayTagContainer.h",
 "FTableRowBase":"Engine/DataTable.h","FScriptDelegate":"UObject/ScriptDelegates.h",
 "FTimerHandle":"Engine/EngineBaseTypes.h","FHitResult":"Engine/EngineTypes.h",
 "FDamageEvent":"Engine/EngineTypes.h","FVector_NetQuantize":"Engine/NetSerialization.h",
 "FBox2D":"Math/Box2D.h","FIntRect":"Math/IntRect.h","FPrimaryAssetId":"UObject/PrimaryAssetId.h",
 "FSoftObjectPath":"UObject/SoftObjectPath.h","FSoftClassPath":"UObject/SoftObjectPath.h",
}
ref_f = set(); ref_u = set()
for base, members in structs.values():
    if base: ref_f.add(base)
    for typ, _, _ in members:
        for tok in re.findall(r"[A-Z]\w+", typ):
            if tok.startswith("F"): ref_f.add(tok)
            elif tok.startswith(("U","A")): ref_u.add(tok)

for _cn, _cd in _CM.items():
    for _t, _mn in _cd[1]:
        for _tok in re.findall(r"[A-Z]\w+", _t):
            if _tok.startswith("F"): ref_f.add(_tok)
            elif _tok.startswith(("U", "A")): ref_u.add(_tok)

_PUBH = set(json.load(io.open(os.path.join(_RE, "out", "engine_public_headers.json"))))
_CORE_HDR_OK = set(["Internationalization/Text.h","Containers/UnrealString.h","UObject/NameTypes.h","Math/Vector.h","Math/Vector2D.h","Math/Vector4.h","Math/Rotator.h","Math/Quat.h","Math/Transform.h","Math/Guid.h","Math/Color.h","Math/IntPoint.h","Math/IntVector.h","Math/Box.h","Math/Sphere.h","Math/Matrix.h","Math/Plane.h","Misc/DateTime.h","Misc/Timespan.h","Math/Range.h","Layout/Margin.h","Styling/SlateBrush.h","Styling/SlateColor.h","Fonts/SlateFontInfo.h","Styling/SlateWidgetStyle.h","GameplayTagContainer.h","Engine/DataTable.h","UObject/Object.h","Engine/Texture2D.h","Engine/EngineTypes.h","Engine/DataAsset.h","Blueprint/UserWidget.h","GameFramework/Actor.h","Components/ActorComponent.h","NiagaraSystem.h","Abilities/GameplayAbilityTargetTypes.h","BehaviorTree/BehaviorTree.h","Curves/CurveVector.h","Curves/CurveFloat.h","Curves/CurveLinearColor.h",
 "CommonActivatableWidget.h","CommonUserWidget.h","CommonButtonBase.h","CommonTextBlock.h","CommonRichTextBlock.h","CommonBorder.h"])
inc_engine = set()
CORE_U_INC = {"UCommonActivatableWidget":"CommonActivatableWidget.h",
  "UCommonUserWidget":"CommonUserWidget.h",
  "UCommonButtonBase":"CommonButtonBase.h",
  "UCommonTextBlock":"CommonTextBlock.h",
  "UCommonRichTextBlock":"CommonRichTextBlock.h",
  "UCommonBorder":"CommonBorder.h"}

for t in ref_u:
    if t == "UNiagaraSystem":
        inc_engine.add("NiagaraSystem.h"); continue
    if t in CORE_U_INC:
        inc_engine.add(CORE_U_INC[t]); continue
    if t in ENGINE_INC: inc_engine.add(ENGINE_INC[t])
    elif t in _umap and _umap[t]:
        p = _umap[t]
        if p.startswith("Classes/"): p = p[len("Classes/"):]
        elif p.startswith("NiagaraPublic/"): p = p[len("NiagaraPublic/"):]
        inc_engine.add(p)
for t in ref_f:
    if t in CORE_F_INC: inc_engine.add(CORE_F_INC[t])
    elif t in F_INC: inc_engine.add(F_INC[t])
    elif t in _fmap and _fmap[t]:
        p = _fmap[t]
        if p.startswith("Classes/"): p = p[len("Classes/"):]
        inc_engine.add(p)

# F 兜底：被引用但 SDK 未定义且非引擎类型 -> 空壳
print("DEBUG FProperty in ENGINE_F:", "FProperty" in ENGINE_F)
shelled_f = 0
_new = {}
for n in sorted(ref_f):
    if n in structs or n in ENGINE_F or n == "FTableRowBase": continue
    _new[n] = (None, [])
    shelled_f += 1
if _new:
    _new.update(structs)
    structs = _new
print("F shells added: %d (front-loaded)" % shelled_f)

# 拓扑排序
dropped = []
order = []; visited = set()
def visit(n, chain=()):
    if n in visited or n not in structs: return
    if n in chain: return
    b = structs[n][0]
    if b: visit(b, chain + (n,))
    visited.add(n); order.append(n)
for n in list(structs): visit(n)

hdr = ["#pragma once", "", '#include "CoreMinimal.h"',
       '#include "Engine/DataTable.h"', '#include "UObject/Object.h"',
       '#include "Components/ActorComponent.h"',
       '#include "GameFramework/Actor.h"',
       '#include "Blueprint/UserWidget.h"',
       '#include "Engine/DataAsset.h"']
for _cn2, _b2 in classes.items():
    if _b2 and _b2 in ENGINE_UC and _b2 in _umap and _umap[_b2]:
        _p = _umap[_b2]
        if _p.startswith("Classes/"): _p = _p[len("Classes/"):]
        inc_engine.add(_p)

for inc in sorted(inc_engine):
    if inc not in _CORE_HDR_OK and inc not in _PUBH and not inc.startswith(("Classes/", "Abilities/", "BehaviorTree/")):
        continue
    if inc not in ("Engine/DataTable.h","UObject/Object.h","Components/ActorComponent.h","GameFramework/Actor.h","Blueprint/UserWidget.h","Engine/DataAsset.h"):
        hdr.append('#include "%s"' % inc)

def _fit_enum(vals, base):
    out = []
    for vn, vv in vals:
        try:
            n = int(vv, 0)
        except Exception:
            out.append((vn, vv)); continue
        if n > (1 << 63) - 1:
            n -= (1 << 64)
        if n < -(1 << 63):
            n = 0
        out.append((vn, str(n)))
    ns = []
    for _, v in out:
        try: ns.append(int(v, 0))
        except Exception: pass
    if not ns: return out, base
    lo, hi = min(ns), max(ns)
    if lo >= 0:
        nb = "uint8" if hi <= 255 else ("uint16" if hi <= 65535 else ("uint32" if hi <= 4294967295 else "int32"))
    else:
        nb = "int8" if (lo >= -128 and hi <= 127) else ("int16" if (lo >= -32768 and hi <= 32767) else "int32")
    return out, nb

for name, (base, vals) in sorted(enums.items()):
    vals, base = _fit_enum(vals, base)
    hdr.append("UENUM()")
    hdr.append("enum class %s : %s" % (name, base))
    hdr.append("{")
    for vn, vv in vals:
        hdr.append("\t%s = %s," % (vn, vv))
    hdr.append("};")
    hdr.append("")

for name in order:
    base, members = structs[name]
    decl = "struct %s" % name
    if base and (base in structs or base == "FTableRowBase"):
        decl += " : public %s" % base
    hdr.append("USTRUCT()")
    hdr.append(decl)
    hdr.append("{")
    hdr.append("\tGENERATED_BODY()")
    for typ, mname, fixed in members:
        if 'Delegate<' in typ or 'TFunction' in typ or 'TScriptDelegate' in typ:
            dropped.append((name, mname, typ)); continue
        if ':' in typ and 'TPair' not in typ:
            dropped.append((name, mname, 'bitfield')); continue
        import re as _re
        for tok in _re.findall(r'\bE[A-Z]\w*', typ):
            if tok not in enums:
                dropped.append((name, mname, 'unknown-enum ' + tok)); break
        else:
            if fixed:
                hdr.append("\t%s %s;" % (typ, mname))
                continue
            hdr.append("\tUPROPERTY(EditAnywhere)")
            hdr.append("\t%s %s;" % (typ, mname))
    hdr.append("};")
    hdr.append("")

ENGINE_UC_REFL = set(json.load(io.open(os.path.join(_RE, "out", "engine_uclass_names.json"))))
ENGINE_UC = ENGINE_UC | set(json.load(io.open(os.path.join(_RE, "out", "engine_class_names_all.json"))))
EXCLUDE_SHELL = {"UClass", "UNiagaraSystem"}
ENGINE_UC |= EXCLUDE_SHELL

need = set()
for cname0 in ref_u:
    cur = cname0
    while cur in classes:
        need.add(cur)
        b = classes[cur]
        if b in classes: cur = b
        else: break
# orphan shells: 被成员引用但 SDK 未定义、非引擎的 U/A 类
orphans = sorted(t for t in ref_u if t not in classes and t not in ENGINE_UC)
print("orphan U shells: %d" % len(orphans))

for cname in orphans:
    hdr.append("UCLASS()")
    hdr.append("class %s : public %s" % (cname, "AActor" if cname.startswith("A") else "UObject"))
    hdr.append("{")
    hdr.append("\tGENERATED_BODY()")
    hdr.append("};")
    hdr.append("")

_shell_order = []
_seen2 = set()
def _visit2(n, chain=()):
    if n in _seen2 or n not in classes or n in ENGINE_UC: return
    if n in chain: return
    b = classes.get(n)
    if b in classes: _visit2(b, chain + (n,))
    _seen2.add(n); _shell_order.append(n)
for _n in sorted(classes): _visit2(_n)
for cname in _shell_order:
    base = classes.get(cname)

    b = base
    KEEP_BASE = {"UObject","AActor","UActorComponent","USceneComponent","UPrimitiveComponent",
                 "UUserWidget","UDataAsset","UPrimaryDataAsset","UBlueprintFunctionLibrary",
                 "UCommonActivatableWidget","UCommonUserWidget","UUserObjectListEntry",
                 "UDataTable","UCompositeDataTable","UCurveTable","UStringTable","UUserDefinedStruct",
                 "UDataAssetBase","UPrimaryAssetLabel"}
    if b in classes:
        pass
    elif b in KEEP_BASE:
        pass
    else:
        if b.startswith("A"): b = "AActor"
        elif b.startswith("U"): b = "UObject"
    hdr.append("UCLASS()")
    hdr.append("class %s : public %s" % (cname, b))
    hdr.append("{")
    hdr.append("\tGENERATED_BODY()")
    _mem = _CM.get(cname, [None, []])[1]
    for _t, _mn in _mem:
        if 'Delegate<' in _t or 'TFunction' in _t or ':' in _t: continue
        _i = _CM.get(cname)
        _tt = _t.replace("class ", "").replace("struct ", "").strip()
        _m = re.match(r"^([UA]\w+)(.*)$", _tt)
        if _m and _m.group(1) not in classes:
            _tt = ("UObject" if _m.group(1).startswith("U") else "AActor") + _m.group(2)
        _bad = False
        for _tok in re.findall(r"\bE[A-Z]\w*", _tt):
            if _tok not in enums: _bad = True; break
        if _bad: continue
        hdr.append("\tUPROPERTY(EditAnywhere)")
        hdr.append("\t%s %s;" % (_tt, _mn))
    hdr.append("};")
    hdr.append("")

text = "\n".join(hdr)
lines = text.splitlines()
gen_idx = max(i for i,l in enumerate(lines) if l.startswith("#include"))
lines.insert(gen_idx + 1, '#include "PBGenerated.generated.h"')
text = "\n".join(lines)

outp = os.path.join(OUT, "PBGenerated.h")
io.open(outp, "w", encoding="utf-8", newline="\n").write(text)
print("written %s (%d KB)" % (outp, len(text)//1024))
print("dropped delegate members: %d" % len(dropped))
for d in dropped[:20]: print("   ", d)
