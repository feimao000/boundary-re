import hashlib, glob, os
pb = r"C:\Users\33735\Desktop\边境项目\_work\pb"
paks = r"C:\Users\33735\Desktop\边境项目\boundary-game\ProjectBoundary\Content\Paks"
our = open(r"C:\BRT\ourmod.bin",'rb').read()
print("ourmod.bin: %d 字节, 前16=%s" % (len(our), our[:16].hex(' ')))
N = int.from_bytes(our[::-1],'big')   # 反转→大端
print("N bit 长度:", N.bit_length())
e = 65537
ok_cnt = 0
for sig_path in sorted(glob.glob(pb+r"\*.sig")):
    name=os.path.basename(sig_path)
    s=open(sig_path,'rb').read()
    if len(s) < 528: print("  %-32s 太小" % name); continue
    sigint=int.from_bytes(s[12:524],'big')
    m=pow(sigint,e,N)
    b=m.to_bytes(512,'big')
    tail=b[-20:]
    exp=hashlib.sha1(s[528:]).hexdigest()
    good = b[0:2]==b'\x00\x01' and tail.hex()==exp
    ok_cnt += good
    print("  %-32s len=%-7d PKCS1=%-5s 摘要匹配=%-5s 尾部=%s" % (
        name, len(s), b[0:2]==b'\x00\x01', tail.hex()==exp, tail.hex()[:16]))
print("\n有效重签 sig: %d / %d" % (ok_cnt, len(glob.glob(pb+r'\*.sig'))))
