import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import struct, zlib, os, re, base64
from cryptography.hazmat.primitives.asymmetric import rsa, padding
from cryptography.hazmat.primitives import hashes
g=os.path.join(_GAME, "ProjectBoundary", "Content", "Paks")
xml=open(os.path.join(_REPO, "patches", "ours-key.xml"), encoding="utf-8-sig").read()
def xval(tag):
    m=re.search(r"<%s>([^<]+)</%s>" % (tag,tag), xml)
    return int.from_bytes(base64.b64decode(m.group(1)),'big')
n,e,d_,p,q,dp,dq,iq = (xval(t) for t in ("Modulus","Exponent","D","P","Q","DP","DQ","InverseQ"))
priv=rsa.RSAPrivateNumbers(p,q,d_,dp,dq,iq, rsa.RSAPublicNumbers(e,n)).private_key()
dst=os.path.join(g,"pakchunk99999-WindowsClient.pak")
size=os.path.getsize(dst)
# 原地破坏 (mmap-free chunked)
CH=1<<22; MAG=b'\xc1\x83\x2a\x9e'
hits=[]
f=open(dst,'r+b'); pos=0; prev=b''
while True:
    f.seek(pos); buf=f.read(CH)
    if not buf: break
    hay=prev+buf; i=0
    while True:
        i=hay.find(MAG,i)
        if i<0: break
        off=pos-len(prev)+i
        if off+68<=size: hits.append(off+4)
        i+=4
    prev=buf[-3:]; pos+=len(buf)
for h in hits:
    f.seek(h); f.write(b'\x00'*64)
# 重算表 + 重签
f.seek(0,2); size=f.tell()
nblk=(size+0xFFFF)//0x10000
tbl=bytearray()
for i in range(nblk):
    f.seek(i*0x10000); tbl+=struct.pack('<I', zlib.crc32(f.read(0x10000))&0xffffffff)
f.close()
sig=priv.sign(bytes(tbl), padding.PKCS1v15(), hashes.SHA1())
open(os.path.join(g,"pakchunk99999-WindowsClient.sig"),'wb').write(
    struct.pack('<III',0x73832DAA,1,512)+sig+struct.pack('<I',nblk)+bytes(tbl))
print("B-test: 破坏 %d 包, cnt=%d, 已重签" % (len(hits),nblk))
