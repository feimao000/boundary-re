"""Resolve BP-template ISM mesh references. (fixed: parse_props returns (d, list, end))"""
import json
import os
import sys

sys.path.insert(0, r"C:\Users\33735\Desktop\Daily\boundary-re\tools\levels")
import umap


def resolve(bp_uasset_path):
    pkg = umap.Package(bp_uasset_path)
    combined = pkg.A + pkg.U
    out = {}
    for e in pkg.exports:
        if "GEN_VARIABLE" not in e["name"]:
            continue
        cls_name = (pkg.import_path(-e["cls"] - 1) if e["cls"] < 0 else (pkg.fname(e["cls"]) or ""))
        if "InstancedStaticMesh" not in cls_name:
            continue
        d, plist, end = umap.parse_props(pkg, combined, e["off"], e["off"] + e["size"], limit=400)
        sm = d.get("StaticMesh")
        if sm is None:
            out.setdefault("props_seen", []).append(sorted(d.keys()))
            continue
        if isinstance(sm, int):
            out["mesh"] = pkg.import_path(sm)
        elif isinstance(sm, str):
            out["mesh"] = sm
        elif isinstance(sm, (list, tuple)) and sm:
            first = sm[0]
            out["mesh"] = pkg.import_path(first) if isinstance(first, int) else str(first)
        out["template_export"] = e["name"]
        break
    return out


def main():
    argv = sys.argv[1:]
    out_path = "ism_bp_mesh.json"
    if "--out" in argv:
        i = argv.index("--out")
        out_path = argv[i + 1]
        del argv[i:i + 2]
    table = {}
    for p in argv:
        pkg = umap.Package(p)
        cls = None
        for e in pkg.exports:
            if e["name"].startswith("Default__"):
                cls = e["name"][len("Default__"):]
                break
        if not cls:
            cls = os.path.splitext(os.path.basename(p))[0] + "_C"
        r = resolve(p)
        if r.get("mesh"):
            table[cls] = {"mesh": r["mesh"], "source": "bp", "bp_package": os.path.basename(p)}
            print("%-45s -> %s" % (cls, r["mesh"]))
        else:
            table[cls] = {"mesh": None, "source": "bp-unresolved", "bp_package": os.path.basename(p),
                          "props_seen": r.get("props_seen")}
            print("%-45s -> UNRESOLVED  props=%s" % (cls, r.get("props_seen")))
    with open(out_path, "w", encoding="utf-8") as f:
        json.dump(table, f, ensure_ascii=False, indent=1)
    print("table ->", out_path)


if __name__ == "__main__":
    main()
