# func_filter.py -- 筛选"完整函数"（.pdata 段内无外部直接跳转）
import pefile, sys, struct, io
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

EXE=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d=open(EXE,'rb').read(); pe=pefile.PE(EXE,fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase
S=[(s.Name.rstrip(b'\0').decode(),s.PointerToRawData,s.SizeOfRawData,B+s.VirtualAddress,B+s.VirtualAddress+s.SizeOfRawData) for s in pe.sections]
def rd(rva,n):
    va=B+rva
    for nm,r,s,l,h in S:
        if l<=va<h: return d[r+(va-l):r+(va-l)+n]
    return b''
md=Cs(CS_ARCH_X86,CS_MODE_64)

def check(rva, sz):
    b=rd(rva,sz)
    if not b or len(b)<2: return None
    end=rva+sz
    has_ret=False
    for ins in md.disasm(b, rva):
        # 直接跳转/调用目标超出段 -> 片段
        if ins.mnemonic in ("jmp","call") and ins.op_str.startswith("0x"):
            try: tgt=int(ins.op_str,16)
            except: continue
            if not (rva<=tgt<end) and ins.mnemonic=="jmp" and not ins.op_str.startswith("qword"):
                return None
        if ins.mnemonic=="ret": has_ret=True
    return True if has_ret else None

if __name__=="__main__":
    limit=int(sys.argv[1]) if len(sys.argv)>1 else 0
    out=io.open(r"out\functions_complete.tsv","w",encoding="utf-8",newline="\n")
    out.write("start_rva\tsize\n")
    n=0; ok=0
    for ln in io.open("out/functions_pdata.tsv",encoding="utf-8"):
        p=ln.rstrip("\n").split("\t")
        if len(p)<3 or p[0]=="start_rva": continue
        try: rva=int(p[0],16); sz=int(p[2])
        except: continue
        n+=1
        if check(rva,sz):
            out.write("%s\t%d\n" % (p[0],sz)); ok+=1
        if limit and n>=limit: break
    out.close()
    print("检查 %d, 完整 %d (%.1f%%)" % (n,ok,ok*100/max(n,1)))
