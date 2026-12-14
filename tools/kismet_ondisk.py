# -*- coding: utf-8 -*-
"""
kismet_ondisk.py -- decoder for the ON-DISK (cooked package) blueprint bytecode.

On-disk format is produced by UStruct::SerializeExpr with FPropertyProxyArchive
(see Engine/Source/Runtime/CoreUObject/Public/UObject/ScriptSerialization.h).

Differences from the in-memory editor script:
  * FField*/FProperty* operands are serialized as FFieldPath:
        int32 path_count, path_count * FName(int32 index, int32 number), int32 owner_package_index
  * UObject*/UClass*/UStruct* operands are serialized as int32 FPackageIndex
  * FName operands are serialized as int32 index + int32 number (8 bytes)
"""
import struct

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
0x6A:"InstrumentationEvent",0x6B:"ArrayGetByRef",0x6C:"ClassSparseDataVariable",0x6D:"FieldPathConst",
}


class Err(Exception):
    pass


def _i32(bc, i):
    if i + 4 > len(bc): raise Err("i32 oob")
    return struct.unpack_from("<i", bc, i)[0], i + 4


def _u16(bc, i):
    if i + 2 > len(bc): raise Err("u16 oob")
    return struct.unpack_from("<H", bc, i)[0], i + 2


def _u8(bc, i):
    if i + 1 > len(bc): raise Err("u8 oob")
    return bc[i], i + 1


def _fname(bc, i):
    if i + 8 > len(bc): raise Err("fname oob")
    idx, num = struct.unpack_from("<ii", bc, i)
    return (idx, num), i + 8


def _fieldpath(bc, i, out):
    # int32 count, count * FName(8), int32 owner package index
    cnt, i = _i32(bc, i)
    if cnt < 0 or cnt > 64: raise Err("fieldpath count %d" % cnt)
    for _ in range(cnt):
        nm, i = _fname(bc, i)
        out.append(("name", nm))
    if i + 4 > len(bc): raise Err("fieldpath owner oob")
    owner = struct.unpack_from("<i", bc, i)[0]
    i += 4
    out.append(("fieldpath_owner", owner))
    return i


def _str8(bc, i):
    j = bc.find(b"\x00", i)
    if j < 0: raise Err("str8 oob")
    return j + 1


def _str16(bc, i):
    while True:
        if i + 2 > len(bc): raise Err("str16 oob")
        if bc[i] == 0 and bc[i + 1] == 0: return i + 2
        i += 2


def _text(bc, i, out):
    t, i = _u8(bc, i)
    out.append(("text_type", t))
    if t == 0:
        return i
    if t == 1:  # LocalizedText: 3 exprs
        i, _ = _expr(bc, i, out)
        i, _ = _expr(bc, i, out)
        i, _ = _expr(bc, i, out)
        return i
    if t in (2, 3):  # InvariantText / LiteralString: 1 expr
        i, _ = _expr(bc, i, out)
        return i
    if t == 4:  # StringTableEntry: object ptr (4) + 2 exprs
        i += 4
        i, _ = _expr(bc, i, out)
        i, _ = _expr(bc, i, out)
        return i
    raise Err("text type %d" % t)


def _expr(bc, i, out, depth=0):
    if depth > 96: raise Err("depth")
    if i >= len(bc): raise Err("eof")
    op = bc[i]
    out.append((op, i, OP.get(op, "OP%02X" % op)))
    i += 1

    if op in (0x00, 0x01, 0x02, 0x48, 0x6C, 0x33):  # variable refs: FFieldPath
        return _fieldpath(bc, i, out), op
    if op == 0x0F:  # Let: prop + expr + expr
        i = _fieldpath(bc, i, out)
        i, _ = _expr(bc, i, out, depth + 1)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x64:  # LetValueOnPersistentFrame: prop + expr
        i = _fieldpath(bc, i, out)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x42:  # StructMemberContext: prop + expr
        i = _fieldpath(bc, i, out)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x5F, 0x60, 0x14, 0x44, 0x43, 0x5C, 0x62):  # two exprs
        i, _ = _expr(bc, i, out, depth + 1)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x5D, 0x04, 0x4E, 0x51, 0x67, 0x6D, 0x4F):  # one expr
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x38:  # PrimitiveCast: u8 + expr
        i += 1
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x52, 0x54, 0x55, 0x13, 0x2E):  # class ptr (4) + expr
        i += 4
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x12, 0x19, 0x1A):  # Context: expr + skip(4) + FFieldPath + expr
        i, _ = _expr(bc, i, out, depth + 1)
        i += 4
        i = _fieldpath(bc, i, out)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x1B, 0x45):  # VirtualFunction / LocalVirtualFunction: FName(8) + parms
        i += 8
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x16: break
        return i, op
    if op in (0x1C, 0x46, 0x68, 0x63):  # ustruct ptr(4) + parms
        i += 4
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x16: break
        return i, op
    if op in (0x06, 0x4C, 0x5B):  # u32
        i += 4
        return i, op
    if op == 0x18:  # Skip: u32 + expr
        i += 4
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x07:  # JumpIfNot: u32 + expr
        i += 4
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x09:  # Assert: u16 + u8 + expr
        i += 3
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x6A:  # InstrumentationEvent
        # XFER(uint8) already consumed opcode? No: the token is EX_InstrumentationEvent itself,
        # then script[iCode] is the event kind; if InlineEvent -> skip FScriptName(8); then uint8
        if i < len(bc) and bc[i] == 0x05:  # EScriptInstrumentation::InlineEvent (guess, verified below)
            i += 8
        i += 1
        return i, op
    if op in (0x1D, 0x1E, 0x5B & 0):  # IntConst / FloatConst: 4
        i += 4
        return i, op
    if op in (0x35, 0x36):  # 8 bytes
        i += 8
        return i, op
    if op == 0x1F:  # ascii string
        return _str8(bc, i), op
    if op == 0x34:  # utf16 string
        return _str16(bc, i), op
    if op == 0x29:  # TextConst
        return _text(bc, i, out), op
    if op == 0x20:  # ObjectConst: package index 4
        i += 4
        return i, op
    if op == 0x21:  # NameConst: FName 8
        i += 8
        return i, op
    if op == 0x22:  # RotationConst: 3 int32
        i += 12
        return i, op
    if op == 0x23:  # VectorConst: 3 float
        i += 12
        return i, op
    if op == 0x2B:  # TransformConst: 10 float
        i += 40
        return i, op
    if op == 0x2F:  # StructConst: ustruct ptr(4) + int32 size + exprs until 0x30
        i += 4
        i += 4
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x30: break
        return i, op
    if op == 0x31:  # SetArray: expr then until 0x32
        i, _ = _expr(bc, i, out, depth + 1)
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x32: break
        return i, op
    if op == 0x39:  # SetSet: expr + int32 + until 0x3A
        i, _ = _expr(bc, i, out, depth + 1)
        i += 4
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x3A: break
        return i, op
    if op == 0x3B:  # SetMap: expr + int32 + until 0x3C
        i, _ = _expr(bc, i, out, depth + 1)
        i += 4
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x3C: break
        return i, op
    if op == 0x65:  # ArrayConst: FFieldPath + int32 + until 0x66
        i = _fieldpath(bc, i, out)
        i += 4
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x66: break
        return i, op
    if op == 0x3D:  # SetConst: FFieldPath + int32 + until 0x3E
        i = _fieldpath(bc, i, out)
        i += 4
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x3E: break
        return i, op
    if op == 0x3F:  # MapConst: FFieldPath x2 + int32 + until 0x40
        i = _fieldpath(bc, i, out)
        i = _fieldpath(bc, i, out)
        i += 4
        while True:
            i, sub = _expr(bc, i, out, depth + 1)
            if sub == 0x40: break
        return i, op
    if op in (0x24, 0x2C):  # ByteConst / IntConstByte
        i += 1
        return i, op
    if op == 0x4B:  # InstanceDelegate: FName
        i += 8
        return i, op
    if op == 0x61:  # BindDelegate: FName + expr + expr
        i += 8
        i, _ = _expr(bc, i, out, depth + 1)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op == 0x69:  # SwitchValue
        ncases, i = _u16(bc, i)
        i += 4  # end offset
        i, _ = _expr(bc, i, out, depth + 1)  # index term
        for _ in range(ncases):
            i, _ = _expr(bc, i, out, depth + 1)  # case value
            i += 4
            i, _ = _expr(bc, i, out, depth + 1)  # case term
        i, _ = _expr(bc, i, out, depth + 1)  # default term
        return i, op
    if op == 0x6B:  # ArrayGetByRef: expr + expr
        i, _ = _expr(bc, i, out, depth + 1)
        i, _ = _expr(bc, i, out, depth + 1)
        return i, op
    if op in (0x0B, 0x53, 0x16, 0x30, 0x32, 0x66, 0x3A, 0x3C, 0x3E, 0x40,
              0x25, 0x26, 0x27, 0x28, 0x2A, 0x2D, 0x17, 0x15, 0x4D, 0x4A,
              0x5A, 0x5E, 0x50):
        return i, op
    if op == 0x03 or op == 0x05 or op == 0x08 or op == 0x0A or op == 0x0C or op == 0x0D or op == 0x0E \
       or op == 0x10 or op == 0x11 or op == 0x37 or op == 0x41 or op == 0x47 or op == 0x49 or op == 0x56 \
       or op == 0x57 or op == 0x58 or op == 0x59:
        return i, op  # deprecated, no operands
    raise Err("unknown op 0x%02X at %d" % (op, i - 1))


def decode(bc):
    """Returns (instructions, end_pos, ok)."""
    out = []
    i = 0
    try:
        while i < len(bc):
            i, op = _expr(bc, i, out)
        return out, i, True
    except Err as e:
        return out, i, False
