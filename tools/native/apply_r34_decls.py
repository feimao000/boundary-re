#!/usr/bin/env python
"""Insert the task-11 round34 native fields + declarations into PBGenerated.h (idempotent, marked blocks only).

Per class inserts/replaces:
    // ---- PBRecomp native round34 (task-11) ----
        <plain fields; native offsets in comments>
        <method declarations>
    // ---- end PBRecomp native round34 (task-11) ----
No existing lines/fields are touched. Fields are plain C++ members (no UPROPERTY -> no UHT blueprint
restrictions for FPBCaughtData), matching the native offsets noted in PBRecompNativeRound34.cpp.
"""
import os, sys, re, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _paths import src_dir

BLOCKS = {
    "APBCharacter": {
        "fields": [
            "// native offsets: CurrentCaughtData 0x11b8 (CaughtObjectType 0x11e0); GamepadRotateInput 0xb50;",
            "// AxisInputToController 0xb5c; AnimSimulateMovementInput 0xc04; MovementInput 0xbf8;",
            "// WallAttachPoint 0xb0c; WallAttachRotation 0xb24 (FVector copies in 0x17BA540/0x17BA570/0x17BA5A0/",
            "// 0x17BADC0/0x17BB070/0x17BB0A0; CaughtObjectType used by compare4 0x17BB540/580/5C0/0x17BBA80)",
            "FPBCaughtData CurrentCaughtData;",
            "FVector GamepadRotateInput;",
            "FVector AxisInputToController;",
            "FVector AnimSimulateMovementInput;",
            "FVector MovementInput;",
            "FVector WallAttachPoint;",
            "FVector WallAttachRotation;",
        ],
        "decls": [
            "bool IsCatchedDestructibleMesh();",
            "bool IsCatchedStatic();",
            "bool IsCatchedStaticMesh();",
            "bool IsMoveRelatively();",
            "FVector GetAnimSimulateMovementInput() const;",
            "FVector GetAxisInput() const;",
            "FVector GetAxisInputToController() const;",
            "FVector GetMovementInput() const;",
            "FVector GetWallAttachPoint() const;",
            "FVector GetWallAttachRotation() const;",
        ],
    },
    "APBMarker": {
        "fields": ["FVector LastLocation;   // native 0x264 (0x1826F10)"],
        "decls": ["FVector GetLastLocation() const;"],
    },
    "UPBSpringComponent": {
        "fields": ["FVector PivotLocation;   // native 0x160 (0x1872740)"],
        "decls": ["FVector GetPivotLocation() const;"],
    },
    "APBWeapon": {
        "fields": ["FVector AimToAlignSocketOffset;   // native 0x3b8 (0x18874F0)"],
        "decls": ["FVector GetAimToAlignSocketOffset() const;"],
    },
    "UPBSettingOption": {
        # OptionName/Title/Description were added by bp-a r4 already -> no field here.
        "fields": [],
        "decls": ["UPBSettingOption* GetRootParent();"],
    },
    "UProjectBoundaryUserSettings": {
        "fields": [],
        "decls": [
            "uint8 GetEnumUserSetting(FName OptionName);",
            "static UProjectBoundaryUserSettings* GetProjectBoundaryUserSettings();",
        ],
    },
    "UPBBoolSettingOption": {
        "fields": [],
        "decls": ["void SetUserSetting(bool Value);"],
    },
}
MARK = "// ---- PBRecomp native round34 (task-11) ----"
ENDMARK = "// ---- end PBRecomp native round34 (task-11) ----"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--file", default=os.path.join(src_dir(), "PBGenerated.h"))
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    path = a.file
    txt = open(path, encoding="utf-8", errors="ignore").read()
    missing = []
    changed = 0
    for pc in sorted(BLOCKS):
        blk = BLOCKS[pc]
        m = re.search(r"class\s+%s\s*:\s*public\s+[\w:]+\s*\{" % re.escape(pc), txt)
        if not m:
            missing.append(pc)
            continue
        i = m.end()
        depth = 1
        j = i
        while j < len(txt) and depth > 0:
            if txt[j] == "{":
                depth += 1
            elif txt[j] == "}":
                depth -= 1
            j += 1
        body = txt[i:j]
        pat = re.compile(r"\n?[ \t]*" + re.escape(MARK) + r".*?" + re.escape(ENDMARK) + r"[ \t]*\n", re.S)
        body2 = pat.sub("\n", body)
        pm = re.search(r"public:\s*\n", body2)
        if not pm:
            missing.append(pc + " (no public:)")
            continue
        lines = ["\t" + MARK]
        for f in blk.get("fields", []):
            lines.append(("\t" + f) if f.lstrip().startswith("//") else ("\t" + f))
        for d in blk.get("decls", []):
            lines.append("\t" + d)
        lines.append("\t" + ENDMARK)
        block = "\n" + "\n".join(lines) + "\n"
        body3 = body2[:pm.end()] + block + body2[pm.end():]
        if body3 != body:
            txt = txt[:i] + body3 + txt[j:]
            changed += 1
    if a.dry:
        print("dry: would update %d classes; missing=%s" % (changed, missing))
        return
    open(path, "w", encoding="utf-8", newline="\n").write(txt)
    nf = sum(len(v.get("fields", [])) for v in BLOCKS.values())
    nd = sum(len(v.get("decls", [])) for v in BLOCKS.values())
    print("updated %d classes; fields=%d decls=%d; missing=%s" % (changed, nf, nd, missing))


if __name__ == "__main__":
    main()
