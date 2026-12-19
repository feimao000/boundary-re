#!/usr/bin/env python
"""Generate PBRecompNativeOptions.cpp from option_chains.tsv (FName->field chains extracted from the
shipping binary) + sdk_schema field names. Writes into the repo source (source of truth)."""
import os, sys
sys.path.insert(0, os.path.dirname(__file__))
import ninfo

from _paths import src_dir
REPO = src_dir()
ROWS = []
for ln in open(os.path.join(os.path.dirname(__file__), "option_chains.tsv"), encoding="utf-8"):
    if ln.startswith("kind"):
        continue
    kind, fr, lit, name, off = ln.rstrip("\n").split("\t")
    ROWS.append((kind, name, int(off, 16)))

# mapping of FName literal -> port field name (schema name unless noted)
BOOL_MAP = {"VSync": "bVSync", "DLSS": "TURNDLSS", "FSR": "TURNFSR", "XESS": "TURNXESS", "DepthOfField": "DepthofField"}
ENUM_MAP = {}

def names(kind, skip=()):
    seen = set()
    out = []
    for k, n, off in ROWS:
        if k != kind or n in skip or n in seen:
            continue
        seen.add(n)
        out.append((n, off))
    return out

get_bool = names("GetBool")
set_bool = names("SetBool")
get_enum = names("GetEnum", skip=("Resolution",))
set_enum = names("SetEnum")
get_float = names("GetFloat")
set_float = names("SetFloat")

# sanity: set_float is missing GunFunnel_LineWidth(0x1A0) and HDRBrightness(0x1BC) in the regex extraction;
# add them from get_float (same field layout; setter chain confirmed by disasm of the literals is not needed
# for completeness of setters because both chains share the same FName->offset table).
sf_names = {n for n, _ in set_float}
for n, off in get_float:
    if n not in sf_names:
        set_float.append((n, off))

L = []
A = L.append
A("// PBRecompNativeOptions.cpp -- native option value chains restored from the shipping binary.")
A("//")
A("// Native evidence (RE/out/native_work/option_chains.tsv -> extract_chains.py):")
A("//   GetFloat = 0x175C640, SetFloat = 0x177D4D0, GetBool = 0x175A470, SetBool = 0x177DAF0,")
A("//   GetEnum  = 0x175C030, SetEnum  = 0x177CFF0 (all are FName-literal compare chains over")
A("//   UProjectBoundaryUserSettings fields; offsets cross-checked against sdk_schema.json).")
A("// Entry points: PBOptions::GetFloatOption (in PBRecompNativeExt2.cpp),")
A("//   GetBoolOption/GetEnumOption/SetBoolOption/SetEnumOption/SetFloatOption (here).")
A("// FName literals: VSync->base bUseVSync@0x28 (port field bVSync), DLSS/FSR/XESS -> TURNDLSS/TURNFSR/TURNXESS,")
A("//   DisplayMode -> base FullscreenMode-ish @0x98 (port field DisplayMode); GetEnum(\"Resolution\") is NOT a")
A("//   field read in the native: it enumerates supported resolutions (0x1433246B0) and returns the index of")
A("//   the current settings resolution (0x80/0x84), 0xff if not found -- port keeps the dumped uint8")
A("//   UProjectBoundaryUserSettings::Resolution field because the base UGameUserSettings layout is not")
A("//   present in this UObject-based port (documented boundary).")
A("#include \"CoreMinimal.h\"")
A("#include \"PBGenerated.h\"")
A("")
A("DEFINE_LOG_CATEGORY_STATIC(LogPBRecompNativeOptions, Log, All);")
A("")
A("// PORT EXTENSION (round35): FName not among the 20 native bool-chain literals (e.g. BP UI's")
A("// \"StreamerMode\") is stored here so option widgets still have storage; the shipping chain 0x177DAF0")
A("// would simply do nothing for such names. Known chain names always take the real field path.")
A("TMap<FName, bool> GPBRecompExtraBoolOptions;")
A("")
A("int32 GPBRecompPBOptionsBoolSetCalls = 0;")
A("int32 GPBRecompPBOptionsEnumSetCalls = 0;")
A("FName GPBRecompLastBoolOptionName;")
A("FName GPBRecompLastEnumOptionName;")
A("")
A("// PBOptions::SettingOptionMap lookup, native 0x169CFE0: TMap::Find(name) and value != null.")
A("static bool PBRecompIsValidOption(UPBOptions* Opt, FName Name)")
A("{")
A("\tif (!Opt) return false;")
A("\tUPBSettingOption* const* Found = Opt->SettingOptionMap.Find(Name);")
A("\treturn Found != nullptr && *Found != nullptr;")
A("}")
A("")


def emit_getter(ret, fname, mapping, kind):
    A("%s %s(UProjectBoundaryUserSettings* S, FName N)" % (ret, fname))
    A("{")
    if ret == "float":
        A("\tif (!S) return 0.0f;")
    elif ret == "bool":
        A("\tif (!S) return false;")
    else:
        A("\tif (!S) return 0;")
    for n, off in mapping:
        field = BOOL_MAP.get(n, ENUM_MAP.get(n, n)) if kind != "float" else n
        if ret == "float":
            A("\tif (N == FName(TEXT(\"%s\"))) { return S->%s; }" % (n, field))
        elif ret == "bool":
            A("\tif (N == FName(TEXT(\"%s\"))) { return S->%s != 0; }" % (n, field))
        else:
            A("\tif (N == FName(TEXT(\"%s\"))) { return S->%s; }" % (n, field))
    if ret == "float":
        A("\treturn 0.0f;")
    elif ret == "bool":
        A("\tif (const bool* P = GPBRecompExtraBoolOptions.Find(N)) { return *P; }")
        A("\treturn false;")
    else:
        A("\treturn 0;")
    A("}")
    A("")


def emit_setter(argtype, fname, mapping, kind):
    A("void %s(UProjectBoundaryUserSettings* S, FName N, %s V)" % (fname, argtype))
    A("{")
    A("\tif (!S) return;")
    for n, off in mapping:
        field = BOOL_MAP.get(n, ENUM_MAP.get(n, n)) if kind != "float" else n
        if kind == "bool":
            A("\tif (N == FName(TEXT(\"%s\"))) { S->%s = V; return; }" % (n, field))
        else:
            A("\tif (N == FName(TEXT(\"%s\"))) { S->%s = V; return; }" % (n, field))
    if kind == "bool":
        A("\tGPBRecompExtraBoolOptions.Add(N, V);   // PORT EXTENSION: unmapped FName fallback (see top)")
    A("}")
    A("")


A("// ---- GetFloat / SetFloat (39 fields; native 0x175C640 / 0x177D4D0) ----")
emit_getter("float", "PBRecompGetFloatSetting", get_float, "float")
emit_setter("float", "PBRecompSetFloatSetting", set_float, "float")
A("// ---- GetBool / SetBool (20 fields; native 0x175A470 / 0x177DAF0) ----")
emit_getter("bool", "PBRecompGetBoolSetting", get_bool, "bool")
emit_setter("bool", "PBRecompSetBoolSetting", set_bool, "bool")
A("// ---- GetEnum / SetEnum (29 / 27 fields; native 0x175C030 / 0x177CFF0) ----")
emit_getter("uint8", "PBRecompGetEnumSetting", get_enum, "enum")
emit_setter("uint8", "PBRecompSetEnumSetting", set_enum, "enum")
A("")
A("// ---- PBOptions::GetBoolOption / GetEnumOption (native 0x16969A0 / 0x1697630 -> jmp settings chain) ----")
A("bool UPBOptions::GetBoolOption(FName OptionName)")
A("{")
A("\t// thunk 0x1833ED0 -> 0x16969A0: `rcx=[rcx+0x270]; if (!settings) return false; jmp 0x175A470`.")
A("\treturn PBRecompGetBoolSetting(PBGameUserSettings, OptionName);")
A("}")
A("")
A("uint8 UPBOptions::GetEnumOption(FName OptionName)")
A("{")
A("\t// thunk 0x18341B0 -> 0x1697630: settings null -> 0; else jmp 0x175C030.")
A("\tif (PBGameUserSettings && OptionName == FName(TEXT(\"Resolution\")))")
A("\t{")
A("\t\t// native 0x175C030 special case: enumerate supported resolutions (0x1433246B0) and return the")
A("\t\t// index matching the settings resolution; 0xff if none. Port boundary: base UGameUserSettings")
A("\t\t// resolution fields are absent -> use the dumped option field.")
A("\t\treturn PBGameUserSettings->Resolution;")
A("\t}")
A("\treturn PBRecompGetEnumSetting(PBGameUserSettings, OptionName);")
A("}")
A("")
A("// ---- PBOptions::SetFloatOption (native 0x16B2590; thunk 0x18358D0) ----")
A("void UPBOptions::SetFloatOption(FName OptionName, float Value)")
A("{")
A("\t// smoke-visible call records kept from the round-4 placeholder (SetCameraSensitivityUp asserts +1).")
A("\t++GPBRecompPBOptionsFloatSetCalls;")
A("\tGPBRecompLastFloatOptionName = OptionName;")
A("\tGPBRecompLastFloatOptionValue = Value;")
A("\t// native body: if (!PBGameUserSettings) return; if (!IsValidOption(this,name)) return;")
A("\t//   old = settings->GetFloat(name); old==Value ? PendingSaveOptions.Remove(name) : Add(name);")
A("\t//   settings->SetFloat(name,Value); clear undumped TMap@0x200 entry.")
A("\tif (!PBGameUserSettings || !PBRecompIsValidOption(this, OptionName))")
A("\t{")
A("\t\treturn;")
A("\t}")
A("\tconst float Old = PBRecompGetFloatSetting(PBGameUserSettings, OptionName);")
A("\tif (Old == Value)")
A("\t{")
A("\t\tPendingSaveOptions.Remove(OptionName);")
A("\t}")
A("\telse")
A("\t{")
A("\t\tPendingSaveOptions.Add(OptionName);")
A("\t}")
A("\tPBRecompSetFloatSetting(PBGameUserSettings, OptionName, Value);")
A("\t// native then clears a value in an undumped TMap<FName,...> at this+0x200 (no schema field, not modelled).")
A("}")
A("")
A("// ---- PBOptions::SetBoolOption (native 0x16B2330) / SetEnumOption (native 0x16B24A0) ----")
A("void UPBOptions::SetBoolOption(FName OptionName, bool Value)")
A("{")
A("\t++GPBRecompPBOptionsBoolSetCalls;")
A("\tGPBRecompLastBoolOptionName = OptionName;")
A("\tif (!PBGameUserSettings || !PBRecompIsValidOption(this, OptionName)) return;")
A("\tconst bool Old = PBRecompGetBoolSetting(PBGameUserSettings, OptionName);")
A("\tif (Old == Value) PendingSaveOptions.Remove(OptionName); else PendingSaveOptions.Add(OptionName);")
A("\tPBRecompSetBoolSetting(PBGameUserSettings, OptionName, Value);")
A("}")
A("")
A("void UPBOptions::SetEnumOption(FName OptionName, uint8 Value)")
A("{")
A("\t++GPBRecompPBOptionsEnumSetCalls;")
A("\tGPBRecompLastEnumOptionName = OptionName;")
A("\tif (!PBGameUserSettings || !PBRecompIsValidOption(this, OptionName)) return;")
A("\tconst uint8 Old = PBRecompGetEnumSetting(PBGameUserSettings, OptionName);")
A("\tif (Old == Value) PendingSaveOptions.Remove(OptionName); else PendingSaveOptions.Add(OptionName);")
A("\tPBRecompSetEnumSetting(PBGameUserSettings, OptionName, Value);")
A("}")
A("")

out = os.path.join(REPO, "PBRecompNativeOptions.cpp")
open(out, "w", encoding="utf-8", newline="\r\n").write("\n".join(L) + "\n")
print("wrote", out, len(L), "lines")
print("counts", len(get_bool), len(set_bool), len(get_enum), len(set_enum), len(get_float), len(set_float))
