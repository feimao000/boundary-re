#!/usr/bin/env python
"""Insert the task-11 round36 complex-batch1 declarations + plain fields into PBGenerated.h.

Reads complex_pb_edits.json (written by gen_complex_batch.py):
    { "Class": {"fields": ["<plain field decl> // comment", ...], "decls": ["<method>;", ...]}, ... }
Per class inserts/replaces a marked block right after the first `public:`:
    // ---- PBRecomp native complex-batch1 (task-11 r36) ----
        <fields>
        <decls>
    // ---- end PBRecomp native complex-batch1 (task-11 r36) ----
Nothing else is touched; idempotent (re-running replaces the block).
"""
import os, sys, re, json, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _paths import src_dir, work_dir

MARK = "// ---- PBRecomp native complex-batch1 (task-11 r36) ----"
ENDMARK = "// ---- end PBRecomp native complex-batch1 (task-11 r36) ----"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--file", default=os.path.join(src_dir(), "PBGenerated.h"))
    ap.add_argument("--edits", default=os.path.join(work_dir(), "complex_pb_edits.json"))
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    edits = json.load(open(a.edits, encoding="utf-8"))
    raw = open(a.file, "rb").read()
    # preserve the file's line ending style (PBGenerated.h is CRLF in the tree)
    crlf = raw.count(b"\r\n") > (raw.count(b"\n") // 2)
    txt = raw.decode("utf-8", errors="ignore").replace("\r\n", "\n")
    changed = 0
    missing = []
    for pc in sorted(edits):
        blk = edits[pc]
        m = re.search(r"class\s+%s\s*:\s*public\s+[\w:]+\s*\{" % re.escape(pc), txt)
        if not m:
            missing.append(pc + " (class)")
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
            lines.append("\t" + f)
        for d in blk.get("decls", []):
            lines.append("\t" + d)
        lines.append("\t" + ENDMARK)
        block = "\n" + "\n".join(lines) + "\n"
        body3 = body2[:pm.end()] + block + body2[pm.end():]
        if body3 != body:
            txt = txt[:i] + body3 + txt[j:]
            changed += 1
    if a.dry:
        print("dry: would change %d classes; missing=%s" % (changed, missing))
        return
    out = txt.replace("\n", "\r\n") if crlf else txt
    open(a.file, "wb").write(out.encode("utf-8"))
    print("updated %d classes (%d edits); missing=%s" % (changed, len(edits), missing))


if __name__ == "__main__":
    main()
