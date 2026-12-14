# sweep_full.py -- 全 opcode 宽度扫描（CF 判据）
import json, io, struct, sys

W0=json.load(io.open("out/kismet_widths_final.json",encoding="utf-8"))
BASE={int(k,16):v for k,v in W0.items()}
d=json.load(io.open("out/kismet_corpus.json",encoding="utf-8"))
FUNCS=[bytes.fromhex(f["bc"]) for p in d.values() for f in p["funcs"]]

def cf_count(W):
    total=0
    for bc in FUNCS:
        i=0; n=len(bc); ok=True; starts=set(); jumps=[]
        while i<n:
            op=bc[i]; starts.add(i)
            w=W.get(op)
            if w is None: ok=False; break
            if i+1+w>n: ok=False; break
            if op in (0x06,0x4C,0x5B) and w==4:
                jumps.append(struct.unpack_from("<I",bc,i+1)[0])
            if op in (0x1F,0x29,0x34):
                j=bc.find(b"\x00",i+1)
                if j<0: ok=False; break
                i=j+1
            else: i+=1+w
        if not ok or i!=n: continue
        if all(t<n and t in starts for t in jumps): total+=1
    return total

base=cf_count(BASE)
print("基线 CF: %d" % base, flush=True)
results=[]
for op in sorted(BASE):
    best=base; bestw=BASE[op]
    for w in (0,1,2,4,8,12,16,20,24,40,44):
        if w==BASE[op]: continue
        W=dict(BASE); W[op]=w
        c=cf_count(W)
        if c>best: best=c; bestw=w
    if bestw!=BASE[op]:
        results.append((op,BASE[op],bestw,best-base))
        print("  op 0x%02X: %d -> %d  (+%d CF)" % (op,BASE[op],bestw,best-base), flush=True)
print("\n可改进 opcode 数: %d" % len(results), flush=True)
json.dump([(hex(o),a,b,g) for o,a,b,g in results], io.open("work/sweep_results.json","w"), indent=1)
