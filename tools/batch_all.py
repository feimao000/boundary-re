# batch_all.py -- 统一批量匹配（自动分类 + 模板生成）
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
        if a[i] in (0x48,0x4C) and a[i+1] in (0x8D,0x8B) and (a[i+2]&0xC7)==0x05 and b[i]==a[i] and b[i+1]==a[i+1] and b[i+2]==a[i+2]:
            for k in range(3,7): a[i+k]=0; b[i+k]=0
            i+=7; continue
        i+=1
    return bytes(a)==bytes(b)

def classify(rva,sz):
    ins=list(md.disasm(rd(rva,sz),B+rva))
    txt=" | ".join(i.mnemonic+" "+i.op_str for i in ins)
    # printf: lea rdx,[rip+fmt] 且格式串含 %
    m=re.search(r"lea rdx, \[rip \+ (0x[0-9a-f]+)\]",txt)
    if m:
        for i in ins:
            if i.mnemonic=="lea" and i.op_str.startswith("rdx, [rip"):
                mm=re.search(r"rip \+ (0x[0-9a-f]+)",i.op_str)
                if mm:
                    tgt=i.address+i.size+int(mm.group(1),16)
                    raw=rd(tgt-B,128)
                    fmt=raw.decode("utf-16le","ignore").split("\x00")[0]
                    if "%" in fmt:
                        args=[]
                        for ii in ins:
                            if ii.mnemonic=="mov" and ii.op_str.startswith("r8d, dword ptr [rcx + "):
                                mm2=re.search(r"\[rcx \+ (0x[0-9a-f]+)\]",ii.op_str)
                                if mm2: args.append("*(int*)((char*)self + %s)"%mm2.group(1))
                            if ii.mnemonic=="mov" and ii.op_str.startswith("r8, qword ptr [rcx + "):
                                mm2=re.search(r"\[rcx \+ (0x[0-9a-f]+)\]",ii.op_str)
                                if mm2: args.append("*(void**)((char*)self + %s)"%mm2.group(1))
                            if ii.mnemonic=="mov" and ii.op_str.startswith("r9d, dword ptr [rcx + "):
                                mm2=re.search(r"\[rcx \+ (0x[0-9a-f]+)\]",ii.op_str)
                                if mm2: args.append("*(int*)((char*)self + %s)"%mm2.group(1))
                        return ("printf", (fmt,args))
    # nullcheck
    if "test rcx, rcx" in txt and "call qword ptr [rax +" in txt and "mov qword ptr [rdx], rax" in txt:
        m1=re.search(r"mov rcx, qword ptr \[rcx \+ (0x[0-9a-f]+)\]",txt)
        m2=re.search(r"call qword ptr \[rax \+ (0x[0-9a-f]+)\]",txt)
        if m1 and m2: return ("nullcheck",(int(m1.group(1),16),int(m2.group(1),16)))
    # virt
    if "mov rbx, rdx" in txt and "mov rax, rbx" in txt and "call qword ptr [rax +" in txt:
        m=re.search(r"call qword ptr \[rax \+ (0x[0-9a-f]+)\]",txt)
        if m: return ("virt", int(m.group(1),16))
    return None

def gen(kind, arg):
    if kind=="printf":
        fmt,args=arg
        fmt=fmt.replace("\\","\\\\").replace('"','\\"')
        a=(", "+", ".join(args)) if args else ""
        return ('extern "C" int Fmt(wchar_t* out, const wchar_t* fmt, ...);\n'
                'extern "C" void* wrapper(void* self, void* out) {\n'
                '    Fmt((wchar_t*)out, L"%s"%s);\n'
                '    return out;\n}\n') % (fmt, a)
    if kind=="nullcheck":
        member,vt=arg
        return ('typedef void (*VFn)(void* self, void* out);\n'
                'extern "C" void* wrapper(void* self, void* out) {\n'
                '    void* p = *(void**)((char*)self + %d);\n'
                '    if (p) { ((VFn)(*(void***)p)[%d / 8])(p, out); }\n'
                '    else { *(unsigned long long*)out = 0; *((unsigned long long*)out + 1) = 0; }\n'
                '    return out;\n}\n') % (member, vt)
    return ('typedef void (*VFn)(void* self, void* out);\n'
            'extern "C" void* wrapper(void* self, void* out) {\n'
            '    unsigned long long* vt = *(unsigned long long**)self;\n'
            '    VFn fn = (VFn)vt[%d / 8];\n'
            '    fn(self, out);\n'
            '    return out;\n}\n') % arg

def main():
    limit=int(sys.argv[1]) if len(sys.argv)>1 else 200
    n=0; ok=0; rows=[]
    for ln in io.open("out/functions_complete.tsv",encoding="utf-8"):
        p=ln.rstrip("\n").split("\t")
        if len(p)<2 or p[0]=="start_rva": continue
        rva=int(p[0],16); sz=int(p[1])
        if not (20<=sz<=80): continue
        c=classify(rva,sz)
        if not c: continue
        n+=1
        cb=compile_bytes(gen(c[0],c[1]))
        ob=rd(rva,sz)
        res="MATCH" if cb and mask(ob,cb) else "DIFF"
        if res=="MATCH": ok+=1
        rows.append((p[0],sz,c[0],res))
        if n>=limit: break
    print("测试 %d, MATCH %d (%.1f%%)" % (n,ok,100.0*ok/max(n,1)))
    import collections
    cc=collections.Counter(r[2] for r in rows); cm=collections.Counter(r[2] for r in rows if r[3]=="MATCH")
    for k in cc: print("  %-10s %d/%d" % (k,cm.get(k,0),cc[k]))
    io.open("out/c_match_all.tsv","w",encoding="utf-8",newline="\n").write("rva\tsize\tkind\tresult\n"+"\n".join("%s\t%d\t%s\t%s"%r for r in rows))
if __name__=="__main__": main()
