#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# sign_pak.py v2 -- 为任意 pak 生成 .sig（严格密钥校验 + 原子输出 + 输入稳定性检查）
# 退出码: 0=OK 1=输入/密钥错误 2=签名过程异常
import argparse, base64, os, struct, sys, tempfile, time, zlib
from xml.etree import ElementTree as ET

MAGIC, VER, RSALEN = 0x73832DAA, 1, 512
BLOCK = 0x10000

def load_key(xml_path):
    root = ET.parse(xml_path).getroot()
    def g(tag):
        el = root.find(tag)
        if el is None or not el.text: raise ValueError("missing <%s>" % tag)
        return int.from_bytes(base64.b64decode(el.text.strip()), "big")
    n, e, d = g("Modulus"), g("Exponent"), g("D")
    p, q, dp, dq, iq = g("P"), g("Q"), g("DP"), g("DQ"), g("InverseQ")
    if n.bit_length() != 4096: raise ValueError("modulus is %d-bit, need 4096" % n.bit_length())
    if e != 65537: raise ValueError("exponent != 65537")
    if p * q != n: raise ValueError("p*q != n")
    if dp != d % (p - 1): raise ValueError("DP inconsistent")
    if dq != d % (q - 1): raise ValueError("DQ inconsistent")
    if (iq * q) % p != 1: raise ValueError("InverseQ inconsistent")
    from cryptography.hazmat.primitives.asymmetric import rsa
    return rsa.RSAPrivateNumbers(p, q, d, dp, dq, iq,
        public_numbers=rsa.RSAPublicNumbers(e, n)).private_key(), n

def stat_sig(path):
    st = os.stat(path)
    return (st.st_size, st.st_mtime_ns)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pak")
    ap.add_argument("--key", default=os.path.join(os.path.dirname(
        os.path.abspath(__file__)), "..", "keys", "ours-key.xml"))
    ap.add_argument("--out", default=None)
    a = ap.parse_args()
    if not os.path.isfile(a.pak):
        print("ERROR: pak not found: %s" % a.pak); sys.exit(1)
    try:
        priv, n = load_key(a.key)
    except Exception as ex:
        print("ERROR: key invalid: %s" % ex); sys.exit(1)
    out = a.out or os.path.splitext(a.pak)[0] + ".sig"

    before = stat_sig(a.pak)
    size = before[0]
    nblk = (size + BLOCK - 1) // BLOCK
    t0 = time.time()
    tbl = bytearray()
    with open(a.pak, "rb") as f:
        for i in range(nblk):
            f.seek(i * BLOCK)
            tbl += struct.pack("<I", zlib.crc32(f.read(BLOCK)) & 0xFFFFFFFF)
    tbl = bytes(tbl)
    if stat_sig(a.pak) != before:
        print("ERROR: pak changed while reading (size/mtime differs); aborting"); sys.exit(2)
    from cryptography.hazmat.primitives.asymmetric import padding
    from cryptography.hazmat.primitives import hashes
    sig = priv.sign(tbl, padding.PKCS1v15(), hashes.SHA1())
    if len(sig) != RSALEN:
        print("ERROR: signature length %d != %d" % (len(sig), RSALEN)); sys.exit(2)
    blob = struct.pack("<III", MAGIC, VER, RSALEN) + sig + struct.pack("<I", nblk) + tbl

    # 原子写出
    d = os.path.dirname(out) or "."
    fd, tmp = tempfile.mkstemp(prefix=".sig_tmp_", dir=d)
    try:
        with os.fdopen(fd, "wb") as f:
            f.write(blob)
        os.replace(tmp, out)
    except Exception as ex:
        try: os.unlink(tmp)
        except OSError: pass
        print("ERROR: write failed: %s" % ex); sys.exit(2)
    print("[OK] %s (%d bytes, %d blocks, %.1fs)" % (out, len(blob), nblk, time.time()-t0))

if __name__ == "__main__":
    main()
