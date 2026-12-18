# batch_match.py -- 批量匹配隐藏返回指针 thunk
import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import pefile, subprocess, tempfile, os, re, sys, struct, io
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

CL = (os.environ.get("PB_CL") or "cl.exe")
DUMPBIN = (os.environ.get("PB_DUMPBIN") or "dumpbin.exe")
EXE = r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d = open(EXE,'rb').read(); pe = pefile.PE(EXE, fast_load=True); B = pe.OPTIONAL_HEADER.ImageBase
S=[(s.Name.rstrip(b'\0').decode(),s.PointerToRawData,s.SizeOfRawData,B+s.VirtualAddress,B+s.VirtualAddress+s.SizeOfRawData) for s in pe.sections]
def rd(rva,n):
    va=B+rva
    for nm,r,s,l,h in S:
        if l<=va<h: return d[r+(va-l):r+(va-l)+n]
    return b''
md=Cs(CS_ARCH_X86,CS_MODE_64)

def compile_bytes(src_text):
    tmp=tempfile.mkdtemp()
    src=os.path.join(tmp,"m.cpp"); open(src,"w").write(src_text)
    obj=os.path.join(tmp,"m.obj")
    r=subprocess.run([CL,"/c","/O2","/GS-","/nologo","/Fo"+obj,src],capture_output=True,text=True)
    if r.returncode!=0: return None
    r=subprocess.run([DUMPBIN,"/disasm","/nologo",obj],capture_output=True,text=True)
    data=bytearray()
    for line in r.stdout.splitlines():
        m=re.match(r"^\s+[0-9A-F]+:\s+((?:[0-9A-F]{2}\s+)+)",line)
        if m:
            for b in m.group(1).split(): data.append(int(b,16))
            continue
        m2=re.match(r"^\s+([0-9A-F]{2}(?:\s+[0-9A-F]{2})*)\s*$",line)
        if m2:
            for b in m2.group(1).split(): data.append(int(b,16))
    return bytes(data)

def mask(a,b):
    a=bytearray(a); b=bytearray(b)
    if len(a)!=len(b): return False
    i=0
    while i<len(a)-4:
        if a[i] in (0xE8,0xE9) and b[i]==a[i]:
            for k in range(1,5): a[i+k]=0; b[i+k]=0
            i+=5
        else: i+=1
    return bytes(a)==bytes(b)

def classify(rva,sz):
    b=rd(rva,sz); ins=list(md.disasm(b,B+rva))
    txt=" | ".join(i.mnemonic+" "+i.op_str for i in ins)
    if "mov rbx, rdx" not in txt or "mov rax, rbx" not in txt: return None
    # 虚调用: call qword ptr [rax + X]
    m=re.search(r"call qword ptr \[rax \+ (0x[0-9a-f]+)\]",txt)
    if m: return ("virt", int(m.group(1),16))
    # 直接调用: call 0x...
    m=re.search(r"lea rcx, \[rip \+ (0x[0-9a-f]+)\]",txt)
    if m: return ("static", 0)
    m=re.search(r"call (0x[0-9a-f]+)",txt)
    if m: return ("direct", 0)
    return None

def gen_src(kind, off):
    if kind=="virt":
        return ('typedef void (*VFn)(void* self, void* out);\n'
                'extern "C" void* wrapper(void* self, void* out) {\n'
                '    unsigned long long* vt = *(unsigned long long**)self;\n'
                '    VFn fn = (VFn)vt[%d / 8];\n'
                '    fn(self, out);\n'
                '    return out;\n}\n') % off
    if kind=="static":
        return ('extern char g_data[];\n'
                'extern "C" void Impl(void* a0, void* out);\n'
                'extern "C" void* wrapper(void* out) {\n'
                '    Impl(g_data, out);\n'
                '    return out;\n}\n')
    return ('extern "C" void Impl(void* self, void* out);\n'
            'extern "C" void* wrapper(void* self, void* out) {\n'
            '    Impl(self, out);\n'
            '    return out;\n}\n')

def main():
    limit=int(sys.argv[1]) if len(sys.argv)>1 else 30
    out=[]
    n=0; ok=0
    for ln in io.open("out/functions_complete.tsv",encoding="utf-8"):
        p=ln.rstrip("\n").split("\t")
        if len(p)<2 or p[0]=="start_rva": continue
        rva=int(p[0],16); sz=int(p[1])
        if not (20<=sz<=60): continue
        c=classify(rva,sz)
        if not c: continue
        only=sys.argv[2] if len(sys.argv)>2 else None
        if only and c[0]!=only: continue
        n+=1
        ob=rd(rva,sz)
        cb=compile_bytes(gen_src(c[0],c[1]))
        if cb is None: out.append((p[0],sz,c[0],"COMPILE_FAIL")); continue
        res="MATCH" if mask(ob,cb) else "DIFF(%d/%d)"%(len(ob),len(cb))
        if res=="MATCH": ok+=1
        out.append((p[0],sz,c[0],res))
        if n>=limit: break
    print("测试 %d, MATCH %d" % (n,ok))
    for o in out[:20]: print("  rva=%-10s size=%-3d %-7s %s" % o)
    io.open("out/c_match_batch.tsv","w",encoding="utf-8",newline="\n").write("rva\tsize\tkind\tresult\n"+"\n".join("%s\t%d\t%s\t%s"%o for o in out))

if __name__=="__main__": main()
