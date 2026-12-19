#!/usr/bin/env python
"""Extract FName-literal -> property-offset chains from the option getter/setter decompiles.
Outputs RE/out/native_work/option_chains.tsv (func_rva, kind, literal_va, name, offset, type)."""
import re, os, sys
sys.path.insert(0, os.path.dirname(__file__))
import ninfo

ROOT = r"C:\Users\33735\Desktop\Daily\RE\out"
OUT = os.path.join(ROOT, "native_work")
FUNCS = {
    "GetBool": 0x175A470, "SetBool": 0x177DAF0,
    "GetEnum": 0x175C030, "SetEnum": 0x177CFF0,
    "GetFloat": 0x175C640, "SetFloat": 0x177D4D0,
}


def str_at(va):
    exe, md = ninfo.load_exe()
    o, av = ninfo.r2o(va - 0x140000000)
    b = exe[o:o + 96]
    return b.split(b"\x00")[0].decode("ascii", "replace")


def parse(kind, rva):
    f = ninfo.containing(rva)
    fn = ninfo.src_for(rva)
    txt = open(os.path.join(ROOT, "src_pdata", fn), encoding="utf-8", errors="ignore").read()
    rows = []
    # find each literal; take the first "param_1 + N" after it
    for m in re.finditer(r"&UNK_([0-9A-Fa-f]+)", txt):
        lit = int(m.group(1), 16)
        tail = txt[m.end():m.end() + 400]
        mm = re.search(r"(?:param_1|param_2)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)", tail)
        if not mm:
            continue
        off = int(mm.group(1), 0)
        name = str_at(lit) if lit >= 0x140000000 else "?"
        rows.append((kind, rva, lit, name, off))
    return rows


def main():
    ninfo.load()
    allrows = []
    for kind, rva in FUNCS.items():
        rs = parse(kind, rva)
        # dedupe consecutive duplicates (some literal appears twice)
        seen = set()
        for r in rs:
            k = (r[3], r[4])
            if k in seen:
                continue
            seen.add(k)
            allrows.append(r)
    out = os.path.join(OUT, "option_chains.tsv")
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("kind\tfunc_rva\tliteral_va\tname\toffset\n")
        for r in allrows:
            f.write("%s\t0x%X\t0x%X\t%s\t0x%X\n" % r)
    from collections import Counter
    print("wrote", out, len(allrows), Counter(r[0] for r in allrows))
    for r in allrows[:8]:
        print(r)


if __name__ == "__main__":
    main()
