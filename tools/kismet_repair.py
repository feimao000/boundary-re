# kismet_repair.py -- 带回溯修复的 Kismet 解码器
# 用 0x03/0x05/0x0A(VM退出) + 跳转边界 作为错位信号，回溯尝试其它宽度
import json, io, struct, sys

BASE={0x00:8,0x01:8,0x02:8,0x33:8,0x48:8,0x6C:8,0x1B:8,0x45:8,0x63:8,0x1C:4,0x46:4,0x68:4,
 0x4B:8,0x61:8,0x13:8,0x2E:8,0x52:8,0x54:8,0x55:8,0x20:8,0x21:8,
 0x1D:4,0x1E:4,0x22:12,0x23:12,0x2B:40,0x35:8,0x36:8,0x24:1,0x2C:1,0x38:1,
 0x06:4,0x07:4,0x4C:4,0x5B:4,0x18:4,0x09:3,0x2F:12,0x31:8,0x39:4,0x3B:4,0x3D:4,
 0x42:8,0x65:4,0x4E:4,0x69:2,0x6A:1,0x12:4,0x19:4,0x1A:4,
 0x04:0,0x0B:0,0x15:0,0x16:0,0x17:0,0x25:0,0x26:0,0x27:0,0x28:0,0x2A:0,0x2D:0,
 0x30:0,0x32:0,0x3A:0,0x3C:0,0x3E:0,0x40:0,0x4D:0,0x4F:0,0x50:0,0x51:0,0x53:0,
 0x5A:0,0x5E:0,0x66:0,0x67:0,0x6B:0,
 0x0F:8,0x14:8,0x43:8,0x44:8,0x5C:8,0x5D:8,0x5F:8,0x60:8,0x62:8,0x64:8,
 0x1F:0,0x29:0,0x34:0}
EXIT_OPS={0x03,0x05,0x0A}

def decode(bc, W, allow_repair=True, depth=0):
    """返回 (ok, trace) ; 回溯修复有限深度"""
    i=0; n=len(bc); trace=[]; starts=set(); jumps=[]
    while i<n:
        op=bc[i]; starts.add(i)
        if op not in W: return False, trace
        w=W[op]
        if i+1+w>n: return False, trace
        if op in EXIT_OPS and i+1+w<n:   # 中间出现 VM 退出 -> 错位
            return False, trace
        if op in (0x06,0x4C,0x5B) and w==4:
            jumps.append(struct.unpack_from("<I",bc,i+1)[0])
        trace.append((i,op,w))
        if op in (0x1F,0x29,0x34):
            j=bc.find(b"\x00",i+1)
            if j<0: return False, trace
            i=j+1
        else: i+=1+w
    if i!=n: return False, trace
    for t in jumps:
        if t>=n or t not in starts: return False, trace
    return True, trace

def try_repair(bc, W, max_tries=200):
    """尝试修改疑似 opcode 的宽度使解码成功"""
    ok,trace=decode(bc,W)
    if ok: return True, W, None
    if not trace: return False, W, None
    # 回溯到最后一个成功指令之前, 尝试其它宽度
    cands=[0,4,8,12,16]
    tried=0
    for back in range(1,min(len(trace),6)+1):
        off,op,w=trace[-back]
        for nw in cands:
            if nw==w: continue
            W2=dict(W); W2[op]=nw
            ok2,tr2=decode(bc,W2)
            tried+=1
            if ok2: return True, W2, (op,w,nw)
            if tried>=max_tries: break
        if tried>=max_tries: break
    return False, W, None

def main():
    d=json.load(io.open("out/kismet_corpus.json",encoding="utf-8"))
    total=0; ok0=0; okr=0; repairs=[]
    for a,p in d.items():
        for f in p["funcs"]:
            total+=1; bc=bytes.fromhex(f["bc"])
            ok,trace=decode(bc,BASE)
            if ok: ok0+=1; continue
            o2,W2,rep=try_repair(bc,BASE)
            if o2:
                okr+=1
                if rep and len(repairs)<20: repairs.append((f["name"],rep))
    print("原始 clean: %d/%d" % (ok0,total))
    print("修复后 clean: %d/%d (+%d)" % (ok0+okr,total,okr))
    for r in repairs: print("  修复: %-30s op=0x%02X %d->%d" % (r[0][:30],r[1][0],r[1][1],r[1][2]))
if __name__=="__main__": main()
