#!/usr/bin/env python
"""Idempotently insert the task-11 round32 native getter declarations into PBGenerated.h.

Only inserts/refreshes a marked block inside each class:
    // ---- PBRecomp native getters (task-11 r32) ----
        <ret> <Method>();
    // ---- end PBRecomp native getters (task-11 r32) ----
Nothing else is changed (no fields, no existing lines). Re-running replaces the marked block.
Usage: python apply_getter_decls.py [--file <PBGenerated.h>] [--dry]
"""
import os, sys, re, argparse

WORK = os.path.dirname(os.path.abspath(__file__))
from _paths import repo_root, src_dir
REPO = repo_root()
DEFAULT = os.path.join(src_dir(), "PBGenerated.h")
MARK = "// ---- PBRecomp native getters (task-11 r32) ----"
ENDMARK = "// ---- end PBRecomp native getters (task-11 r32) ----"


def load_decls():
    by = {}
    for ln in open(os.path.join(WORK, "getter_batch.tsv"), encoding="utf-8"):
        p = ln.rstrip("\n").split("\t")
        if p[0] == "rva" or len(p) < 10:
            continue
        rva, pc, method, ret, field, expr, read, ftype, kind, note = p[:10]
        if kind == "declared-const":
            continue
        by.setdefault(pc, []).append("%s %s();" % (ret, method))
    return by


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--file", default=DEFAULT)
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    path = a.file
    txt = open(path, encoding="utf-8", errors="ignore").read()
    by = load_decls()
    changed = 0
    missing = []
    for pc in sorted(by):
        decls = by[pc]
        m = re.search(r"class\s+%s\s*:\s*public\s+[\w:]+\s*\{" % re.escape(pc), txt)
        if not m:
            missing.append(pc)
            continue
        # find matching closing brace of the class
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
        # remove old marked block if present
        pat = re.compile(r"\n?[ \t]*" + re.escape(MARK) + r".*?" + re.escape(ENDMARK) + r"[ \t]*\n", re.S)
        body2 = pat.sub("\n", body)
        # find first `public:` after GENERATED_BODY
        pm = re.search(r"public:\s*\n", body2)
        if not pm:
            missing.append(pc + " (no public:)")
            continue
        indent = "\t"
        block = "\n%s%s\n" % (indent, MARK)
        for d in decls:
            block += "%s%s\n" % (indent, d)
        block += "%s%s\n" % (indent, ENDMARK)
        body3 = body2[:pm.end()] + block + body2[pm.end():]
        if body3 != body:
            txt = txt[:i] + body3 + txt[j:]
            changed += 1
    if a.dry:
        print("dry: would update %d classes; missing %s" % (changed, missing))
        return
    open(path, "w", encoding="utf-8", newline="\n").write(txt)
    total = sum(len(v) for v in by.values())
    print("updated %d classes / %d declarations; missing=%s" % (changed, total, missing))


if __name__ == "__main__":
    main()
