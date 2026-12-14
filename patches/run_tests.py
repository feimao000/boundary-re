#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# run_tests.py -- 工具链回归测试矩阵（生成 tests/RESULTS.md）
import hashlib, os, shutil, struct, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
PY = sys.executable
SIGN = os.path.join(ROOT, "tools", "sign_pak.py")
VERIFY = os.path.join(ROOT, "tools", "verify_sig.py")
PATCH = os.path.join(ROOT, "exe", "apply_patch.py")
KEY = os.path.join(ROOT, "keys", "ours-key.xml")
PRISTINE = os.path.join(ROOT, "exe", "exe-pristine.bak")

rows = []
def run(args):
    r = subprocess.run([PY] + args, capture_output=True, text=True)
    return r.returncode, (r.stdout or "") + (r.stderr or "")

def case(name, cond, detail=""):
    rows.append((name, "PASS" if cond else "FAIL", detail))
    print("[%s] %s %s" % ("PASS" if cond else "FAIL", name, detail))

tmp = tempfile.mkdtemp(prefix="bnd_tests_")
try:
    # ---- A. 边界尺寸：签名->校验 全链 ----
    for size in (0, 1, 0xFFFF, 0x10000, 0x10001, 0x20000 + 123):
        p = os.path.join(tmp, "pk_%d.pak" % size)
        with open(p, "wb") as f:
            f.write(os.urandom(size))
        rc1, o1 = run([SIGN, p, "--key", KEY])
        rc2, o2 = run([VERIFY, p, os.path.splitext(p)[0] + ".sig", "--key", KEY])
        case("sign+verify size=%d" % size, rc1 == 0 and rc2 == 0,
             "sign_rc=%d verify_rc=%d" % (rc1, rc2))

    # ---- B. 畸形 sig（对同一 pak） ----
    base = os.path.join(tmp, "mut.pak")
    with open(base, "wb") as f: f.write(os.urandom(0x10000 + 7))
    rc, _ = run([SIGN, base, "--key", KEY]); assert rc == 0
    sig0 = open(os.path.splitext(base)[0] + ".sig", "rb").read()

    def mutate(name, data):
        sp = os.path.join(tmp, "mut_%s.sig" % name)
        open(sp, "wb").write(data)
        rc, out = run([VERIFY, base, sp, "--key", KEY])
        crashed = "Traceback" in out
        case("reject %s" % name, rc == 1 and not crashed, "rc=%d crash=%s" % (rc, crashed))

    mutate("truncated", sig0[:-10])
    mutate("bad_magic", b"\x00\x00\x00\x00" + sig0[4:])
    mutate("bad_version", sig0[:4] + struct.pack("<I", 2) + sig0[8:])
    mutate("bad_siglen", sig0[:8] + struct.pack("<I", 511) + sig0[12:])
    mutate("bad_crcCount", sig0[:0x20C] + struct.pack("<I", 9999) + sig0[0x210:])
    mutate("empty", b"")

    # ---- C. CRC 不匹配（pak 被改但 sig 未重签） ----
    base2 = os.path.join(tmp, "crc.pak")
    with open(base2, "wb") as f: f.write(os.urandom(0x20000))
    rc, _ = run([SIGN, base2, "--key", KEY]); assert rc == 0
    with open(base2, "r+b") as f:
        f.seek(123); b = f.read(1); f.seek(123); f.write(bytes([b[0] ^ 0xFF]))
    rc, out = run([VERIFY, base2, os.path.splitext(base2)[0] + ".sig", "--key", KEY])
    case("reject pak-modified-after-sign", rc == 1 and "mismatched blocks" in out, "rc=%d" % rc)

    # ---- D. apply_patch 防误用：对已打补丁的 exe 再打一次应失败 ----
    if os.path.isfile(PRISTINE):
        p1 = os.path.join(tmp, "patched1.exe")
        rc1, o1 = run([PATCH, PRISTINE, p1])
        rc2, o2 = run([PATCH, p1, os.path.join(tmp, "patched2.exe")])
        case("apply_patch idempotence-guard",
             rc1 == 0 and rc2 != 0 and ("不匹配" in o2 or "mismatch" in o2.lower()),
             "first=%d second=%d" % (rc1, rc2))
        # 补丁输出哈希应等于已验证的 final10
        h = hashlib.sha256(open(p1, "rb").read()).hexdigest().upper()
        case("apply_patch equals final10",
             h == "021CF462D980659F7A50C9E2DE7F01BE012571FE198671C9B5EEBFD13B5219EA",
             h[:16] + "...")
    else:
        case("apply_patch checks", False, "pristine exe missing in package")
finally:
    shutil.rmtree(tmp, ignore_errors=True)

# ---- 结果落盘 ----
passes = sum(1 for r in rows if r[1] == "PASS")
with open(os.path.join(HERE, "RESULTS.md"), "w", encoding="utf-8", newline="\n") as f:
    f.write("# 回归测试结果 (%s)\n\n" % time.strftime("%Y-%m-%d %H:%M:%S"))
    f.write("- python %s\n" % sys.version.split()[0])
    try:
        import cryptography
        f.write("- cryptography %s\n" % cryptography.__version__)
    except Exception:
        pass
    f.write("- 总用例: %d, 通过: %d, 失败: %d\n\n" % (len(rows), passes, len(rows) - passes))
    f.write("| 用例 | 结果 | 详情 |\n|---|---|---|\n")
    for n, s, d in rows:
        f.write("| %s | %s | %s |\n" % (n, s, d))
print("\n%d/%d PASS -> tests/RESULTS.md" % (passes, len(rows)))
sys.exit(0 if passes == len(rows) else 1)
