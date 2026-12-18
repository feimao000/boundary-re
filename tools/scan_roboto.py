import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import os, struct
from Crypto.Cipher import AES
g=os.path.join(_GAME, "ProjectBoundary", "Content", "Paks")
KEY=bytes.fromhex("3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E")
for f in sorted(os.listdir(g)):
    if not f.endswith('.pak'): continue
    fp=os.path.join(g,f); d=open(fp,'rb')
    d.seek(0,2); size=d.tell()
    d.seek(size-204)
    magic,ver,idxoff,idxsize=struct.unpack_from('<IIqq',d.read(204),0)
    d.seek(size-205); encflag=d.read(1)[0]
    span=min(0x100000, size-idxoff) & ~0xF
    d.seek(idxoff); idx=d.read(span)
    if encflag:
        idx=AES.new(KEY,AES.MODE_ECB).decrypt(idx)
    low=idx.lower()
    rb=low.count(b'roboto')
    print("%-42s roboto=%d" % (f,rb))
