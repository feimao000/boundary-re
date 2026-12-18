import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import sys, bisect
sys.path.insert(0, os.path.join(_RE, "out"))
import k2disasm as K
IDX={0x20,0x68,0x1c,0x63,0x2e,0x13,0x46}
def analyze(sc):
    """Parse serialized script; return statements + memory-offset mapping.
    Rule (empirical, verified): in-memory Script = loaded via FStructScriptLoader::LoadStructWithScript:
      FFieldPath operand -> 8-byte pointer; 4-byte package-index operands
      (0x20 ObjectConst, 0x68 CallMath, 0x1C FinalFunction, 0x63 CallMulticastDelegate,
       0x2E DynamicCast, 0x13 MetaCast) -> 8-byte pointer; FName operand -> 12 bytes.
    BytecodeBufferSize == transformed length."""
    fps=[]; infp=[False]; fnpos=[]; idxpos=[]; stmts=[]
    of=K.read_fieldpath
    def fw(r):
        s=r.pos; infp[0]=True; res=of(r); infp[0]=False; fps.append((s,r.pos)); return res
    K.read_fieldpath=fw
    ofn=K.Reader.fname
    def FN(self):
        if not infp[0]: fnpos.append(self.pos)
        return ofn(self)
    K.Reader.fname=FN
    oe=K.Dis.expr
    def EX(self, depth=0):
        if self.r.d[self.r.pos] in IDX: idxpos.append(self.r.pos)
        return oe(self, depth)
    K.Dis.expr=EX
    d=K.Dis(sc)
    try:
        while d.r.pos<d.r.limit:
            p0=d.r.pos; s=d.expr(0); stmts.append((p0,s))
    finally:
        K.read_fieldpath=of; K.Reader.fname=ofn; K.Dis.expr=oe
    # end-type deltas attach at fieldpath end e and apply for e<=x; start-type attach at token start p and apply for p<x
    ends=sorted([(e,-(e-s-8)) for s,e in fps])
    starts=sorted([(p,4) for p in idxpos]+[(p,4) for p in fnpos])
    epos=[p for p,v in ends]; epref=[0]
    for p,v in ends: epref.append(epref[-1]+v)
    spos=[p for p,v in starts]; spref=[0]
    for p,v in starts: spref.append(spref[-1]+v)
    def tomem(x): return x+epref[bisect.bisect_right(epos,x)]+spref[bisect.bisect_left(spos,x)]
    memstmts=[(tomem(p0), s) for p0,s in stmts]
    return memstmts, tomem, len(sc)+epref[-1]+spref[-1]
if __name__=="__main__":
    uexp=open(K.UEXP,"rb").read(); d=uexp[13482-K.BASE:13482-K.BASE+4634]; sc=d[1511:1511+3111]
    ms, tomem, total=analyze(sc)
    print("total mem",total,"statements",len(ms))
    print([m for m,_ in ms[:12]])
    es=[1789,1708,1606,1541,1453,1401,1296,1217,1788,1854,2392,2477,2482,2487,1012]
    jset=set(m for m,_ in ms)
    print("entries",sum(1 for e in es if e in jset),"/15")
    print("first mem stmts:",ms[:3])
