# batch_staticclass.py -- StaticClass 懒初始化模式批量匹配
import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import pefile, subprocess, tempfile, os, re, sys, io
from capstone import Cs, CS_ARCH_X86, CS_MODE_64
CL=(os.environ.get("PB_CL") or "cl.exe")
DUMPBIN=(os.environ.get("PB_DUMPBIN") or "dumpbin.exe")
EXE=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d=open(EXE,'rb').read(); pe=pefile.PE(EXE,fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase
S=[(s.Name.rstrip(b'\0').decode(),s.PointerToRawData,s.SizeOfRawData,B+s.VirtualAddress,B+s.VirtualAddress+s.SizeOfRawData) for s in pe.sections]
def rd(rva,n):
    va=B+rva
    for nm,r,s,l,h in S:
        if l<=va<h: return d[r+(va-l):r+(va-l)+n]
    return b''
md=Cs(CS_ARCH_X86,CS_MODE_64)
SRC = ('extern "C" void InitFn(void** slot, const wchar_t* name);\n'
       'extern "C" void* StaticClass() {\n'
       '    static void* s_cls = nullptr;\n'
       '    if (!s_cls) InitFn(&s_cls, L"Name");\n'
       '    return s_cls;\n}\n')
def compile_bytes():
    tmp=tempfile.mkdtemp(); src=os.path.join(tmp,"m.cpp"); open(src,"w").write(SRC)
    obj=os.path.join(tmp,"m.obj")
    r=subprocess.run([CL,"/c","/O2","/GS-","/nologo","/Fo"+obj,src],capture_output=True,text=True,encoding="utf-8",errors="ignore")
    if r.returncode!=0: return None
    r=subprocess.run([DUMPBIN,"/disasm","/nologo",obj],capture_output=True,text=True,encoding="utf-8",errors="ignore")
    out=bytearray()
    for line in r.stdout.splitlines():
        m=re.match(r"^\s+[0-9A-F]+:\s+((?:[0-9A-F]{2}\s+)+)",line)
        if m:
            for b in m.group(1).split(): out.append(int(b,16))
            continue
        m2=re.match(r"^\s+([0-9A-F]{2}(?:\s+[0-9A-F]{2})*)\s*$",line)
        if m2:
            for b in m2.group(1).split(): out.append(int(b,16))
    return bytes(out)
def mask(a,b):
    a=bytearray(a); b=bytearray(b)
    if len(a)!=len(b): return False
    i=0
    while i<len(a)-4:
        if a[i] in (0xE8,0xE9) and b[i]==a[i]:
            for k in range(1,5): a[i+k]=0; b[i+k]=0
            i+=5; continue
        if a[i] in (0x48,0x4C) and a[i+1] in (0x8D,0x8B) and (a[i+2]&0xC7)==0x05 and b[i]==a[i] and b[i+1]==a[i+1] and b[i+2]==a[i+2]:
            for k in range(3,7): a[i+k]=0; b[i+k]=0
            i+=7; continue
        i+=1
    return bytes(a)==bytes(b)
def is_shape(rva,sz):
    ins=list(md.disasm(rd(rva,sz),B+rva))
    if len(ins)<7: return False
    mn=[i.mnemonic for i in ins[:7]]
    return mn[:6]==["sub","mov","test","jne","lea","lea"] and ins[-1].mnemonic=="ret"
def main():
    limit=int(sys.argv[1]) if len(sys.argv)>1 else 100
    cb=compile_bytes()
    if cb is None: print("编译失败"); return
    n=0; ok=0; rows=[]
    for ln in io.open("out/functions_complete.tsv",encoding="utf-8"):
        p=ln.rstrip("\n").split("\t")
        if len(p)<2 or p[0]=="start_rva": continue
        rva=int(p[0],16); sz=int(p[1])
        if not (40<=sz<=60): continue
        if not is_shape(rva,sz): continue
        n+=1
        ob=rd(rva,sz)
        res="MATCH" if mask(ob,cb) else "DIFF(%d/%d)"%(len(ob),len(cb))
        if res=="MATCH": ok+=1
        rows.append((p[0],sz,res))
        if n>=limit: break
    print("StaticClass 形状测试 %d, MATCH %d (%.1f%%)" % (n,ok,100*ok/max(n,1)))
    for r in rows[:6]: print("  rva=%-10s sz=%-3d %s" % r)
    io.open("out/c_match_staticclass.tsv","w",encoding="utf-8",newline="\n").write("rva\tsize\tresult\n"+"\n".join("%s\t%d\t%s"%r for r in rows))
if __name__=="__main__": main()
