# -*- coding: utf-8 -*-
import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
"""UE4.27 Kismet bytecode disassembler for Boundary (unversioned cook).

Port of CUE4Parse's Kismet expression reader (EExprToken.cs / KismetExpression.cs / FKismetArchive.cs).
Inputs: PBGameState_BP uasset (names), .uexp, exportsizes list.
"""
import struct, sys, io

OUT = os.path.join(_RE, "out")
UASSET = OUT + r"\PBGameState_BP_v518.uasset"
UEXP = OUT + r"\bp_extract\ProjectBoundary\Content\Online\GameState\PBGameState_BP.uexp"
SIZES = OUT + r"\PBGameState_BP.v518.exportsizes.txt"
BASE = 13435


def load_names():
    b = open(UASSET, "rb").read()
    pos = 193
    names = []
    for i in range(202):
        ln = struct.unpack_from("<i", b, pos)[0]; pos += 4
        names.append(b[pos:pos + ln - 1].decode("utf-8", "replace")); pos += ln + 4
    return names


NAMES = load_names()

# exports in export-table order (dump6 iteration order == 1-based export index)
EXPORTS = []
for ln in open(SIZES, encoding="utf-8"):
    ln = ln.strip()
    if not ln: continue
    nm, off, sz = ln.split(" | ")
    EXPORTS.append((nm, int(off), int(sz)))

# imports: 93 * 7 int32 at 6383
_b = open(UASSET, "rb").read()
IMPORTS = []
for i in range(93):
    v = struct.unpack_from("<7i", _b, 6383 + i * 28)
    IMPORTS.append(NAMES[v[5]])


def pi_str(v):
    if v == 0: return "null"
    if v > 0:
        if v - 1 < len(EXPORTS): return EXPORTS[v - 1][0]
        return "?export#%d" % v
    j = -v - 1
    if j < len(IMPORTS): return IMPORTS[j]
    return "?import#%d" % j


def fname_str(idx, num):
    if idx < 0 or idx >= len(NAMES): return "?name#%d" % idx
    s = NAMES[idx]
    if num: s += "_%d" % num
    return s


class Reader:
    def __init__(self, data):
        self.d = data
        self.pos = 0
        self.limit = len(data)

    def need(self, n):
        if self.pos + n > self.limit:
            raise ValueError("out of data at %d (+%d)" % (self.pos, n))

    def u8(self):
        self.need(1); v = self.d[self.pos]; self.pos += 1; return v

    def u16(self):
        self.need(2); v = struct.unpack_from("<H", self.d, self.pos)[0]; self.pos += 2; return v

    def u32(self):
        self.need(4); v = struct.unpack_from("<I", self.d, self.pos)[0]; self.pos += 4; return v

    def i32(self):
        self.need(4); v = struct.unpack_from("<i", self.d, self.pos)[0]; self.pos += 4; return v

    def f32(self):
        self.need(4); v = struct.unpack_from("<f", self.d, self.pos)[0]; self.pos += 4; return v

    def i64(self):
        self.need(8); v = struct.unpack_from("<q", self.d, self.pos)[0]; self.pos += 8; return v

    def fname(self):
        idx = self.i32(); num = self.i32()
        return fname_str(idx, num)

    def fname_raw(self):
        idx = self.i32(); num = self.i32()
        return (idx, num)


def read_fieldpath(r):
    """FKismetPropertyPointer for UE4.25+ == FFieldPath(Path concat ResolvedOwner)."""
    n = r.i32()
    parts = []
    for _ in range(n):
        parts.append(r.fname())
    owner = r.i32()  # ResolvedOwner FPackageIndex
    if n == 0:
        return "<nopath owner=%s>" % pi_str(owner)
    return ".".join(parts) + (" [owner=%s]" % pi_str(owner) if owner else "")


class Dis:
    def __init__(self, data):
        self.r = Reader(data)
        self.lines = []

    def emit(self, depth, s):
        self.lines.append("  " * depth + s)

    def params(self, depth):
        """Read expressions until EX_EndFunctionParms; returns list of strings."""
        out = []
        while True:
            self.r.need(1)
            tok = self.r.d[self.r.pos]
            if tok == 0x16:  # EndFunctionParms
                self.r.u8()
                break
            out.append(self.expr(depth))
        return out

    def expr(self, depth=0):
        r = self.r
        start = r.pos
        t = r.u8()
        if t == 0x00: return read_fieldpath(r) + "  /*EX_LocalVariable*/"
        if t == 0x01: return read_fieldpath(r) + "  /*EX_InstanceVariable*/"
        if t == 0x02: return read_fieldpath(r) + "  /*EX_DefaultVariable*/"
        if t == 0x04: return "return"
        if t == 0x06:
            off = r.u32(); return "jump -> %d" % off
        if t == 0x07:
            off = r.u32(); cond = self.expr(depth); return "ifnot (%s) goto %d" % (cond, off)
        if t == 0x09:  # EX_Assert: ushort LineNumber, bool DebugMode, expr
            line = r.u16(); dbg = r.u8()
            e = self.expr(depth)
            return "assert [line %d dbg %d] %s" % (line, dbg, e)
        if t == 0x0B: return "nothing"
        if t == 0x0C: return "nothing(%d)" % r.i32()
        if t == 0x0F:  # EX_Let
            prop = read_fieldpath(r)
            v = self.expr(depth); a = self.expr(depth)
            return "let %s  %s := %s" % (prop, v, a)
        if t == 0x11:  # EX_BitFieldConst
            prop = read_fieldpath(r); e = self.expr(depth)
            return "bitfieldconst " + prop + " " + e
        if t == 0x12:  # ClassContext == Context
            return self._ctx(t, depth)
        if t == 0x13:  # MetaCast
            c = r.i64(); e = self.expr(depth)
            return "metacast<%s>(%s)" % (pi_str(c), e)
        if t == 0x14:  # LetBool
            v = self.expr(depth); a = self.expr(depth)
            return "letbool %s := %s" % (v, a)
        if t == 0x15: return "endparmvalue"
        if t == 0x16: return "endfunctionparms"
        if t == 0x17: return "self"
        if t == 0x18:  # EX_Skip
            off = r.u32(); e = self.expr(depth)
            return "skip %d → %s" % (off, e)
        if t in (0x19, 0x1A):
            return self._ctx(t, depth)
        if t == 0x1B:  # VirtualFunction
            nm = r.fname(); ps = self.params(depth)
            return "%s(%s)" % (nm, ", ".join(ps))
        if t == 0x1C:  # FinalFunction
            f = r.i64(); ps = self.params(depth)
            return "final %s(%s)" % (pi_str(f), ", ".join(ps))
        if t == 0x1D: return "int %d" % r.i32()
        if t == 0x1E: return "float %g" % r.f32()
        if t == 0x1F:
            end = r.d.find(b"\0", r.pos); s = r.d[r.pos:end].decode("ascii", "replace"); r.pos = end + 1
            return 'str "%s"' % s
        if t == 0x20: return "obj(" + pi_str(r.i64()) + ")"
        if t == 0x21:
            nm=r.fname(); r.pos+=4; return "name(" + nm + ")"
        if t == 0x22:
            r.pos += 12; return "rot(...)"
        if t == 0x23:
            r.pos += 12; return "vec(...)"
        if t == 0x24: return "byte %d" % r.u8()
        if t == 0x25: return "0"
        if t == 0x26: return "1"
        if t == 0x27: return "true"
        if t == 0x28: return "false"
        if t == 0x29:  # TextConst
            return self._textconst(r)
        if t == 0x2A: return "noobject"
        if t == 0x2B: r.pos += 40; return "transform(...)"
        if t == 0x2C: return "int8 %d" % r.u8()
        if t == 0x2D: return "nointerface"
        if t == 0x2E:  # DynamicCast
            c = r.i64(); e = self.expr(depth); return "dyncast<%s>(%s)" % (pi_str(c), e)
        if t == 0x2F:  # StructConst
            return self._structconst(r, depth)
        if t == 0x30: return "endstructconst"
        if t == 0x31:  # SetArray
            return self._setarray(r, depth)
        if t == 0x32: return "endarray"
        if t == 0x33:  # PropertyConst
            p = read_fieldpath(r); return "propconst " + p
        if t == 0x34:
            # unicode string: utf16 nul (double?) terminated
            pos = r.pos; 
            while True:
                if r.d[pos] == 0 and r.d[pos + 1] == 0: break
                pos += 2
            s = r.d[r.pos:pos].decode("utf-16-le", "replace"); r.pos = pos + 2
            return 'ustr "%s"' % s
        if t == 0x35: return "int64 %d" % r.i64()
        if t == 0x36: return "uint64 %d" % r.i64()
        if t == 0x37: r.pos += 8; return "double"
        if t == 0x38:  # EX_Cast
            ct = r.u8(); e = self.expr(depth); return "cast<%02x>(%s)" % (ct, e)
        if t == 0x42:  # StructMemberContext
            p = read_fieldpath(r); e = self.expr(depth)
            return "%s.%s" % (e, p)
        if t == 0x43:  # LetMulticastDelegate
            v = self.expr(depth); a = self.expr(depth); return "letmulticast %s := %s" % (v, a)
        if t == 0x44:  # LetDelegate
            v = self.expr(depth); a = self.expr(depth); return "letdelegate %s := %s" % (v, a)
        if t == 0x45:  # LocalVirtualFunction
            nm = r.fname(); ps = self.params(depth)
            return "%s(%s)" % (nm, ", ".join(ps))
        if t == 0x46:  # LocalFinalFunction
            f = r.i64(); ps = self.params(depth)
            return "local final %s(%s)" % (pi_str(f), ", ".join(ps))
        if t == 0x48: return read_fieldpath(r) + " /*EX_LocalOutVariable*/"
        if t == 0x4B:  # InstanceDelegate
            return "instancedelegate " + r.fname()
        if t == 0x4C: return "pushexec %d" % r.u32()
        if t == 0x4D: return "popexec"
        if t == 0x4E:
            e = self.expr(depth); return "computedjump %s" % e
        if t == 0x4F:
            e = self.expr(depth); return "popexecifnot %s" % e
        if t == 0x51:  # InterfaceContext
            e = self.expr(depth); return "interfacecontext %s" % e
        if t == 0x53: return "ENDOFSCRIPT"
        if t == 0x69: return self._switch(r, depth)
        if t == 0x6B:  # ArrayGetByRef
            a = self.expr(depth); i = self.expr(depth); return "%s[%s]" % (a, i)
        if t == 0x6D:  # FieldPathConst
            e = self.expr(depth); return "fieldpathconst(%s)" % e
        if t == 0x61:  # BindDelegate
            fn = r.fname(); dg = self.expr(depth); obj = self.expr(depth)
            return "binddelegate %s to %s on %s" % (fn, dg, obj)
        if t == 0x5C:  # AddMulticastDelegate
            dg = self.expr(depth); add = self.expr(depth); return "addmulticast %s += %s" % (dg, add)
        if t == 0x62:  # RemoveMulticastDelegate
            dg = self.expr(depth); add = self.expr(depth); return "removemulticast %s -= %s" % (dg, add)
        if t == 0x5D:  # ClearMulticastDelegate
            return "clearmulticast " + self.expr(depth)
        if t == 0x63:  # CallMulticastDelegate
            st = r.i64(); dg = self.expr(depth); ps = self.params(depth)
            return "callmulticast %s(%s)" % (dg, ", ".join(ps))
        if t == 0x5F:  # LetObj
            v = self.expr(depth); a = self.expr(depth); return "letobj %s := %s" % (v, a)
        if t == 0x60:  # LetWeakObjPtr
            v = self.expr(depth); a = self.expr(depth); return "letweak %s := %s" % (v, a)
        if t == 0x64:  # LetValueOnPersistentFrame
            p = read_fieldpath(r); a = self.expr(depth); return "letpersistent %s := %s" % (p, a)
        if t == 0x67:  # SoftObjectConst
            return "softobject(" + self.expr(depth) + ")"
        if t == 0x65:  # ArrayConst
            ip = read_fieldpath(r); n = r.i32(); els = self.until(0x66, depth)
            return "arrayconst[%d]<%s>(%s)" % (n, ip, ", ".join(els))
        if t == 0x3D:  # SetConst
            ip = read_fieldpath(r); n = r.i32(); els = self.until(0x3E, depth)
            return "setconst[%d]<%s>(%s)" % (n, ip, ", ".join(els))
        if t == 0x3F:  # MapConst
            kp = read_fieldpath(r); vp = read_fieldpath(r); n = r.i32(); els = self.until(0x40, depth)
            return "mapconst[%d]<%s,%s>(%s)" % (n, kp, vp, ", ".join(els))
        if t == 0x5B:  # SkipOffsetConst
            return "skipoffset %d" % r.u32()
        if t in (0x5A, 0x5E, 0x50, 0x4A):  # tracepoint/breakpoint/no-op 4A
            return "nop%02x" % t
        if t == 0x68:  # CallMath == FinalFunction
            f = r.i64(); ps = self.params(depth)
            return "math %s(%s)" % (pi_str(f), ", ".join(ps))
        raise ValueError("unknown token %02x at %d" % (t, start))

    def until(self, endtok, depth):
        out = []
        while True:
            if self.r.d[self.r.pos] == endtok:
                self.r.u8(); break
            out.append(self.expr(depth))
        return out

    def _ctx(self, t, depth):
        r = self.r
        obj = self.expr(depth)
        off = r.u32()
        p = read_fieldpath(r)
        ce = self.expr(depth)
        return "context(%s, +%d, %s) → %s" % (obj, off, p, ce)

    def _textconst(self, r):
        z = r.u8()
        if z == 0: return "text()"
        if z == 1:  # Localized: source, key, namespace strings
            a = self._cstr(r); b = self._cstr(r); c = self._cstr(r)
            return 'text localised "%s" key %s ns %s' % (a, b, c)
        if z == 2:  # Invariant
            return 'text "%s"' % self._cstr(r)
        if z == 3:  # Literal string
            return 'text literal "%s"' % self._cstr(r)
        if z == 4:  # StringTableEntry
            r.i32(); t = self._cstr(r); k = self._cstr(r)
            return 'text table %s.%s' % (t, k)
        raise ValueError("text type %d" % z)

    def _cstr(self, r):
        e = r.d.find(b"\0", r.pos); s = r.d[r.pos:e].decode("utf-8", "replace"); r.pos = e + 1
        return s

    def _structconst(self, r, depth):
        n = r.i32(); size = r.i32()
        vals = []
        while True:
            if r.d[r.pos] == 0x30: r.u8(); break
            vals.append(self.expr(depth))
        return "structconst<%s,%d>(%s)" % (pi_str(n), size, ", ".join(vals))

    def _setarray(self, r, depth):
        arr = self.expr(depth)
        vals = []
        while True:
            if r.d[r.pos] == 0x32: r.u8(); break
            vals.append(self.expr(depth))
        return "setarray %s = [%s]" % (arr, ", ".join(vals))

    def _switch(self, r, depth):
        n = r.u16(); end = r.u32(); idx = self.expr(depth)
        out = ["switch %s (%d cases, endgoto %d)" % (idx, n, end)]
        for _ in range(n):
            cv = self.expr(depth); nxt = r.u32(); term = self.expr(depth)
            out.append("  case %s -> goto %d: %s" % (cv, nxt, term))
        dflt = self.expr(depth)
        out.append("  default: %s" % dflt)
        return "\n".join(out)


def main():
    uexp = open(UEXP, "rb").read()
    # ExecuteUbergraph export: off 13482, size 4634, script at +1511 len 3111
    d = uexp[13482 - BASE:13482 - BASE + 4634]
    sc = d[1511:1511 + 3111]
    dis = Dis(sc)
    n = 0
    try:
        while dis.r.pos < dis.r.limit:
            p0 = dis.r.pos                      # [RE 2026-12-17] label is the START offset, was end pos
            s = dis.expr(0)
            dis.lines.append("[%04d] %s" % (p0, s))
            n += 1
            if n > 4000: break
    except Exception as e:
        dis.lines.append("!! ERROR: %s (pos=%d)" % (e, dis.r.pos))
    open(OUT + r"\PBGameState_BP.ubergraph.dis.txt", "w", encoding="utf-8").write("\n".join(dis.lines))
    print("lines", len(dis.lines), "pos", dis.r.pos, "/", dis.r.limit)


if __name__ == "__main__":
    main()
