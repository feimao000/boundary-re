"""Generate BP class inheritance chain JSON (replaces C++ stub approach).

Output: tools/levels/bp_chain.json — {BP_class_name: {"ancestor": "NativeClass", "prefix": "A/U"}}
The deploy/rebuild tools use this at runtime for ISM mesh resolution.
"""
import csv
import json
import re

REPO = r"C:\Users\33735\Desktop\Daily\boundary-re"
INDEX = r"C:\Users\33735\Desktop\Daily\RE\out\bp-a_work\bp_index.tsv"
GEN_H = REPO + r"\ue\Source\ProjectBoundary\PBGenerated.h"
OUT = REPO + r"\tools\levels\bp_chain.json"

rows = list(csv.DictReader(open(INDEX, encoding="utf-8"), delimiter="\t"))
by_cls = {r["cls"]: r for r in rows}

# prefix map from PBGenerated.h
prefixes = {}
for m in re.finditer(r"\bclass ([AU])(\w+)", open(GEN_H, encoding="utf-8", errors="ignore").read()):
    prefixes[m.group(2)] = m.group(1)
# engine fallbacks
prefixes.update({"GameModeBase": "A", "MatineeCameraShake": "A", "Actor": "A",
                 "Pawn": "A", "PlayerController": "A", "SaveGame": "U", "Object": "U"})

# classify
EMPTY = {r["cls"]: r for r in rows if r["nf"] == "0" and not r["existing"]}
print("empty:", len(EMPTY))

# resolve chains
chain = {}
for cls in sorted(EMPTY):
    r = EMPTY[cls]
    p = r["parent"]
    seen = {cls}
    while p.endswith("_C") and p in by_cls and p not in seen:
        seen.add(p)
        p = by_cls[p]["parent"]
    # p is now a native class (or unresolvable BP)
    prefix = prefixes.get(p, "U")
    chain[cls] = {"ancestor": p, "prefix": prefix, "nf": int(r["nf"] or 0)}

json.dump(chain, open(OUT, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
print("written:", OUT, "entries:", len(chain))
# sample
for k in list(chain)[:4]:
    print(" ", k, "->", chain[k])
