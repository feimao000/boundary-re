import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import struct, zlib, hashlib, shutil, os, base64, time
from cryptography.hazmat.primitives.asymmetric import rsa, padding
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import utils as asym_utils

g=os.path.join(_GAME, "ProjectBoundary", "Content", "Paks")
xml=open(os.path.join(_REPO, "patches", "ours-key.xml"), encoding="utf-8-sig").read()
import re
def xval(tag):
    m=re.search(r"<%s>([^<]+)</%s>" % (tag,tag), xml)
    return int.from_bytes(base64.b64decode(m.group(1)),'big')
n,e,d_,p,q,dp,dq,iq = (xval(t) for t in ("Modulus","Exponent","D","P","Q","DP","DQ","InverseQ"))
ourmod=open(os.path.join(_BRT, "ourmod.bin"),"rb").read()
assert int.from_bytes(ourmod[::-1],'big')==n, "ourmod != xml modulus"
priv=rsa.RSAPrivateNumbers(p,q,d_,dp,dq,iq, rsa.RSAPublicNumbers(e,n)).private_key()
print("[1] 私钥 OK, n bits=%d" % n.bit_length())

src=os.path.join(g,"pakchunk1002-WindowsClient.pak")
dst=os.path.join(g,"pakchunk99999-WindowsClient.pak")
t0=time.time()
shutil.copyfile(src,dst)
size=os.path.getsize(dst)
print("[2] 复制完成 %.1fGB, %.1fs" % (size/2**30, time.time()-t0))

t0=time.time()
CH=1<<22; MAG=b'\xc1\x83\x2a\x9e'
hits=[]
f=open(dst,'r+b')
pos=0; prev=b''
while True:
    f.seek(pos); buf=f.read(CH)
    if not buf: break
    hay=prev+buf
    i=0
    while True:
        i=hay.find(MAG,i)
        if i<0: break
        off=pos-len(prev)+i
        if off+68<=size: hits.append(off+4)
        i+=4
    prev=buf[-3:]
    pos+=len(buf)
for k,h in enumerate(hits):
    f.seek(h); f.write(b'\x00'*64)
f.close()
print("[3] 破坏 %d 个 UE 包, %.1fs" % (len(hits), time.time()-t0))

t0=time.time()
CH2=1<<20
crcs=bytearray()
f=open(dst,'rb')
nblk=(size+0xFFFF)//0x10000
for i in range(nblk):
    f.seek(i*0x10000)
    crcs+=struct.pack('<I', zlib.crc32(f.read(0x10000))&0xffffffff)
f.close()
tbl=bytes(crcs)
print("[4] CRC 表 %d 块 %.1fs" % (nblk, time.time()-t0))

t0=time.time()
sig=priv.sign(tbl, padding.PKCS1v15(), hashes.SHA1())
assert len(sig)==512
out=struct.pack('<III',0x73832DAA,1,512)+sig+struct.pack('<I',nblk)+tbl
sigpath=os.path.join(g,"pakchunk99999-WindowsClient.sig")
open(sigpath,'wb').write(out)
print("[5] 重签完成 %.1fs, sig=%dB (cnt=%d)" % (time.time()-t0, len(out), nblk))
print("总计 %.1fs" % (time.time()-t0))
