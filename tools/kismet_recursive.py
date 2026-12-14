# kismet_recursive.py -- 递归下降 Kismet 解码器（正确架构）
import json, io, struct, sys

# 简单定长
FIXED={0x00:8,0x01:8,0x02:8,0x33:8,0x48:8,0x6C:8,
 0x13:8,0x2E:8,0x52:8,0x54:8,0x55:8,0x20:8,0x21:8,
 0x1D:4,0x1E:4,0x22:12,0x23:12,0x2B:40,0x35:8,0x36:8,0x24:1,0x2C:1,0x38:1,
 0x06:4,0x4C:4,0x5B:4,0x18:4,0x09:3,0x31:8,0x39:4,0x3B:4,0x3D:4,
 0x65:4,0x69:2,0x6A:1,
 0x04:0,0x0B:0,0x15:0,0x16:0,0x17:0,0x25:0,0x26:0,0x27:0,0x28:0,0x2A:0,0x2D:0,
 0x30:0,0x32:0,0x3A:0,0x3C:0,0x3E:0,0x40:0,0x4D:0,0x4F:0,0x50:0,0x51:0,0x53:0,
 0x5A:0,0x5E:0,0x66:0,0x67:0,0x6B:0,0x03:0,0x05:0,0x08:0,0x0A:0,0x0C:0,0x0D:0,0x0E:0,0x10:0,0x11:0,
 0x1F:0,0x29:0,0x34:0}
# 函数调用: FName 8
VFUNC={0x1B,0x45,0x63,0x4B,0x61}
# Final 函数: 包索引 4
FFUNC={0x1C,0x46,0x68}
# 属性 + N 个子表达式
import os
_L=int(os.environ.get("LETN","1"))
_PW=int(os.environ.get("PROPW","8"))
_T=int(os.environ.get("CTXTAIL","9"))
LETOPS={0x0F:_L,0x14:_L,0x64:_L,0x42:_L,0x5F:_L,0x5C:1,0x5D:1,0x43:1,0x44:1,0x60:1,0x62:1}
# Context: 4 字节偏移 + 子表达式 + 8 字节属性 + 1 字节
CTX={0x19,0x12,0x1A}
# 一元: 1 个子表达式
UNARY={0x18,0x07,0x4E,0x4F,0x51,0x67,0x6B,0x2F}

def parse(bc, i, names, depth=0, out=None):
    if out is None: out=[]
    if depth>60: return None
    n=len(bc)
    if i>=n: return None
    op=bc[i]
    if op in FIXED:
        w=FIXED[op]
        if i+1+w>n: return None
        arg=None
        if op in (0x00,0x01,0x02,0x33,0x48,0x6C,0x21):
            lo,hi=struct.unpack_from("<2i",bc,i+1)
            arg={"flags":lo,"name":names[hi] if 0<=hi<len(names) else None}
        elif op in (0x06,0x4C,0x5B,0x18) and w==4:
            arg={"target":struct.unpack_from("<I",bc,i+1)[0]}
        elif op==0x1D and w==4: arg={"value":struct.unpack_from("<i",bc,i+1)[0]}
        out.append({"off":i,"op":op,"arg":arg})
        nxt=i+1+w
        if op in (0x1F,0x29,0x34):
            j=bc.find(b"\x00",nxt)
            return (j+1) if j>=0 else None
        return nxt
    if op in VFUNC:
        if i+9>n: return None
        x,y=struct.unpack_from("<2i",bc,i+1)
        out.append({"off":i,"op":op,"arg":{"name":names[x] if 0<=x<len(names) else None}})
        i+=9
        # 参数直到 0x16
        while i<n and bc[i]!=0x16:
            r=parse(bc,i,names,depth+1,out)
            if r is None: return None
            i=r
        if i<n and bc[i]==0x16:
            out.append({"off":i,"op":0x16,"arg":None}); i+=1
        return i
    if op in FFUNC:
        if i+5>n: return None
        out.append({"off":i,"op":op,"arg":{"pkg":struct.unpack_from("<i",bc,i+1)[0]}})
        i+=5
        while i<n and bc[i]!=0x16:
            r=parse(bc,i,names,depth+1,out)
            if r is None: return None
            i=r
        if i<n and bc[i]==0x16:
            out.append({"off":i,"op":0x16,"arg":None}); i+=1
        return i
    if op in LETOPS:
        if i+1+_PW>n: return None
        lo,hi=struct.unpack_from("<2i",bc,i+1)
        out.append({"off":i,"op":op,"arg":{"flags":lo,"name":names[hi] if 0<=hi<len(names) else None}})
        i+=1+_PW
        for _ in range(LETOPS[op]):
            r=parse(bc,i,names,depth+1,out)
            if r is None: return None
            i=r
        return i
    if op in CTX:
        out.append({"off":i,"op":op,"arg":None})
        i+=1
        _ORDER=int(os.environ.get("CTXORD","0"))
        if _ORDER==0:
            # [4][expr][9]
            if i+4>n: return None
            i+=4
            r=parse(bc,i,names,depth+1,out)
            if r is None: return None
            i=r
            if i+_T>n: return None
            i+=_T
        else:
            # [expr][4][9]
            r=parse(bc,i,names,depth+1,out)
            if r is None: return None
            i=r
            if i+4+_T>n: return None
            i+=4+_T
        return i
    if op in UNARY:
        w=FIXED.get(op,0)
        if i+1+w>n: return None
        out.append({"off":i,"op":op,"arg":None})
        i+=1+w
        r=parse(bc,i,names,depth+1,out)
        if r is None: return None
        return r
    return None

def decode(bc, names):
    out=[]
    i=0
    n=len(bc)
    while i<n:
        r=parse(bc,i,names,0,out)
        if r is None or r<=i: return None
        i=r
    return out if i==n else None

def main():
    d=json.load(io.open("out/kismet_corpus.json",encoding="utf-8"))
    files=0; ok=0; good=0; tot=0
    for a,p in d.items():
        names=p["names"]; L=len(names)
        for f in p["funcs"]:
            files+=1; bc=bytes.fromhex(f["bc"])
            r=decode(bc,names)
            if r is None: continue
            ok+=1
            for x in r:
                if x["op"] in (0x00,0x01,0x02) and x["arg"] and x["arg"].get("name"):
                    tot+=1
                    if "/" not in x["arg"]["name"]: good+=1
    print("递归解码: %d/%d (%.1f%%)" % (ok,files,100*ok/files))
    print("属性名有效率: %d/%d" % (good,tot))
if __name__=="__main__": main()
