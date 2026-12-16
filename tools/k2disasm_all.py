# -*- coding: utf-8 -*-
"""Disassemble ALL UFunction exports of PBGameState_BP."""
import struct, sys
import k2disasm as K

OUT = K.OUT
UEXP = K.UEXP
BASE = K.BASE


def skip_field(r):
    ti = r.i32(); tnum = r.i32()
    tn = K.NAMES[ti] if 0 <= ti < len(K.NAMES) else "?%d" % ti
    r.i32(); r.i32()  # name
    r.i32()  # flags
    r.i32()  # arraydim
    r.i32()  # elemsize
    r.i32()  # pflags
    r.u16()  # repindex
    r.i32()  # unknown 4 bytes (see notes)
    r.i32(); r.i32()  # repnotify fname
    r.u8()  # bpc

    if tn == "BoolProperty":
        r.pos += 6
    elif tn in ("ArrayProperty", "SetProperty", "EnumProperty"):
        single_field(r)
    elif tn == "MapProperty":
        single_field(r); single_field(r)
    elif tn in ("StructProperty", "ObjectProperty", "ObjectPtrProperty", "WeakObjectProperty",
                "SoftObjectProperty", "ByteProperty", "DelegateProperty",
                "MulticastInlineDelegateProperty", "MulticastDelegateProperty", "InterfaceProperty"):
        r.i32()
    elif tn in ("ClassProperty", "SoftClassProperty"):
        r.i32(); r.i32()
    elif tn == "FieldPathProperty":
        r.i32(); r.i32()
    return tn


def single_field(r):
    ti = r.i32(); tnum = r.i32()
    if ti == 0:
        return
    # already consumed the type FName; rewind is annoying -> inline skip w/ type given
    # emulate skip_field after type fname consumed
    tn = K.NAMES[ti]
    r.i32(); r.i32()  # name
    r.i32(); r.i32(); r.i32(); r.i32()
    r.u16(); r.i32()
    r.i32(); r.i32()
    r.u8()
    if tn == "BoolProperty":
        r.pos += 6
    elif tn in ("ArrayProperty", "SetProperty", "EnumProperty"):
        single_field(r)
    elif tn == "MapProperty":
        single_field(r); single_field(r)
    elif tn in ("StructProperty", "ObjectProperty", "ObjectPtrProperty", "WeakObjectProperty",
                "SoftObjectProperty", "ByteProperty", "DelegateProperty",
                "MulticastInlineDelegateProperty", "MulticastDelegateProperty", "InterfaceProperty"):
        r.i32()
    elif tn in ("ClassProperty", "SoftClassProperty"):
        r.i32(); r.i32()
    elif tn == "FieldPathProperty":
        r.i32(); r.i32()


def script_of(export_index):
    name, off, size = K.EXPORTS[export_index]
    uexp = open(UEXP, "rb").read()
    d = uexp[off - BASE:off - BASE + size]
    r = K.Reader(d)
    r.pos = 12
    superstruct = r.i32()
    cn = r.i32(); r.pos += 4 * cn
    pn = r.i32()
    for _ in range(pn):
        single_field(r)
    buf = r.i32(); ss = r.i32()
    sc = r.d[r.pos:r.pos + ss]
    assert len(sc) == ss, (name, r.pos, ss, size)
    return sc, (buf, ss, len(d) - (r.pos + ss))


def main():
    uexp = open(UEXP, "rb").read()
    outdir = OUT + r"\disasm"
    import os
    os.makedirs(outdir, exist_ok=True)
    summary = []
    for idx, (nm, off, size) in enumerate(K.EXPORTS):
        try:
            sc, meta = script_of(idx)
            dis = K.Dis(sc)
            while dis.r.pos < dis.r.limit:
                s = dis.expr(0)
                dis.lines.append("[%04d] %s" % (dis.r.pos, s))
            ok = "OK pos=%d/%d" % (dis.r.pos, dis.r.limit)
        except Exception as e:
            ok = "FAIL %s at %d" % (e, dis.r.pos if 'dis' in dir() else -1)
            dis = None
        if dis is not None:
            fn = outdir + "\\%02d_%s.dis.txt" % (idx + 1, nm.replace("/", "_").replace(" ", "_")[:60])
            open(fn, "w", encoding="utf-8").write("\n".join(dis.lines))
        summary.append("%2d %-42s size=%-5d script=%-5d %s" % (idx + 1, nm, size, meta[1] if dis else -1, ok))
    open(OUT + r"\PBGameState_BP.all.dis.summary.txt", "w", encoding="utf-8").write("\n".join(summary))
    print("\n".join(summary))


if __name__ == "__main__":
    main()
