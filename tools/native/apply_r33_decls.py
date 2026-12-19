#!/usr/bin/env python
"""Insert the task-11 round33 native declarations into PBGenerated.h (idempotent, marked blocks only).

Only inserts/replaces a marked block inside each class after its first `public:`:
    // ---- PBRecomp native round33 (task-11) ----
        <decl>;
    // ---- end PBRecomp native round33 (task-11) ----
No fields / no other lines are touched. Re-running replaces the block.
"""
import os, sys, re, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _paths import src_dir

DECLS = {
    "UProjectBoundaryUserSettings": [
        "void SetShadowQualityValue(uint8 Value);",
        "void SetTextureQualityValue(uint8 Value);",
    ],
    "UPBHelmetHUD_WeaponDeployed": [
        "void SetCurrentDeployedWeapon(APBWeapon* InWeapon);",
    ],
    "UPBMainMenuManager": [
        "void PushNormalPrompt(TSubclassOf<UCommonActivatableWidget> ActivatableWidgetClass);",
    ],
    "UPBSettingWidget": [
        "void HandleConfirmSaveOption(int32 Action);",
    ],
}
MARK = "// ---- PBRecomp native round33 (task-11) ----"
ENDMARK = "// ---- end PBRecomp native round33 (task-11) ----"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--file", default=os.path.join(src_dir(), "PBGenerated.h"))
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    path = a.file
    txt = open(path, encoding="utf-8", errors="ignore").read()
    missing = []
    changed = 0
    for pc in sorted(DECLS):
        decls = DECLS[pc]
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
        block = "\n\t%s\n" % MARK + "".join("\t%s\n" % d for d in decls) + "\t%s\n" % ENDMARK
        body3 = body2[:pm.end()] + block + body2[pm.end():]
        if body3 != body:
            txt = txt[:i] + body3 + txt[j:]
            changed += 1
    if a.dry:
        print("dry: would update %d classes; missing=%s" % (changed, missing))
        return
    open(path, "w", encoding="utf-8", newline="\n").write(txt)
    print("updated %d classes / %d declarations; missing=%s" % (changed, sum(len(v) for v in DECLS.values()), missing))


if __name__ == "__main__":
    main()
