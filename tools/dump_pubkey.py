import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import pefile, struct
EXE=os.path.join(_RE, "_handoff", "06-exe", "ProjectBoundarySteam-Win64-Shipping.exe")
d=open(EXE,'rb').read(); pe=pefile.PE(EXE,fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase
S=[(s.Name.rstrip(b'\0').decode(),s.PointerToRawData,s.SizeOfRawData,B+s.VirtualAddress,B+s.VirtualAddress+s.SizeOfRawData) for s in pe.sections]
def off(rva):
    for nm,r,s,l,h in S:
        if l<=B+rva<h: return r+(B+rva-l),nm
    return None,None
o,nm=off(0x49B9480)
print("公钥 RVA 0x49B9480 -> %s file 0x%X" % (nm,o))
print("\n--- 前 64 字节 ---")
print(d[o:o+64].hex(' '))
print("\n--- 末 64 字节（模数高位在尾部？）---")
print(d[o+448:o+512].hex(' '))
print("\n--- 公钥前后各 64 字节（看是否有 BIGNUM 头/指针表）---")
print("前:", d[o-64:o].hex(' '))
print("后:", d[o+512:o+576].hex(' '))
print("\n--- 前后按 u64 解读 ---")
for k in range(-64,576,8):
    v=struct.unpack_from('<Q',d,o+k)[0]
    tag=''
    if k==0: tag=' <- 公钥起点'
    if 0<=k<512: tag=''
    elif -64<=k<0 or 512<=k<576: tag='(邻接)'
    print("  +0x%+04X: 0x%016X %s" % (k,v,tag))
