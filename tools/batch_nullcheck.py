# batch_nullcheck.py -- 空指针检查型虚调用 getter 批量匹配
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
def compile_bytes(txt):
    tmp=tempfile.mkdtemp(); src=os.path.join(tmp,"m.cpp"); open(src,"w",encoding="utf-8").write(txt)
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
        if a[i]==0x48 and a[i+1] in (0x8D,0x8B) and (a[i+2]&0xC7)==0x05 and b[i]==a[i] and b[i+1]==a[i+1] and b[i+2]==a[i+2]:
            for k in range(3,7): a[i+k]=0; b[i+k]=0
            i+=7; continue
        i+=1
    return bytes(a)==bytes(b)
def pattern(rva,sz):
    ins=list(md.disasm(rd(rva,sz),B+rva))
    txt=" | ".join(i.mnemonic+" "+i.op_str for i in ins)
    m1=re.search(r"mov rcx, qword ptr \[rcx \+ (0x[0-9a-f]+)\]",txt)
    m2=re.search(r"call qword ptr \[rax \+ (0x[0-9a-f]+)\]",txt)
    if not (m1 and m2): return None
    if "test rcx, rcx" not in txt: return None
    if "mov qword ptr [rdx], rax" not in txt: return None
    return (int(m1.group(1),16), int(m2.group(1),16))
def gen(member,vtoff):
    return ('typedef void (*VFn)(void* self, void* out);\n'
            'extern "C" void* wrapper(void* self, void* out) {\n'
            '    void* p = *(void**)((char*)self + %d);\n'
            '    if (p) {\n'
            '        ((VFn)(*(void***)p)[%d / 8])(p, out);\n'
            '    } else {\n'
            '        *(unsigned long long*)out = 0;\n'
            '        *((unsigned long long*)out + 1) = 0;\n'
            '    }\n'
            '    return out;\n}\n') % (member, vtoff)
def main():
    limit=int(sys.argv[1]) if len(sys.argv)>1 else 30
    n=0; ok=0; rows=[]
    for ln in io.open("out/functions_complete.tsv",encoding="utf-8"):
        p=ln.rstrip("\n").split("\t")
        if len(p)<2 or p[0]=="start_rva": continue
        rva=int(p[0],16); sz=int(p[1])
        if not (20<=sz<=80): continue
        r=pattern(rva,sz)
        if not r: continue
        n+=1
        cb=compile_bytes(gen(r[0],r[1]))
        ob=rd(rva,sz)
        res="MATCH" if cb and mask(ob,cb) else ("DIFF(%d/%s)"%(len(ob),len(cb) if cb else "?"))
        if res=="MATCH": ok+=1
        rows.append((p[0],sz,r[0],r[1],res))
        if n>=limit: break
    print("nullcheck 类测试 %d, MATCH %d" % (n,ok))
    for x in rows[:12]: print("  rva=%-10s sz=%-3d member=0x%X vt=0x%X %s" % x)
    io.open("out/c_match_nullcheck.tsv","w",encoding="utf-8",newline="\n").write("rva\tsize\tmember\tvtoff\tresult\n"+"\n".join("%s\t%d\t0x%X\t0x%X\t%s"%x for x in rows))
if __name__=="__main__": main()
