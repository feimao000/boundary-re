import os, struct, re
from Crypto.Cipher import AES
g=r"C:\Users\33735\Desktop\边境项目\boundary-game\ProjectBoundary\Content\Paks"
KEY=bytes.fromhex("3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E")
for f in sorted(os.listdir(g)):
    if not f.endswith('.pak') or '99' in f: continue
    d=open(os.path.join(g,f),'rb')
    d.seek(0,2); size=d.tell()
    d.seek(size-204)
    footer=d.read(204)
    magic,ver,idxoff,idxsize=struct.unpack_from('<IIqq',footer,0)
    d.seek(size-205); encflag=d.read(1)[0]
    d.seek(idxoff); idx=d.read(idxsize)
    if encflag:
        idx=AES.new(KEY,AES.MODE_ECB).decrypt(idx)
    low=idx.lower()
    nu=low.count(b'.umap')
    wh=low.count(b'warehouse')
    m=re.findall(rb'[a-z0-9_/\.\-]{0,60}warehouse[a-z0-9_/\.\-]{0,60}', low, re.I)
    samp=[x.decode('ascii','replace') for x in m[:3]]
    print("%-40s umap=%-5d warehouse=%-4d %s" % (f,nu,wh,samp))
