import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import struct
p=os.path.join(_RE, "work", "crash", "UE4Minidump.dmp")
d=open(p,'rb').read()
assert d[:4]==b'MDMP'
nstreams=struct.unpack_from('<I',d,8)[0]
dirrva=struct.unpack_from('<I',d,12)[0]
streams={}
for i in range(nstreams):
    t,sz,rva=struct.unpack_from('<III',d,dirrva+i*12)
    streams.setdefault(t,(sz,rva))
sz,rva=streams[6]              # ExceptionStream: ThreadId(4)+align(4)+ExceptionRecord(152)+ThreadCtx(8)
code,flags=struct.unpack_from('<II',d,rva+8)
excaddr=struct.unpack_from('<Q',d,rva+24)[0]
nparams=struct.unpack_from('<I',d,rva+32)[0]
info0=struct.unpack_from('<Q',d,rva+40)[0]
info1=struct.unpack_from('<Q',d,rva+48)[0]
ctxsz,ctxrva=struct.unpack_from('<II',d,rva+8+152)
rax,rcx,rdx,rbx,rsp,rbp,rsi,rdi=struct.unpack_from('<8Q',d,ctxrva+0x78)
rip=struct.unpack_from('<Q',d,ctxrva+0xF8)[0]
print("Code=0x%08X Addr=0x%X  info0=%d info1=0x%X" % (code,excaddr,info0,info1))
print("RIP=0x%X RAX=0x%X RCX=0x%X RDX=0x%X RBX=0x%X" % (rip,rax,rcx,rdx,rbx))
sz,rva=streams[4]
n=struct.unpack_from('<I',d,rva)[0]
exebase=None
for i in range(n):
    o=rva+4+i*108
    base,size=struct.unpack_from('<QI',d,o)
    name_rva=struct.unpack_from('<I',d,o+20)[0]
    ln=struct.unpack_from('<I',d,name_rva)[0]
    name=d[name_rva+4:name_rva+4+ln].decode('utf-16le',errors='replace')
    if 'Shipping' in name:
        print("EXE base=0x%X size=0x%X" % (base,size))
        exebase=base
if exebase:
    for nm,v in (("RIP",rip),("RAX",rax),("RCX",rcx),("RBX",rbx)):
        print("  %s -> exe+0x%X" % (nm, v-exebase))
