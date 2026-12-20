"""Generate stub C++ classes for zero-function BP classes. v2 (clean rewrite).

Reads bp_index.tsv, emits minimal UCLASS stubs in dependency order with correct
A/U prefixes resolved from PBGenerated.h + a known-engine-class table.

Usage: python tools/levels/gen_empty_stubs.py
Output: ue/Source/ProjectBoundary/PBStubBatch*.h + PBStubBatches.h
"""
import csv, io, os, re, sys

REPO = r"C:\Users\33735\Desktop\Daily\boundary-re"
INDEX = r"C:\Users\33735\Desktop\Daily\RE\out\bp-a_work\bp_index.tsv"
GEN_H = os.path.join(REPO, "ue", "Source", "ProjectBoundary", "PBGenerated.h")
OUT_DIR = os.path.join(REPO, "ue", "Source", "ProjectBoundary")
MAX_PER_FILE = 200

# ---- load index ----
rows = list(csv.DictReader(open(INDEX, encoding="utf-8"), delimiter="\t"))
by_cls = {r["cls"]: r for r in rows}
print("index total:", len(rows))

# ---- classify ----
EMPTY = {}      # nf==0, not already in C++
PORTED = set()  # classes with existing C++ (from 'existing' column)
TODO_FUNC = {}  # nf>0, not ported (skip for now; they need real porting)
NATIVE = set()  # non-BP parents

for r in rows:
    cls, p, nf = r["cls"], r["parent"], int(r["nf"] or 0)
    if r["existing"]:
        PORTED.add(cls)
    elif nf == 0:
        EMPTY[cls] = r
    else:
        TODO_FUNC[cls] = r
    if not p.endswith("_C"):
        NATIVE.add(p)

# known engine classes (not in PBGenerated.h)
NATIVE.update({"Actor", "Pawn", "PlayerController", "GameModeBase", "SaveGame",
               "Object", "Character", "Controller", "Info", "Level", "World",
               "MatineeCameraShake"})

print("empty=%d todo_func=%d ported=%d native_parents=%d" % (len(EMPTY), len(TODO_FUNC), len(PORTED), len(NATIVE)))

# ---- scan PBGenerated.h for class prefix map ----
PB_PREFIXES = {}
gen_raw = open(GEN_H, encoding="utf-8", errors="ignore").read()
for m in re.finditer(r"\bclass ([AU])(\w+)", gen_raw):
    PB_PREFIXES[m.group(2)] = m.group(1)
print("PB_PREFIXES entries:", len(PB_PREFIXES))

# ---- prefix resolution ----
def get_prefix(native_cls):
    """Look up A/U prefix for a native class name (no _C suffix)."""
    return PB_PREFIXES.get(native_cls, "U")

def cpp_cls_name(bp_cls):
    """Convert BP class name to C++ class name with A/U prefix."""
    base = bp_cls[:-2] if bp_cls.endswith("_C") else bp_cls
    anc = native_ancestor(bp_cls)
    return get_prefix(anc) + base

def native_ancestor(cls):
    """Walk parent chain (BP classes only) to the ultimate native ancestor name."""
    r = by_cls.get(cls)
    seen = set()
    while r and cls not in seen:
        seen.add(cls)
        p = r["parent"]
        if p.endswith("_C") and p in by_cls:
            cls = p
            r = by_cls[p]
        else:
            return p
    return "Actor"

def get_parent_cpp(cls_or_native):
    """Return the C++ name for a parent (BP class or native)."""
    if cls_or_native.endswith("_C"):
        return cpp_cls_name(cls_or_native)
    return get_prefix(cls_or_native) + cls_or_native

# ---- build stub list in dependency order (parents before children) ----
emitted = set(PORTED) | set(NATIVE)
stub_list = []

def try_emit(cls, depth=0):
    if cls in emitted or depth > 20:
        return
    row = EMPTY.get(cls)
    if not row:
        return  # not a zero-func class; skip
    parent = row["parent"]
    if parent.endswith("_C") and parent in by_cls:
        if parent not in emitted:
            try_emit(parent, depth + 1)
        if parent in emitted:
            cpp_name = cpp_cls_name(cls)
            parent_name = get_parent_cpp(parent)
            if cpp_name != parent_name:
                stub_list.append((cpp_name, parent_name))
            emitted.add(cls)
    elif not parent.endswith("_C"):
        cpp_name = cpp_cls_name(cls)
        parent_name = get_parent_cpp(parent)
        stub_list.append((cpp_name, parent_name))
        emitted.add(cls)

for cls in sorted(EMPTY):
    try_emit(cls)

print("stubs to generate:", len(stub_list))

# ---- write grouped headers ----
os.makedirs(OUT_DIR, exist_ok=True)
guard = "PBStubBatches_h"
master = ["// Auto-generated stub classes for zero-function BP classes.",
          "// Tool: tools/levels/gen_empty_stubs.py | DO NOT EDIT",
          "#ifndef %s" % guard.upper(),
          "#define %s" % guard.upper(),
          "",
          '#include "PBGenerated.h"',
          ""]
files = []
for i in range(0, len(stub_list), MAX_PER_FILE):
    batch = stub_list[i:i + MAX_PER_FILE]
    fname = "PBStubBatch%02d.h" % (i // MAX_PER_FILE + 1)
    files.append((fname, batch))
    master.append('// %s (%d classes)' % (fname, len(batch)))
    master.append('#include "%s"' % fname)
    master.append("")

master.append("#endif // %s" % guard.upper())

with open(os.path.join(OUT_DIR, "PBStubBatches.h"), "w", encoding="utf-8") as f:
    f.write("\n".join(master) + "\n")

for fname, batch in files:
    buf = ["// Auto-generated stub classes. DO NOT EDIT.",
           "// Tool: tools/levels/gen_empty_stubs.py",
           '#pragma once',
           '#include "PBStubBatches.h"',
           ""]
    for cpp_name, parent_cpp in batch:
        buf.append("UCLASS()")
        buf.append("class %s : public %s" % (cpp_name, parent_cpp))
        buf.append("{")
        buf.append("\tGENERATED_BODY()")
        buf.append("};")
        buf.append("")
    with open(os.path.join(OUT_DIR, fname), "w", encoding="utf-8") as f:
        f.write("\n".join(buf) + "\n")
    print("  wrote %s (%d classes)" % (fname, len(batch)))

print("DONE: %d stubs in %d files" % (len(stub_list), len(files)))
