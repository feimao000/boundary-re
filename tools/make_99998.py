import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import struct, zlib, shutil, os, re, base64, time
from cryptography.hazmat.primitives.asymmetric import rsa, padding
from cryptography.hazmat.primitives import hashes
g=os.path.join(_GAME, "ProjectBoundary", "Content", "Paks")
xml=open(os.path.join(_REPO, "patches", "ours-key.xml"), encoding="utf-8-sig").read()
def xval(tag):
    m=re.search(r"<%s>([^<]+)</%s>" % (tag,tag), xml)
    return int.from_bytes(base64.b64decode(m.group(1)),'big')
n,e,d_,p,q,dp,dq,iq = (xval(t) for t in ("Modulus","Exponent","D","P","Q","DP","DQ","InverseQ"))
priv=rsa.RSAPrivateNumbers(p,q,d_,dp,dq,iq, rsa.RSAPublicNumbers(e,n)).private_key()
# 暂移 99999，建 99998
os.rename(os.path.join(g,"pakchunk99999-WindowsClient.pak"), os.path.join(_RE, "work", "pakchunk99999-WindowsClient.pak.keep"))
os.rename(os.path.join(g,"pakchunk99999-WindowsClient.sig"), os.path.join(_RE, "work", "pakchunk99999-WindowsClient.sig.keep"))
src=os.path.join(g,"pakchunk2optional-WindowsClient.pak")
dst=os.path.join(g,"pakchunk99998-WindowsClient.pak")
shutil.copyfile(src,dst)
size=os.path.getsize(dst)
f=open(dst,'rb'); nblk=(size+0xFFFF)//0x10000
tbl=bytearray()
for i in range(nblk):
    f.seek(i*0x10000); tbl+=struct.pack('<I', zlib.crc32(f.read(0x10000))&0xffffffff)
f.close()
sig=priv.sign(bytes(tbl), padding.PKCS1v15(), hashes.SHA1())
open(os.path.join(g,"pakchunk99998-WindowsClient.sig"),'wb').write(
    struct.pack('<III',0x73832DAA,1,512)+sig+struct.pack('<I',nblk)+bytes(tbl))
print("pakchunk99998: %dB, cnt=%d" % (size,nblk))
