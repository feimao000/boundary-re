#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# kismet_disasm3.py -- 按 UE4.27 官方 FKismetBytecodeDisassembler 语义实现的递归解析器
# 规则来源: Engine/Source/Developer/ScriptDisassembler/Private/ScriptDisassembler.cpp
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

class Err(Exception):
    pass

def name_of(names, i):
    return names[i] if 0 <= i < len(names) else "<?%d>" % i

def _i32(bc, i):
    if i + 4 > len(bc): raise Err("i32 oob")
    return struct.unpack_from("<i", bc, i)[0], i + 4

def _str8(bc, i):
    j = i
    while j < len(bc) and bc[j] != 0:
        j += 1
    if j >= len(bc): raise Err("str8 oob")
    return bc[i:j].decode("latin1"), j + 1

def _str16(bc, i):
    j = i
    while True:
        if j + 1 >= len(bc): raise Err("str16 oob")
        v = bc[j] | (bc[j+1] << 8)
        if v == 0:
            break
        j += 2
    return bc[i:j].decode("utf-16-le", "replace"), j + 2

def _text(bc, i):
    if i >= len(bc): raise Err("text oob")
    t = bc[i]; i += 1
    if t == 0:                      # Empty
        return i
    if t == 1:                      # LocalizedText: source, key, namespace
        _, i = _str8(bc, i); _, i = _str8(bc, i); _, i = _str8(bc, i)
        return i
    if t == 2:                      # InvariantText
        _, i = _str8(bc, i); return i
    if t == 3:                      # LiteralString
        _, i = _str8(bc, i); return i
    if t == 4:                      # StringTableEntry: ptr + tableid + key
        i += 4
        _, i = _str8(bc, i); _, i = _str8(bc, i)
        return i
    raise Err("text type %d" % t)

def _expr(bc, i, out, depth=0):
    """解析一个表达式，返回 (新位置, opcode)"""
    if depth > 64: raise Err("depth")
    if i >= len(bc): raise Err("eof")
    op = bc[i]; i += 1
    out.append((op, i - 1))
    mn = OP.get(op)
    if mn is None:
        raise Err("unknown op 0x%02X" % op)

    if op in (0x00, 0x01, 0x02, 0x33, 0x48, 0x6C, 0x20, 0x13, 0x2E, 0x52, 0x54, 0x55):
        i += 4                              # ReadPointer (FProperty / UClass / UObject)
        if op in (0x13, 0x2E, 0x52, 0x54, 0x55):
            i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x1B,):                       # VirtualFunction: name + params
        i += 8
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x16: break
        return i, op
    if op in (0x1C, 0x45, 0x46, 0x63, 0x68):  # Function calls
        i += (8 if op == 0x45 else 4)
        if op == 0x63:
            i, _ = _expr(bc, i, out, depth + 1)   # delegate expr
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x16: break
        return i, op
    if op in (0x19, 0x1A, 0x12):            # Context: expr + skip(4) + ptr(4) + expr
        i, _ = _expr(bc, i, out, depth + 1)
        i += 8
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x0F, 0x64, 0x42):            # Let / LetValueOnPersistentFrame / StructMemberContext
        i += 4
        i, _ = _expr(bc, i, out, depth + 1)
        if op != 0x42:
            i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x14, 0x43, 0x44, 0x5F, 0x60, 0x5C, 0x62, 0x6B):  # two exprs
        i, _ = _expr(bc, i, out, depth + 1)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x04, 0x4E, 0x4F, 0x51, 0x5D, 0x67):   # one expr
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x06, 0x4C, 0x5B):            # Jump / PushExecutionFlow / SkipOffsetConst
        i += 4
        return i, op
    if op == 0x07:                          # JumpIfNot: skip + expr
        i += 4
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x18:                          # Skip: skip + expr
        i += 4
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x09:                          # Assert
        i += 3
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x1D or op == 0x1E:            # Int/FloatConst
        i += 4; return i, op
    if op == 0x35 or op == 0x36:
        i += 8; return i, op
    if op in (0x24, 0x2C, 0x38):            # ByteConst/IntConstByte/PrimitiveCast
        i += 1
        if op == 0x38:
            i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x22 or op == 0x23:
        i += 12; return i, op
    if op == 0x2B:
        i += 40; return i, op
    if op == 0x1F:
        _, i = _str8(bc, i); return i, op
    if op == 0x34:
        _, i = _str16(bc, i); return i, op
    if op == 0x21 or op == 0x4B:            # NameConst / InstanceDelegate
        i += 8; return i, op
    if op == 0x29:                          # TextConst
        i = _text(bc, i); return i, op
    if op == 0x2F:                          # StructConst
        i += 8
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x30: break
        return i, op
    if op == 0x31:                          # SetArray
        i, _ = _expr(bc, i, out, depth + 1)
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x32: break
        return i, op
    if op == 0x39 or op == 0x3B:            # SetSet / SetMap
        i, _ = _expr(bc, i, out, depth + 1)
        i += 4
        end = 0x3A if op == 0x39 else 0x3C
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == end: break
        return i, op
    if op == 0x3D:                          # SetConst
        i += 8
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x3E: break
        return i, op
    if op == 0x3F:                          # MapConst
        i += 12
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x40: break
        return i, op
    if op == 0x65:                          # ArrayConst
        i += 8
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x66: break
        return i, op
    if op == 0x61:                          # BindDelegate: name + 2 exprs
        i += 8
        i, _ = _expr(bc, i, out, depth + 1)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x69:                          # SwitchValue
        if i + 2 > len(bc): raise Err("switch oob")
        ncase = bc[i] | (bc[i+1] << 8); i += 2
        i += 4
        i, _ = _expr(bc, i, out, depth + 1)     # index
        for _c in range(ncase):
            i, _ = _expr(bc, i, out, depth + 1)   # case index
            i += 4                                # offset to next
            i, _ = _expr(bc, i, out, depth + 1)   # case result
        i, _ = _expr(bc, i, out, depth + 1)       # default
        return i, op
    if op == 0x6A:                          # InstrumentationEvent
        i += 1; return i, op
    # 无参数指令
    if op in (0x0B, 0x15, 0x16, 0x17, 0x25, 0x26, 0x27, 0x28, 0x2A, 0x2D,
              0x30, 0x32, 0x3A, 0x3C, 0x3E, 0x40, 0x4D, 0x50, 0x53,
              0x5A, 0x5E, 0x66, 0x03, 0x05, 0x08, 0x0A, 0x0C, 0x0D, 0x0E,
              0x10, 0x11, 0x37, 0x41, 0x47, 0x49, 0x4A, 0x56, 0x57, 0x58, 0x59, 0x6D):
        return i, op
    raise Err("unhandled op 0x%02X" % op)

def decode(bc, names=None):
    """返回 (指令列表[(op, off)], 是否完美结束)"""
    out = []
    i = 0
    try:
        while i < len(bc):
            i, op = _expr(bc, i, out)
    except (Err, struct.error, IndexError):
        return out, False
    return out, i == len(bc)

def main():
    path = sys.argv[1]; filt = sys.argv[2] if len(sys.argv) > 2 else None
    d = json.load(io.open(path, encoding="utf-8"))
    ok = 0; total = 0; bad = 0; unk = 0
    for asset, pack in d.items():
        for f in pack["funcs"]:
            bc = bytes.fromhex(f["bc"]); total += 1
            ins, clean = decode(bc)
            nun = sum(1 for op, _ in ins if op not in OP)
            if clean and nun == 0: ok += 1
            elif not clean: bad += 1
            if nun: unk += 1
            if filt and filt in f["name"]:
                print("=== %s :: %s (%dB) clean=%s ins=%d" % (asset, f["name"], len(bc), clean, len(ins)))
                for op, off in ins[:30]:
                    print("   %04X  %s" % (off, OP.get(op, "DB_%02X" % op)))
    print("总=%d 完美=%d 未结束=%d 含未知=%d" % (total, ok, bad, unk))

if __name__ == "__main__":
    main()
