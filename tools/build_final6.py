import struct
SRC=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
OUT=r"out\patched_final6.exe"
d=bytearray(open(SRC,'rb').read())
off=0x2F55236   # file offset of RVA 0x2F55C36 (jle)
old=bytes(d[off:off+6])
assert old==bytes.fromhex("0f8eb6000000"), old.hex()
d[off:off+6]=bytes.fromhex("0f8eb1000000")   # jle -> 0x2F55CED
open(OUT,'wb').write(d)
t = 0x2F55C36+6+struct.unpack_from('<i',d,off+2)[0]
print("new jle target: 0x%X (期望 0x2F55CED)" % t)
assert t==0x2F55CED
a=open(SRC,'rb').read(); b=open(OUT,'rb').read()
print("diff bytes:", sum(1 for i in range(len(a)) if a[i]!=b[i]))
