#!/usr/bin/env python
"""Analyze the 154 kind=complex thunk-only rows from getter_plan.tsv.

Prints compact per-function feature signatures and full condensed disasm so we can pick
mechanically transliterable patterns for gen_complex_batch.py.
"""
import os, sys, re, collections
sys.path.insert(0, os.path.dirname(__file__))
import ninfo
import classify_getters as cg

from _paths import work_dir
WORK = work_dir()


def load_plan():
    rows = [l.rstrip("\n").split("\t") for l in open(os.path.join(WORK, "getter_plan.tsv"), encoding="utf-8")][1:]
    return [r for r in rows if r[6] == "complex"]


def cut_fn(rva, maxins=500):
    cut = []
    for i in ninfo.disasm(rva, maxins):
        cut.append(i)
        if i.mnemonic == "ret":
            break
    return cut


def feats(cut):
    reads = []
    for i in cut:
        rr = cg.read_from_rcx(i)
        if rr:
            reads.append(rr)
    calls = [i for i in cut if i.mnemonic == "call"]
    jcc = [i for i in cut if i.mnemonic.startswith("j") and i.mnemonic not in ("jmp",)]
    ret_in_r8 = any("[r8" in i.op_str for i in cut)
    ret_eax = any(i.mnemonic in ("sete", "setne", "setl", "setle", "setg", "setge", "setb", "setbe", "seta", "setae") for i in cut)
    deref = any(re.search(r"\[(rax|rdx|rsi|rdi|r9|r10|r11|r12|r13|r14|r15) \+ (0x[0-9a-fA-F]+)\]", i.op_str) and i.mnemonic not in ("lea",) for i in cut)
    return reads, calls, jcc, ret_in_r8, ret_eax, deref


def fmt(i):
    a = i.address - 0x140000000
    return "%X: %s %s" % (a, i.mnemonic, i.op_str)


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "summary"
    rows = load_plan()
    if mode == "summary":
        buckets = collections.Counter()
        for r in rows:
            rva = int(r[0], 16)
            cut = cut_fn(rva)
            reads, calls, jcc, r8, setcc, deref = feats(cut)
            if calls:
                k = "CALLS"
            elif deref:
                k = "DEREF"
            elif setcc:
                k = "SETCC"
            elif r8:
                k = "R8"
            elif reads:
                k = "READS"
            else:
                k = "OTHER"
            buckets[k] += 1
        print(dict(buckets))
        for r in rows:
            rva = int(r[0], 16)
            cut = cut_fn(rva)
            reads, calls, jcc, r8, setcc, deref = feats(cut)
            if calls:
                k = "CALLS"
            elif deref:
                k = "DEREF"
            elif setcc:
                k = "SETCC"
            elif r8:
                k = "R8"
            elif reads:
                k = "READS"
            else:
                k = "OTHER"
            print("%s %-44s %-6s ins=%-3d reads=%s calls=%d jcc=%d" % (
                r[0], (r[2] + "::" + r[3])[:44], k, len(cut),
                ",".join("0x%X:%s" % (o, t) for o, t in reads[:6]), len(calls), len(jcc)))
    elif mode == "dump":
        want = set(a.upper() for a in sys.argv[2:])
        for r in rows:
            if want and r[0].upper() not in want:
                continue
            rva = int(r[0], 16)
            cut = cut_fn(rva)
            reads, calls, jcc, r8, setcc, deref = feats(cut)
            print("==== %s %s::%s ins=%d reads=%s r8=%s setcc=%s deref=%s" % (
                r[0], r[2], r[3], len(cut), ",".join("0x%X:%s" % (o, t) for o, t in reads[:6]), r8, setcc, deref))
            for i in cut[:60]:
                print("  " + fmt(i))


if __name__ == "__main__":
    main()
