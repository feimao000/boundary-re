import struct, zlib, shutil, os, re, base64
from cryptography.hazmat.primitives.asymmetric import rsa, padding
from cryptography.hazmat.primitives import hashes
g=r"C:\Users\33735\Desktop\边境项目\boundary-game\ProjectBoundary\Content\Paks"
xml=open(r"C:\Users\33735\Desktop\边境项目\_work\pb\ours-key.xml", encoding="utf-8-sig").read()
def xval(tag):
    m=re.search(r"<%s>([^<]+)</%s>" % (tag,tag), xml)
    return int.from_bytes(base64.b64decode(m.group(1)),'big')
n,e,d_,p,q,dp,dq,iq = (xval(t) for t in ("Modulus","Exponent","D","P","Q","DP","DQ","InverseQ"))
priv=rsa.RSAPrivateNumbers(p,q,d_,dp,dq,iq, rsa.RSAPublicNumbers(e,n)).private_key()
src=r"C:\Users\33735\Desktop\Daily\RE\work\backup_pakchunk1002\pakchunk1002-WindowsClient.pak"
dst=os.path.join(g,"pakchunk99999-WindowsClient.pak")
shutil.copyfile(src,dst)
size=os.path.getsize(dst)
f=open(dst,'rb'); nblk=(size+0xFFFF)//0x10000
tbl=bytearray()
for i in range(nblk):
    f.seek(i*0x10000); tbl+=struct.pack('<I', zlib.crc32(f.read(0x10000))&0xffffffff)
f.close()
sig=priv.sign(bytes(tbl), padding.PKCS1v15(), hashes.SHA1())
open(os.path.join(g,"pakchunk99999-WindowsClient.sig"),'wb').write(
    struct.pack('<III',0x73832DAA,1,512)+sig+struct.pack('<I',nblk)+bytes(tbl))
print("A 态恢复: 干净 99999 = %dB, sig 重签 cnt=%d" % (size,nblk))
