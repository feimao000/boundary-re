#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# verify_sig.py -- 签名/一致性校验（分层状态，绝不把 SKIP 汇总成 OK）
# 层级: structure / pak-integrity / signature-math
# 退出码: 0=全部 OK   1=存在 FAIL   2=存在 SKIP 且无 FAIL(不完整)
import argparse, base64, hashlib, os, re, struct, sys, zlib

MAGIC = 0x73832DAA
BLOCK = 0x10000
DIGESTINFO_SHA1 = bytes.fromhex("3021300906052b0e03021a05000414")

def load_pub(xml_path):
    xml = open(xml_path, encoding="utf-8-sig").read()
    def x(tag):
        m = re.search(r"<%s>([^<]+)</%s>" % (tag, tag), xml)
        if not m: raise ValueError("missing <%s>" % tag)
        return int.from_bytes(base64.b64decode(m.group(1)), "big")
    return x("Modulus"), x("Exponent")

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pak"); ap.add_argument("sig")
    ap.add_argument("--key", default=os.path.join(os.path.dirname(
        os.path.abspath(__file__)), "..", "keys", "ours-key.xml"))
    a = ap.parse_args()
    results = []
    def add(layer, ok, msg=""):
        results.append((layer, "OK" if ok else "FAIL", msg))
        return ok

    # --- structure ---
    if not os.path.isfile(a.pak) or not os.path.isfile(a.sig):
        add("structure", False, "pak or sig missing"); return report(results)
    s = open(a.sig, "rb").read()
    if len(s) < 12:
        add("structure", False, "sig shorter than header (%d)" % len(s)); return report(results)
    magic, ver, siglen = struct.unpack_from("<III", s, 0)
    ok = add("structure", magic == MAGIC and ver == 1 and siglen == 512,
             "magic=0x%X ver=%d sigLen=%d" % (magic, ver, siglen))
    if not ok: return report(results)
    if len(s) < 0x210:
        add("structure", False, "sig shorter than crcCount field"); return report(results)
    cnt = struct.unpack_from("<I", s, 0x20C)[0]
    ok &= add("structure", len(s) == 528 + 4 * cnt,
              "crcCount=%d len=%d expect=%d" % (cnt, len(s), 528 + 4 * cnt))
    if not ok: return report(results)

    # --- pak-integrity (streaming) ---
    size = os.path.getsize(a.pak)
    expect_cnt = (size + BLOCK - 1) // BLOCK
    add("pak-integrity", cnt == expect_cnt,
        "crcCount=%d vs blocks(ceil)=%d" % (cnt, expect_cnt))
    mismatch = 0
    with open(a.pak, "rb") as f:
        for i in range(cnt):
            f.seek(i * BLOCK)
            c = zlib.crc32(f.read(BLOCK)) & 0xFFFFFFFF
            if struct.unpack_from("<I", s, 0x210 + 4 * i)[0] != c:
                mismatch += 1
                if mismatch > 5: break
    add("pak-integrity", mismatch == 0, "mismatched blocks=%d" % mismatch)

    # --- signature-math ---
    try:
        N, e = load_pub(a.key)
    except Exception as ex:
        results.append(("signature-math", "SKIP", "key unreadable: %s" % ex)); return report(results)
    si = int.from_bytes(s[12:524], "big")
    m = pow(si, e, N)
    blk = m.to_bytes(512, "big")
    pad_ok = blk[0:2] == b"\x00\x01" and b"\x00" in blk[2:]
    body = blk.split(b"\x00", 2)[-1] if pad_ok else b""
    struct_ok = pad_ok and body[:len(DIGESTINFO_SHA1)] == DIGESTINFO_SHA1
    add("signature-math", struct_ok, "PKCS#1 v1.5 + SHA-1 DigestInfo structure")
    tail_ok = blk[-20:] == hashlib.sha1(s[0x210:]).digest()
    add("signature-math", tail_ok, "recovered tail-20 == SHA1(crc table)")
    return report(results)

def report(results):
    print("%-16s %-5s %s" % ("LAYER", "STATE", "DETAIL"))
    for lay, st, msg in results:
        print("%-16s %-5s %s" % (lay, st, msg))
    fails = [r for r in results if r[1] == "FAIL"]
    skips = [r for r in results if r[1] == "SKIP"]
    if fails: print("\nVERDICT: FAIL (%d)" % len(fails)); sys.exit(1)
    if skips: print("\nVERDICT: INCOMPLETE (%d skipped)" % len(skips)); sys.exit(2)
    print("\nVERDICT: PASS"); sys.exit(0)

if __name__ == "__main__":
    main()
