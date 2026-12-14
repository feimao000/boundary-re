import os, struct
from Crypto.Cipher import AES
g=r"C:\Users\33735\Desktop\边境项目\boundary-game\ProjectBoundary\Content\Paks"
KEY=bytes.fromhex("3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E")
for f in sorted(os.listdir(g)):
    if not f.endswith('.pak'): continue
    d=open(os.path.join(g,f),'rb')
    d.seek(0,2); size=d.tell()
    d.seek(size-204)
    footer=d.read(204)
    magic,ver,idxoff,idxsize=struct.unpack_from('<IIqq',footer,0)
    d.seek(size-205); encflag=d.read(1)[0]
    d.seek(idxoff); idx=d.read(idxsize)
    if encflag:
        idx=AES.new(KEY,AES.MODE_ECB).decrypt(idx)
    slen=struct.unpack_from('<I',idx,0)[0]
    mp=idx[4:4+slen].decode('utf-8','replace').rstrip('\x00')
    cnt=struct.unpack_from('<I',idx,4+slen)[0]
    hit=b'Warehouse' in idx
    print("%-42s size=%-12d enc=%d entries=%-6d Warehouse=%s" % (f,size,encflag,cnt,hit))
