# -*- coding: utf-8 -*-
import re, collections
log = open(r"C:\Users\33735\Desktop\Daily\RE\out\bp-b_work\transcribe_out\all.log", encoding="utf-8").read().splitlines()
groups = collections.defaultdict(collections.Counter)
for ln in log:
    if not ln.startswith("SKIP "):
        continue
    parts = ln.split(None, 2)
    if len(parts) < 3:
        continue
    reason = parts[2]
    k = reason.split(":")[0]
    detail = reason.split(":", 1)[1] if ":" in reason else ""
    groups[k][detail[:60]] += 1
for k in ("expr", "stmt", "method", "k2node-assign", "local-type", "param-type", "switch", "type-conflict"):
    print("=== " + k, sum(groups[k].values()))
    for d, n in groups[k].most_common(25):
        print("  %3d  %s" % (n, d))
