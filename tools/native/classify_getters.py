#!/usr/bin/env python
"""Classify pending ProjectBoundary thunk-only functions (exec thunks that ARE the native body).
For each: disassemble, detect the simple field-read pattern, map to sdk_schema prop + PBGenerated field,
resolve whether the method is already declared / conflict. Emits getter_plan.tsv.
"""
import os, sys, re, json, collections
sys.path.insert(0, os.path.dirname(__file__))
import ninfo

from _paths import out_dir, work_dir, repo_root, src_dir
OUT = out_dir()
WORK = work_dir()
REPO = repo_root()
SRC = src_dir()
SDK = json.load(open(os.path.join(OUT, "sdk_schema.json"), encoding="utf-8"))


def find_prop(cls, off):
    """walk schema base chain; return (owner_class, prop dict) or None"""
    seen = set()
    while cls and cls not in seen:
        seen.add(cls)
        v = SDK.get(cls)
        if not v:
            return None
        for p in (v.get("props") or []):
            if p.get("off") == off:
                return cls, p
        cls = v.get("base")
    return None


def parse_pbgenerated():
    """class -> {fields: {name: type}, methods: set(names)}"""
    txt = open(os.path.join(SRC, "PBGenerated.h"), encoding="utf-8", errors="ignore").read()
    classes = {}
    for m in re.finditer(r"class\s+(\w+)\s*:\s*public\s+[\w:]+\s*\{", txt):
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
        # strip comments to avoid matching commented declarations
        body_nc = re.sub(r"//[^\n]*", "", body)
        fields = {}
        methods = set()
        for em in re.finditer(r"\b(\w+)\s*\(", body_nc):
            methods.add(em.group(1))
        # field decls: lines ending with ';' that are not function declarations
        for line in body_nc.splitlines():
            s = line.strip()
            if not s.endswith(";") or "(" in s or s.startswith("UPROPERTY") or s.startswith("GENERATED"):
                continue
            mm = re.match(r"(.+?)\s+(\w+)\s*(?:\[[^\]]*\])?\s*;\s*$", s)
            if mm:
                fields[mm.group(2)] = mm.group(1).strip()
        classes[m.group(1)] = {"fields": fields, "methods": methods, "body": body}
    return classes


def resolve_cls(prefix):
    for c in ("A" + prefix, "U" + prefix, prefix):
        if c in SDK:
            return c
    return None


def read_from_rcx(ins):
    """if ins reads memory at [rcx+off], return (off, type)"""
    op = ins.op_str
    m = re.search(r"\[rcx \+ (0x[0-9a-fA-F]+)\]", op)
    if not m:
        return None
    off = int(m.group(1), 16)
    mn = ins.mnemonic
    if mn == "mov":
        if op.startswith("eax, dword"):
            return off, "int32"
        if op.startswith("rax, qword"):
            return off, "qword"
        if op.startswith("ecx, dword") or op.startswith("edx, dword") or op.startswith("esi, dword") or op.startswith("edi, dword"):
            return off, "int32_other"
        if op.startswith("xmm0, dword"):
            return off, "float"
        if op.startswith("xmm0, qword"):
            return off, "double"
        if op.startswith("xmm0, xmmword"):
            return off, "xmmword"
        if op.startswith("xmm1, dword") or op.startswith("xmm2, dword"):
            return off, "float_other"
    if mn == "movzx":
        if op.startswith("eax, byte"):
            return off, "uint8"
        if op.startswith("eax, word"):
            return off, "uint16"
    if mn == "movsx":
        if op.startswith("eax, byte"):
            return off, "int8"
        if op.startswith("eax, word"):
            return off, "int16"
    if mn == "movsxd" and op.startswith("rax, dword"):
        return off, "int32_64"
    if mn == "movss" and op.startswith("xmm0, dword"):
        return off, "float"
    if mn == "movsd" and op.startswith("xmm0, qword"):
        return off, "double"
    if mn in ("cmp", "test"):
        return off, "_" + mn
    return None


def main():
    rows = [l.rstrip("\n").split("\t") for l in open(os.path.join(WORK, "tracker.tsv"), encoding="utf-8")][1:]
    pending = [r for r in rows if r[3] == "ProjectBoundary" and r[4] == "thunk-only" and r[5] == "pending"]
    clsmap = parse_pbgenerated()
    out = []
    stat = collections.Counter()
    for r in pending:
        rva = int(r[0], 16)
        name = r[1]
        prefix, method = name.split("__", 1) if "__" in name else (name, "?")
        ins = list(ninfo.disasm(rva, 500))
        # cut at first ret
        cut = []
        for i in ins:
            cut.append(i)
            if i.mnemonic == "ret":
                break
        reads = []
        for i in cut:
            rr = read_from_rcx(i)
            if rr:
                reads.append((rr, i))
        # classify
        kind = "complex"
        if reads:
            (off, typ), ins0 = reads[0]
            # require the read to be used for return: look for store to [r8] after it
            store = any(i.mnemonic in ("mov", "movss", "movsd", "movups", "movdqu", "movzx") and "[r8]" in i.op_str for i in cut)
            if store and len(reads) == 1 and typ not in ("_cmp", "_test"):
                kind = "field"
            elif typ in ("_cmp", "_test"):
                kind = "compare"
            elif store:
                kind = "multi_read"
        cls = resolve_cls(prefix)
        sch = find_prop(cls, reads[0][0][0]) if (reads and cls) else None
        prog_cls = None
        if cls:
            for c in ("A" + prefix, "U" + prefix):
                if c in clsmap:
                    prog_cls = c
        field = None
        ftype = None
        pbfield_ok = False
        method_exists = False
        schema_ok = False
        if kind == "field":
            off, typ = reads[0][0]
            if sch:
                schema_ok = True
                field = sch[1]["name"]
                ftype = sch[1]["type"]
                if prog_cls:
                    pf = clsmap[prog_cls]["fields"].get(field)
                    if pf is not None:
                        pbfield_ok = True
                    method_exists = method in clsmap[prog_cls]["methods"]
        stat[(kind, schema_ok, pbfield_ok)] += 1
        out.append({
            "rva": r[0], "name": name, "prefix": prefix, "method": method, "schema_cls": cls or "",
            "prog_cls": prog_cls or "", "kind": kind, "off": ("0x%X" % reads[0][0][0]) if reads else "",
            "read_type": reads[0][0][1] if reads else "", "field": field or "", "field_type": ftype or "",
            "schema_ok": int(schema_ok), "pbfield_ok": int(pbfield_ok), "method_exists": int(method_exists),
            "n_ins": len(cut),
        })
    cols = ["rva", "name", "prefix", "method", "schema_cls", "prog_cls", "kind", "off", "read_type", "field", "field_type",
            "schema_ok", "pbfield_ok", "method_exists", "n_ins"]
    with open(os.path.join(WORK, "getter_plan.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\t".join(cols) + "\n")
        for d in out:
            f.write("\t".join(str(d[c]) for c in cols) + "\n")
    print("rows", len(out), "stat", dict(stat))
    print("kinds", collections.Counter(d["kind"] for d in out))
    print("field+schema+pb ok:", sum(1 for d in out if d["kind"] == "field" and d["schema_ok"] and d["pbfield_ok"] and not d["method_exists"]))
    print("method_exists:", sum(1 for d in out if d["method_exists"]))
    print("non-field samples:")
    for d in out:
        if d["kind"] != "field":
            print(" ", d["rva"], d["name"], d["kind"], d["n_ins"], d["off"], d["read_type"])
    print("field no-schema samples:")
    for d in out:
        if d["kind"] == "field" and not d["schema_ok"]:
            print(" ", d["rva"], d["name"], d["off"], d["read_type"], d["schema_cls"], d["prog_cls"])
    print("field no-pbfield samples:")
    for d in out:
        if d["kind"] == "field" and d["schema_ok"] and not d["pbfield_ok"]:
            print(" ", d["rva"], d["name"], d["off"], d["field"], d["field_type"], d["prog_cls"])


if __name__ == "__main__":
    main()
