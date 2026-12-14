#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# verify_deploy.py -- 五层部署验收。任何 SKIP 都会使结论变为 INCOMPLETE，绝不汇总成 OK。
# 层: package-structure / pak-integrity / signature-math / patched-exe-identity / runtime-load
# 退出码: 0=PASS 1=FAIL 2=INCOMPLETE
import argparse, glob, os, struct, sys

PATCHES = [
    (0x2F55C38, b"\xB1"),
    (0x2F5758E, bytes.fromhex("e9a300000090")),
    (0x2F575A1, bytes.fromhex("e99000000090")),
    (0x2F5A03C, b"\x01"),
    (0x2F576AB, b"\xB0\x01"),
]

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin-dir", default=None)
    ap.add_argument("--paks-dir", required=True)
    ap.add_argument("--deep-pak", default=None, help="pak filename for full integrity+signature check")
    ap.add_argument("--key", default=os.path.join(os.path.dirname(
        os.path.abspath(__file__)), "..", "keys", "ours-key.xml"))
    ap.add_argument("--lock-probe", action="store_true")
    ap.add_argument("--expect-held", default=None, help="pak filename expected to be handle-held")
    a = ap.parse_args()
    R = []
    def add(layer, st, msg=""): R.append((layer, st, msg))

    # 1) package-structure: every pak has a sig with valid header &&长度自洽
    paks = sorted(glob.glob(os.path.join(a.paks_dir, "*.pak")))
    if not paks:
        add("package-structure", "FAIL", "no .pak found in %s" % a.paks_dir)
    for pak in paks:
        name = os.path.basename(pak)
        sig = os.path.splitext(pak)[0] + ".sig"
        if not os.path.isfile(sig):
            add("package-structure", "FAIL", "%s: sig missing" % name); continue
        b = open(sig, "rb").read(0x210)
        if len(b) < 0x210:
            add("package-structure", "FAIL", "%s: sig too short" % name); continue
        magic, ver, ln = struct.unpack_from("<III", b, 0)
        cnt = struct.unpack_from("<I", b, 0x20C)[0]
        ok = magic == 0x73832DAA and ver == 1 and ln == 512 and \
             os.path.getsize(sig) == 528 + 4 * cnt
        add("package-structure", "OK" if ok else "FAIL", name)

    # 2) pak-integrity: 只对 --deep-pak 深查; 否则 SKIP(明确标注)
    if a.deep_pak:
        import subprocess
        vsig = os.path.join(os.path.dirname(os.path.abspath(__file__)), "verify_sig.py")
        pak = os.path.join(a.paks_dir, a.deep_pak)
        sig = os.path.splitext(pak)[0] + ".sig"
        rc = subprocess.call([sys.executable, vsig, pak, sig, "--key", a.key])
        add("pak-integrity", "OK" if rc == 0 else "FAIL", "verify_sig rc=%d" % rc)
        add("signature-math", "OK" if rc == 0 else "FAIL", "covered by verify_sig")
    else:
        add("pak-integrity", "SKIP", "pass --deep-pak <name> for full CRC check")
        add("signature-math", "SKIP", "pass --deep-pak <name> for RSA math check")

    # 3) patched-exe-identity
    if a.bin_dir:
        exe = os.path.join(a.bin_dir, "ProjectBoundarySteam-Win64-Shipping.exe")
        if not os.path.isfile(exe):
            add("patched-exe-identity", "FAIL", "exe missing: %s" % exe)
        else:
            try:
                import pefile
                pe = pefile.PE(exe, fast_load=True)
                d = open(exe, "rb").read()
                def r2o(rva):
                    for s in pe.sections:
                        lo = s.VirtualAddress
                        hi = lo + max(s.Misc_VirtualSize, s.SizeOfRawData)
                        if lo <= rva < hi:
                            return s.PointerToRawData + (rva - lo)
                    raise ValueError("rva")
                bad = [rva for rva, want in PATCHES
                       if d[r2o(rva):r2o(rva)+len(want)] != want]
                add("patched-exe-identity", "OK" if not bad else "FAIL",
                    "all 5 patch sites" if not bad else "mismatch at %s" % [hex(x) for x in bad])
            except ImportError:
                add("patched-exe-identity", "SKIP", "pefile missing (pip install pefile)")
    else:
        add("patched-exe-identity", "SKIP", "pass --bin-dir to check the exe")

    # 4) runtime-load: write-lock probe
    if a.lock_probe:
        held = []
        for pak in paks:
            name = os.path.basename(pak)
            try:
                f = open(pak, "r+b"); f.close()
            except PermissionError:
                held.append(name)
            except OSError:
                pass
        if a.expect_held:
            ok = a.expect_held in held
            add("runtime-load", "OK" if ok else "FAIL",
                "expect %s held; held=%d" % (a.expect_held, len(held)))
        else:
            add("runtime-load", "SKIP", "pass --expect-held <pak> to assert a handle; held now=%d" % len(held))
    else:
        add("runtime-load", "SKIP", "pass --lock-probe (game must be running)")

    # verdict
    print("%-22s %-5s %s" % ("LAYER", "STATE", "DETAIL"))
    for lay, st, msg in R:
        print("%-22s %-5s %s" % (lay, st, msg))
    fails = [r for r in R if r[1] == "FAIL"]
    skips = [r for r in R if r[1] == "SKIP"]
    if fails:
        print("\nVERDICT: FAIL (%d)" % len(fails)); sys.exit(1)
    if skips:
        print("\nVERDICT: INCOMPLETE (%d skipped)" % len(skips)); sys.exit(2)
    print("\nVERDICT: PASS"); sys.exit(0)

if __name__ == "__main__":
    main()
