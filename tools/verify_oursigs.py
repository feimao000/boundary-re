import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import hashlib, glob, os
pb = os.path.join(_RE, "work", "pb")
paks = os.path.join(_GAME, "ProjectBoundary", "Content", "Paks")
our = open(os.path.join(_BRT, "ourmod.bin"),'rb').read()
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
