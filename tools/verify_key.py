import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import hashlib
EXE=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d=open(EXE,'rb').read()
KEYOFF=0x49B8A80
raw=d[KEYOFF:KEYOFF+512]
N_be=int.from_bytes(raw[::-1],'big')     # 反转后当大端
N_le=int.from_bytes(raw,'big')
print("exe 内 512 字节前16:", raw[:16].hex(' '))

g=os.path.join(_RE, "_handoff") # 占位
paks=os.path.join(_GAME, "ProjectBoundary", "Content", "Paks")
sig=open(paks+r"\pakchunk5-WindowsClient.sig",'rb').read()
s=int.from_bytes(sig[12:524],'big')
def pkcs1_ok(m, n):
    b=m.to_bytes(n.bit_length()//8,'big')
    return b[0:2]==b'\x00\x01' and b'\x00' in b[2:], b
for name,N in (('反转(小端存储→大端N)',N_be),('不反转',N_le)):
    m=pow(s,65537,N)
    ok,b=pkcs1_ok(m,N)
    tail=b[-20:].hex()
    exp=hashlib.sha1(sig[528:]).hexdigest()
    print("\n%s:" % name)
    print("  解密块前 8 字节: %s" % b[:8].hex(' ') if len(b)>8 else '')
    print("  PKCS#1 v1.5 结构: %s" % ok)
    print("  尾部20字节 == SHA1(CRC表): %s" % (tail==exp))
