#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# kismet_disasm2.py -- Kismet 字节码反汇编器 v3
# 相对 v2 改进：变长指令按"配对 End 标记"跳过 + TextConst 精确解析 + 未知字节码逐步回退
import json, struct, sys, io

OP = {
0x00:"LocalVariable",0x01:"InstanceVariable",0x02:"DefaultVariable",0x03:"DeprecatedOp03",
0x04:"Return",0x05:"DeprecatedOp05",0x06:"Jump",0x07:"JumpIfNot",0x08:"DeprecatedOp08",
0x09:"Assert",0x0A:"DeprecatedOp0A",0x0B:"Nothing",0x0C:"DeprecatedOp0C",0x0D:"DeprecatedOp0D",
0x0E:"DeprecatedOp0E",0x0F:"Let",0x10:"DeprecatedOp10",0x11:"DeprecatedOp11",0x12:"ClassContext",
0x13:"MetaCast",0x14:"LetBool",0x15:"EndParmValue",0x16:"EndFunctionParms",0x17:"Self",
0x18:"Skip",0x19:"Context",0x1A:"Context_FailSilent",0x1B:"VirtualFunction",0x1C:"FinalFunction",
0x1D:"IntConst",0x1E:"FloatConst",0x1F:"StringConst",0x20:"ObjectConst",0x21:"NameConst",
0x22:"VectorConst",0x23:"RotationConst",0x24:"ByteConst",0x25:"IntZero",0x26:"IntOne",
0x27:"True",0x28:"False",0x29:"TextConst",0x2A:"NoObject",0x2B:"TransformConst",
0x2C:"IntConstByte",0x2D:"NoInterface",0x2E:"DynamicCast",0x2F:"StructConst",
0x30:"EndStructConst",0x31:"SetArray",0x32:"EndArray",0x33:"PropertyConst",
0x34:"UnicodeStringConst",0x35:"Int64Const",0x36:"UInt64Const",0x37:"DeprecatedOp37",
0x38:"PrimitiveCast",0x39:"SetSet",0x3A:"EndSet",0x3B:"SetMap",0x3C:"EndMap",
0x3D:"SetConst",0x3E:"EndSetConst",0x3F:"MapConst",0x40:"EndMapConst",0x41:"DeprecatedOp41",
0x42:"StructMemberContext",0x43:"LetMulticastDelegate",0x44:"LetDelegate",
0x45:"LocalVirtualFunction",0x46:"LocalFinalFunction",0x47:"DeprecatedOp47",
0x48:"LocalOutVariable",0x49:"DeprecatedOp49",0x4A:"DeprecatedOp4A",0x4B:"InstanceDelegate",
0x4C:"PushExecutionFlow",0x4D:"PopExecutionFlow",0x4E:"ComputedJump",0x4F:"PopExecutionFlowIfNot",
0x50:"Breakpoint",0x51:"InterfaceContext",0x52:"ObjToInterfaceCast",0x53:"EndOfScript",
0x54:"CrossInterfaceCast",0x55:"InterfaceToObjCast",0x56:"DeprecatedOp56",0x57:"DeprecatedOp57",
0x58:"DeprecatedOp58",0x59:"DeprecatedOp59",0x5A:"WireTracepoint",0x5B:"SkipOffsetConst",
0x5C:"AddMulticastDelegate",0x5D:"ClearMulticastDelegate",0x5E:"Tracepoint",0x5F:"LetObj",
0x60:"LetWeakObjPtr",0x61:"BindDelegate",0x62:"RemoveMulticastDelegate",
0x63:"CallMulticastDelegate",0x64:"LetValueOnPersistentFrame",0x65:"ArrayConst",
0x66:"EndArrayConst",0x67:"SoftObjectConst",0x68:"CallMath",0x69:"SwitchValue",
0x6A:"InstrumentationEvent",0x6B:"ArrayGetByRef",0x6C:"ClassSparseDataVariable",0x6D:"FieldContext",
}

FIXED = {
 0x00:(4,"propidx"),0x01:(4,"propidx"),0x02:(4,"propidx"),0x33:(4,"propidx"),
 0x48:(4,"propidx"),0x6C:(4,"propidx"),0x6D:(4,"propidx"),
 0x1B:(8,"name"),0x1C:(8,"name"),0x45:(8,"name"),0x46:(8,"name"),0x4B:(8,"name"),
 0x63:(8,"name"),0x68:(8,"name"),0x21:(8,"name"),0x6A:(8,"name"),
 0x0F:(8,"name"),0x14:(8,"name"),0x43:(8,"name"),0x44:(8,"name"),0x42:(8,"name"),
 0x5C:(8,"name"),0x5D:(8,"name"),0x5F:(8,"name"),0x60:(8,"name"),0x61:(8,"name"),0x62:(8,"name"),
 0x13:(8,"cls"),0x2E:(8,"cls"),0x52:(8,"cls"),0x54:(8,"cls"),0x55:(8,"cls"),0x20:(8,"obj"),
 0x06:(4,"u32"),0x07:(4,"u32"),0x18:(4,"u32"),0x4C:(4,"u32"),0x5B:(4,"u32"),
 0x09:(3,"assert"),
 0x1D:(4,"i32"),0x1E:(4,"f32"),0x24:(1,"u8"),0x2C:(1,"u8"),0x38:(1,"u8"),
 0x35:(8,"i64"),0x36:(8,"u64"),
 0x22:(12,"vec"),0x23:(12,"rot"),0x2B:(40,"xform"),
 0x64:(12,"persistent"),
 0x19:(8,"ctx"),0x1A:(8,"ctx"),0x51:(8,"ctx"),
 0x25:(0,""),0x26:(0,""),0x27:(0,""),0x28:(0,""),0x2A:(0,""),0x2D:(0,""),
 0x17:(0,""),0x16:(0,""),0x0B:(0,""),0x15:(0,""),0x30:(0,""),0x32:(0,""),
 0x3A:(0,""),0x3C:(0,""),0x3E:(0,""),0x40:(0,""),0x53:(0,""),0x4D:(0,""),0x50:(0,""),
 0x5A:(0,""),0x5E:(0,""),0x66:(0,""),0x04:(0,""),0x0C:(0,""),0x0D:(0,""),0x0E:(0,""),
 0x10:(0,""),0x11:(0,""),0x05:(0,""),0x08:(0,""),0x0A:(0,""),0x37:(0,""),0x41:(0,""),
 0x47:(0,""),0x49:(0,""),0x4A:(0,""),0x56:(0,""),0x57:(0,""),0x58:(0,""),0x59:(0,""),
 0x03:(0,""),0x4E:(0,""),0x4F:(0,""),
}
# 变长指令: op -> 结束标记 op（None 表示需专用解析）
PAIR = {0x2F:0x30, 0x31:0x32, 0x65:0x66, 0x3D:0x3E, 0x3F:0x40, 0x39:0x3A, 0x3B:0x3C}

def name_of(names,i):
    return names[i] if 0<=i<len(names) else "<?%d>"%i

def _skip_nested(bc, i, endop, depth=0):
    """从 i 开始线性前进直到遇到 endop（考虑嵌套），返回新位置"""
    n = len(bc)
    while i < n:
        op = bc[i]
        if op == endop and depth == 0:
            return i + 1
        i += 1
        if op in PAIR:
            i = _skip_nested(bc, i, PAIR[op], depth + 1)
        elif op in FIXED:
            i += FIXED[op][0]
        elif op == 0x29:  # TextConst
            i = _skip_text(bc, i)
        else:
            i += 0
    return n

def _skip_text(bc, i):
    """TextConst: uint8 type 后跟可变内容"""
    if i >= len(bc): return i
    t = bc[i]; i += 1
    try:
        if t == 0:      # Empty
            return i
        if t == 1:      # StringTableEntry: FName(8) + FString
            i += 8
            ln = struct.unpack_from("<i", bc, i)[0]; i += 4
            if ln > 0: i += ln        # ANSI
            elif ln < 0: i += (-ln) * 2
            return i
        if t in (2, 3, 4):            # Invariant / Literal / ...
            ln = struct.unpack_from("<i", bc, i)[0]; i += 4
            if ln > 0: i += ln
            elif ln < 0: i += (-ln) * 2
            if t in (3, 4):
                i += 4                # LocalizedStringFlags? 保守
            return i
    except Exception:
        return i
    return i

def decode(bc, names, max_ins=200000):
    out = []; i = 0; n = len(bc)
    while i < n:
        op = bc[i]; mn = OP.get(op, "DB_%02X" % op)
        rec = {"off": i, "op": op, "mn": mn, "arg": ""}
        if op == 0x29:
            ni = _skip_text(bc, i + 1)
            rec["arg"] = "<text %dB>" % (ni - i - 1)
            out.append(rec); i = ni; continue
        if op in PAIR:
            ni = _skip_nested(bc, i + 1, PAIR[op])
            rec["arg"] = "<block %dB>" % (ni - i - 1)
            out.append(rec); i = ni; continue
        if op in FIXED:
            ln, kind = FIXED[op]
            if i + 1 + ln > n:
                rec["arg"] = "<trunc>"; out.append(rec); return out, False
            raw = bc[i+1:i+1+ln]
            if kind == "name":
                a, b = struct.unpack("<2i", raw); rec["arg"] = name_of(names, a)
            elif kind == "propidx":
                rec["arg"] = "#%d" % struct.unpack("<I", raw)[0]
            elif kind == "cls":
                rec["arg"] = "class#%d" % struct.unpack("<q", raw)[0]
            elif kind == "obj":
                rec["arg"] = "obj#%d" % struct.unpack("<q", raw)[0]
            elif kind == "u32":
                rec["arg"] = "+0x%X" % struct.unpack("<I", raw)[0]
            elif kind == "i32":
                rec["arg"] = str(struct.unpack("<i", raw)[0])
            elif kind == "f32":
                rec["arg"] = "%.3f" % struct.unpack("<f", raw)[0]
            elif kind == "u8":
                rec["arg"] = str(raw[0])
            elif kind == "assert":
                rec["arg"] = "line=%d dbg=%d" % (struct.unpack("<H", raw[:2])[0], raw[2])
            elif kind == "i64":
                rec["arg"] = str(struct.unpack("<q", raw)[0])
            elif kind == "u64":
                rec["arg"] = str(struct.unpack("<Q", raw)[0])
            elif kind == "ctx":
                a = struct.unpack("<I", raw[:4])[0]; sk = struct.unpack("<H", raw[4:6])[0]
                rec["arg"] = "prop#%d skip=%d" % (a, sk)
            elif kind == "persistent":
                a = struct.unpack("<I", raw[:4])[0]
                b, c = struct.unpack("<2i", raw[4:])
                rec["arg"] = "%s (var=%d)" % (name_of(names, b), a)
            else:
                rec["arg"] = raw.hex()
            out.append(rec); i += 1 + ln; continue
        out.append(rec); i += 1
        if len(out) > max_ins: return out, False
    return out, i == n

def main():
    path = sys.argv[1]; filt = sys.argv[2] if len(sys.argv) > 2 else None
    d = json.load(io.open(path, encoding="utf-8"))
    ok = 0; bad = 0; total = 0; withdb = 0
    for asset, pack in d.items():
        names = pack["names"]
        for f in pack["funcs"]:
            bc = bytes.fromhex(f["bc"]); total += 1
            ins, clean = decode(bc, names)
            ndb = sum(1 for r in ins if r["mn"].startswith("DB_"))
            if clean and ndb == 0: ok += 1
            elif not clean: bad += 1
            if ndb: withdb += 1
            if filt and filt in f["name"]:
                print("=== %s :: %s (%dB) clean=%s ins=%d db=%d" % (asset, f["name"], len(bc), clean, len(ins), ndb))
                for r in ins[:25]:
                    print("   %04X  %-26s %s" % (r["off"], r["mn"], r["arg"]))
    print("总=%d 完美=%d 未结束=%d 含DB=%d" % (total, ok, bad, withdb))

if __name__ == "__main__":
    main()
