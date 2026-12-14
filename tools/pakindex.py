# pakindex.py -- 通用 V11 pak 索引解析（mount/cnt/seed/flags + 哈希表 + 完整目录索引）
import struct, os
from Crypto.Cipher import AES
KEY=bytes.fromhex("3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E")

class Pak:
    def __init__(self, path):
        self.path=path
        self.f=open(path,'rb')
        self.f.seek(0,2); self.size=self.f.tell()
        self.f.seek(self.size-204)
        b=self.f.read(204)
        self.magic,self.ver,self.idxoff,self.idxsize=struct.unpack_from("<IIqq",b,0)
        self.f.seek(self.size-205); self.enc=self.f.read(1)[0]
    def _dec(self,n):
        d=self.f.read(n)
        if self.enc: d=AES.new(KEY,AES.MODE_ECB).decrypt(d)
        return d
    def parse(self):
        self.f.seek(self.idxoff); prim=self._dec(self.idxsize)
        o=0
        n=struct.unpack_from("<I",prim,0)[0]; o=4
        self.mount=prim[o:o+n-1].decode('latin1'); o+=n
        self.cnt,self.seed=struct.unpack_from("<II",prim,o); o+=8
        self.has_path,self.has_dir=struct.unpack_from("<II",prim,o); o+=8
        self.pairs=[]
        if self.has_path:
            a,b=struct.unpack_from("<qq",prim,o); o+=16; self.pairs.append((a,b))
        if self.has_dir:
            a,b=struct.unpack_from("<qq",prim,o); o+=16; self.pairs.append((a,b))
        self.entries_off=o+0x44   # 编码条目表起点 = 头部结束 + 0x44（实测校准）
        # 哈希表
        self.hash_off=self.idxoff+self.idxsize
        self.hash_size=self.pairs[-1][1] if self.pairs else 0
        # 目录索引 = 剩余
        self.dir_off=self.hash_off+self.hash_size
        self.dir_size=self.size-205-self.dir_off
        self.f.seek(self.dir_off); self.dir=self._dec(self.dir_size & ~0xF)
        return self
    def encoded_entries(self):
        """编码条目表: 主索引尾部 0x8A 起, 每条 12B [offset][size][flags]"""
        self.f.seek(self.idxoff); prim=self._dec(self.idxsize)
        out=[]
        o=self.entries_off   # 动态: 随 mount point 长度变化
        while o+12<=len(prim):
            off,sz,fl=struct.unpack_from("<III",prim,o)
            out.append((off,sz,fl))
            o+=12
        return out
    def entries(self):
        """返回 [(path, offset, size, flags)]"""
        enc=self.encoded_entries()
        blob=self.dir; o=4
        nd=struct.unpack_from("<I",blob,0)[0]
        out=[]
        for i in range(nd):
            n=struct.unpack_from("<i",blob,o)[0]; o+=4
            dname=blob[o:o+n-1].decode('latin1'); o+=n
            nf=struct.unpack_from("<i",blob,o)[0]; o+=4
            for k in range(nf):
                n2=struct.unpack_from("<i",blob,o)[0]; o+=4
                fname=blob[o:o+n2-1].decode('latin1'); o+=n2
                val=struct.unpack_from("<I",blob,o)[0]; o+=4
                ei=val//12
                if 0<=ei<len(enc):
                    off,sz,fl=enc[ei]
                    out.append((dname+fname, off, sz, fl))
                else:
                    out.append((dname+fname, None, None, None))
        return out
