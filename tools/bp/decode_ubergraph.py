# -*- coding: utf-8 -*-
"""decode_ubergraph.py -- single-asset BP decoder for the ubergraph export that decode_full2
rejects (its strict tot==buf check fails on padded scripts; here tot<=buf + ENDOFSCRIPT).
Usage: python tools/bp/decode_ubergraph.py <ClassName_C> [timeout_sec]
Writes drafts_ui_full/<Cls>/ExecuteUbergraph_<Cls>.cpp + refreshes ui_full_stats/<Cls>.json."""
import sys, os, re, json, csv
R = os.environ.get("RE_ROOT") or r"C:\Users\33735\Desktop\Daily\RE"
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(R, "out")); sys.path.append(REPO)
OUT = os.path.join(R, "out", "bp-b_work")
DRAFTS = os.path.join(OUT, "drafts_ui_full")
STATS = os.path.join(OUT, "ui_full_stats")


def decode_uber(cls):
    import k2disasm as K, k2mem, k2scan, k2struct, k2cpp
    import uasset_parse as UP, uasset_exports as UE
    full = {r["cls"]: r for r in csv.DictReader(open(os.path.join(OUT, "full_ui_index.tsv"), encoding="utf-8"), delimiter="\t")}
    r = full[cls]
    p = r["file"]; ux = p[:-7] + ".uexp"
    d = open(p, "rb").read(); o = UP.parse_summary(d); names = UP.read_names(d, o)
    exps = UE.read_exports(d, o, names); imps = UP.read_imports(d, o, names)
    ue = open(ux, "rb").read()
    K.NAMES = names; K.IMPORTS = [i[3] for i in imps]; K.EXPORTS = [(x["name"], x["off"], x["size"]) for x in exps]
    for e in exps:
        if not e["name"].startswith("ExecuteUbergraph"):
            continue
        seg = ue[e["off"] - len(d): e["off"] - len(d) + e["size"]]
        best = None
        for ep, buf, ser in k2scan.find_script(seg):
            try:
                ms, _, tot = k2mem.analyze(seg[ep:ep + ser])
                if tot <= buf and ms and "ENDOFSCRIPT" in ms[-1][1] and (best is None or buf > best[0]):
                    best = (buf, ms)
            except Exception:
                pass
        if not best:
            raise Skip("uber-no-script:%s" % e["name"])
        ms = best[1]
        labels = set()
        for o2, s in ms:
            for k, t in k2struct.targets_of(s):
                labels.add(t)
        lines = []
        ntodo = 0
        for o2, s in ms:
            if o2 in labels:
                lines.append("L_%d:" % o2)
            ln = k2cpp.conv_stmt(s)
            if "/*TODO*/" in ln or "/*context*/" in ln:
                ntodo += 1
            lines.append("    " + ln)
        od = os.path.join(DRAFTS, cls[:-2])
        os.makedirs(od, exist_ok=True)
        fn = re.sub(r"[^A-Za-z0-9_.-]", "_", e["name"])[:100]
        open(os.path.join(od, fn + ".cpp"), "w", encoding="utf-8").write("\n".join(lines) + "\n")
        json.dump(dict(cls=cls[:-2], asset=r["asset"], parent=r["parent"], nfunc=len(exps),
                       nstmt=len(lines), ntodo=ntodo, funcs=[x["name"] for x in exps]),
                  open(os.path.join(STATS, cls[:-2] + ".json"), "w", encoding="utf-8"), ensure_ascii=False)
        print("wrote %s: stmts=%d todo=%d" % (fn, len(lines), ntodo))


class Skip(Exception):
    pass


def main():
    cls = sys.argv[1]
    if not cls.endswith("_C"):
        cls += "_C"
    import multiprocessing as mp
    to = float(sys.argv[2]) if len(sys.argv) > 2 else 60.0
    p = mp.Process(target=decode_uber, args=(cls,))
    p.start(); p.join(to)
    if p.is_alive():
        p.terminate(); p.join()
        print("TIMEOUT %s" % cls)


if __name__ == "__main__":
    main()
