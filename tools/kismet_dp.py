# kismet_dp.py -- DP 解码（语义评分为目标，避免纯对齐拟合）
import json, io, struct, sys

W0={0x00:8,0x01:8,0x02:8,0x33:8,0x48:8,0x6C:8,0x1B:8,0x45:8,0x63:8,0x1C:4,0x46:4,0x68:4,
 0x4B:8,0x61:8,0x13:8,0x2E:8,0x52:8,0x54:8,0x55:8,0x20:4,0x21:8,
 0x1D:4,0x1E:4,0x22:12,0x23:12,0x2B:40,0x35:8,0x36:8,0x24:1,0x2C:1,0x38:1,
 0x06:4,0x07:4,0x4C:4,0x5B:4,0x18:4,0x09:3,0x2F:8,0x31:8,0x39:4,0x3B:4,0x3D:4,
 0x42:24,0x65:4,0x4E:8,0x69:2,0x6A:1,0x12:4,0x19:20,0x1A:4,0x48:24,
 0x04:0,0x0B:0,0x15:0,0x16:0,0x17:0,0x25:0,0x26:0,0x27:0,0x28:0,0x2A:0,0x2D:0,
 0x30:0,0x32:0,0x3A:0,0x3C:0,0x3E:0,0x40:0,0x4D:0,0x4F:0,0x50:0,0x51:0,0x53:0,
 0x5A:0,0x5E:0,0x66:0,0x67:0,0x6B:0,0x03:0,0x05:0,0x08:0,0x0A:0,0x0C:0,0x0D:0,0x0E:0,0x10:0,0x11:0,
 0x0F:24,0x14:8,0x43:8,0x44:8,0x5C:8,0x5D:8,0x5F:8,0x60:8,0x62:8,0x64:24,
 0x1F:0,0x29:0,0x34:0}
HIGH={0x01:True,0x02:True,0x0F:True,0x42:True,0x64:True,0x14:False,0x5F:False,0x00:True}
# 不确定 opcode 的备选宽度
# 按 opcode 语义约束宽度（避免 0 宽度作弊）
# 变长 opcode: Let 族 / Context / StructConst / 函数调用
VAR={0x0F:(8,40),0x14:(8,40),0x64:(8,40),0x42:(8,40),0x48:(8,40),0x5F:(8,40),0x60:(8,40),
     0x43:(8,40),0x44:(8,40),0x5C:(8,40),0x5D:(8,40),0x62:(8,40),
     0x19:(4,40),0x12:(4,40),0x1A:(4,40),0x2F:(8,40),0x31:(8,40),0x65:(4,40),
     0x1B:(8,40),0x45:(8,40),0x63:(8,40),0x4B:(8,40),0x61:(8,40),
     0x1C:(4,40),0x46:(4,40),0x68:(4,40),
     # 带子表达式的操作码（变长）
     0x52:(4,40),0x54:(4,40),0x55:(4,40),0x2E:(4,40),0x13:(4,40),
     0x20:(4,40),0x33:(4,40),0x2F:(4,40),0x31:(4,40),0x65:(4,40),
     0x4C:(4,40),0x5B:(4,40),
     0x21:(4,40),0x22:(4,40),0x23:(4,40),0x2B:(4,40),
     0x39:(0,40),0x3B:(0,40),0x3D:(0,40),0x3F:(0,40),
     0x69:(1,40),0x6B:(1,40),0x1E:(4,40),0x38:(1,40),
     0x39:(1,40),0x3B:(1,40),0x3D:(1,40),0x3F:(1,40)}
ALT={}
for _op,_w in W0.items():
    if _op in VAR:
        lo,hi=VAR[_op]
        ALT[_op]=list(range(lo,hi+1))   # 全整数宽度
    else:
        ALT[_op]=[_w]

def transitions(bc, i, names):
    """返回 [(next_i, score, info)]"""
    n=len(bc)
    if i>=n: return []
    op=bc[i]
    if op==0x53 and i+1!=len(bc): return []   # EndOfScript 只能在末尾
    if op==0x04 and i+1>=len(bc)-2: pass      # Return 允许在尾部附近
    if op not in W0:
        import os
        if os.environ.get("RESYNC")=="1":
            return [(i+1, -8, None, 0)]
        return []
    # 字符串常量: 零终止，单独处理
    if op in (0x1F, 0x29, 0x34):
        j=bc.find(b"\x00", i+1)
        if j<0: return []
        return [(j+1, 1, (op,j), j-i)]
    widths = ALT.get(op, [W0[op]])
    res=[]
    for w in widths:
        if i+1+w>n: continue
        score=0; info=None
        if op in (0x00,0x01,0x02) and w>=8:
            lo,hi=struct.unpack_from("<2i",bc,i+1)
            idx=hi if HIGH.get(op,True) else lo
            if 0<=idx<len(names):
                nm=names[idx]
                score += 5 if "/" not in nm else 2
            else:
                score -= 4
            info=(op,idx)
        elif op in (0x1B,0x45,0x63) and w>=8:
            x,y=struct.unpack_from("<2i",bc,i+1)
            if 0<=x<len(names):
                nm=names[x]
                score += 5 if "/" not in nm else 1
            else:
                score -= 4
            info=(op,x)
        elif op in (0x0F,0x42,0x64,0x48) and w>=8:
            lo,hi=struct.unpack_from("<2i",bc,i+1)
            idx=hi if HIGH.get(op,True) else lo
            if 0<=idx<len(names):
                nm=names[idx]
                score += 6 if "/" not in nm else 2
            else:
                score -= 4
            info=(op,idx)
        elif op in (0x1C,0x46,0x68) and w>=4:
            v=struct.unpack_from("<i",bc,i+1)[0]
            # 正=export 索引, 负=import 索引, 都是合法引用; 0 是空
            if v!=0 and -1000000<v<1000000: score+=2
            else: score-=4
            info=(op,v)
        res.append((i+1+w, score, info, w))
    return res

def dp_decode(bc, names):
    n=len(bc)
    NEG=-10**9
    # 组合目标: 语义分*1000 + 指令数
    best=[NEG]*(n+1); best[0]=0
    prev=[None]*(n+1)
    for i in range(n):
        if best[i]==NEG: continue
        for nxt,sc,info,w in transitions(bc,i,names):
            if nxt>n: continue
            v=best[i]+sc*1000+1
            if v>best[nxt]:
                best[nxt]=v; prev[nxt]=(i,info,w)
    if best[n]==NEG: return None,0
    # 回溯并验证跳转
    path=[]; cur=n
    while cur>0:
        p=prev[cur]
        if p is None: return None,0
        pi,info,w=p
        path.append((pi,info,w)); cur=pi
    path.reverse()
    # 跳转验证
    starts={p[0] for p in path}
    for pi,info,w in path:
        if info and info[0] in (0x06,0x4C,0x5B):
            tgt=info[1]
            if not (0<=tgt<n and tgt in starts): return None,0
    return path,best[n]//1000

def main():
    d=json.load(io.open("out/kismet_corpus.json",encoding="utf-8"))
    total=0; ok=0; score_sum=0; name_ok=0; name_tot=0
    for a,p in d.items():
        names=p["names"]
        for f in p["funcs"]:
            total+=1; bc=bytes.fromhex(f["bc"])
            path,sc=dp_decode(bc,names)
            if path is None: continue
            ok+=1; score_sum+=sc
            for pi,info,w in path:
                if info and info[0] in (0x00,0x01,0x02,0x0F,0x42,0x64,0x48):
                    name_tot+=1
                    idx=info[1]
                    if 0<=idx<len(names) and "/" not in names[idx]: name_ok+=1
    print("DP 解码: %d/%d (%.1f%%)" % (ok,total,100*ok/total))
    print("平均语义分: %.1f" % (score_sum/max(ok,1)))
    print("属性名有效率: %d/%d (%.1f%%)" % (name_ok,name_tot,100*name_ok/max(name_tot,1)))
if __name__=="__main__": main()


def decode_with_shift(bc, names, shifts=(1,2,3,4,5,6,7,8)):
    """先直接解码; 失败则尝试去掉前 N 字节 (启发式修复, 未经源头验证)"""
    path, sc = dp_decode(bc, names)
    if path is not None: return path, sc, 0, bc
    for cand in shifts:
        if len(bc)>cand:
            p2, s2 = dp_decode(bc[cand:], names)
            if p2 is not None: return p2, s2, cand, bc[cand:]
    return None, 0, 0, bc
