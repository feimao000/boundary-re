#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# kismet_rd.py -- Kismet 反汇编（已验证宽度表 v3）
# 只对能完整解码的函数输出（黄金样本）
import json, io, struct, sys

W={0x00:8,0x01:8,0x02:8,0x33:8,0x48:24,0x6C:8,0x1B:8,0x45:8,0x63:8,0x1C:4,0x46:4,0x68:4,
 0x4B:8,0x61:8,0x13:8,0x2E:8,0x52:8,0x54:8,0x55:8,0x20:8,0x21:8,
 0x1D:4,0x1E:4,0x22:12,0x23:12,0x2B:40,0x35:8,0x36:8,0x24:1,0x2C:1,0x38:1,
 0x06:4,0x07:4,0x4C:4,0x5B:4,0x18:4,0x09:3,0x2F:8,0x31:8,0x39:4,0x3B:4,0x3D:4,
 0x42:24,0x65:4,0x4E:8,0x69:2,0x6A:1,0x12:4,0x19:20,0x1A:4,
 0x04:0,0x0B:0,0x15:0,0x16:0,0x17:0,0x25:0,0x26:0,0x27:0,0x28:0,0x2A:0,0x2D:0,
 0x30:0,0x32:0,0x3A:0,0x3C:0,0x3E:0,0x40:0,0x4D:0,0x4F:0,0x50:0,0x51:0,0x53:0,
 0x5A:0,0x5E:0,0x66:0,0x67:0,0x6B:0,0x03:0,0x05:0,0x08:0,0x0A:0,0x0C:0,0x0D:0,0x0E:0,0x10:0,0x11:0,
 0x0F:24,0x14:8,0x43:8,0x44:8,0x5C:8,0x5D:8,0x5F:8,0x60:8,0x62:8,0x64:24,
 0x1F:0,0x29:0,0x34:0}
OP={0x00:"LocalVar",0x01:"InstVar",0x02:"DefVar",0x04:"Return",0x06:"Jump",0x07:"JumpIfNot",
 0x09:"Assert",0x0B:"Nothing",0x0F:"Let",0x12:"ClassContext",0x13:"MetaCast",0x14:"LetBool",
 0x15:"EndParmValue",0x16:"EndFunctionParms",0x17:"Self",0x18:"Skip",0x19:"Context",
 0x1A:"Context_FailSilent",0x1B:"VirtualFunction",0x1C:"FinalFunction",0x1D:"IntConst",
 0x1E:"FloatConst",0x1F:"StringConst",0x20:"ObjectConst",0x21:"NameConst",0x22:"VectorConst",
 0x23:"RotationConst",0x24:"ByteConst",0x25:"IntZero",0x26:"IntOne",0x27:"True",0x28:"False",
 0x29:"TextConst",0x2A:"NoObject",0x2B:"TransformConst",0x2C:"IntConstByte",0x2D:"NoInterface",
 0x2E:"DynamicCast",0x2F:"StructConst",0x30:"EndStructConst",0x31:"SetArray",0x32:"EndArray",
 0x33:"PropertyConst",0x34:"UnicodeStringConst",0x35:"Int64Const",0x36:"UInt64Const",
 0x38:"PrimitiveCast",0x39:"SetSet",0x3A:"EndSet",0x3B:"SetMap",0x3C:"EndMap",
 0x3D:"SetConst",0x3E:"EndSetConst",0x3F:"MapConst",0x40:"EndMapConst",
 0x42:"StructMemberContext",0x43:"LetMulticastDelegate",0x44:"LetDelegate",
 0x45:"LocalVirtualFunction",0x46:"LocalFinalFunction",0x48:"LocalOutVariable",
 0x4B:"InstanceDelegate",0x4C:"PushExecutionFlow",0x4D:"PopExecutionFlow",
 0x4E:"ComputedJump",0x4F:"PopExecutionFlowIfNot",0x50:"Breakpoint",0x51:"InterfaceContext",
 0x52:"ObjToInterfaceCast",0x53:"EndOfScript",0x54:"CrossInterfaceCast",0x55:"InterfaceToObjCast",
 0x5A:"WireTracepoint",0x5B:"SkipOffsetConst",0x5C:"AddMulticastDelegate",
 0x5D:"ClearMulticastDelegate",0x5E:"Tracepoint",0x5F:"LetObj",0x60:"LetWeakObjPtr",
 0x61:"BindDelegate",0x62:"RemoveMulticastDelegate",0x63:"CallMulticastDelegate",
 0x64:"LetValueOnPersistentFrame",0x65:"ArrayConst",0x66:"EndArrayConst",0x67:"SoftObjectConst",
 0x68:"CallMath",0x69:"SwitchValue",0x6A:"InstrumentationEvent",0x6B:"ArrayGetByRef",
 0x6C:"ClassSparseDataVariable",0x6D:"FieldContext"}

# 属性字段顺序: True=高32位是名字索引
HIGH={0x01:True,0x02:True,0x0F:True,0x42:True,0x64:True,0x14:False,0x5F:False,0x00:False}

def disasm(bc, names):
    out=[]; i=0; n=len(bc)
    while i<n:
        op=bc[i]; w=W.get(op)
        if w is None: return None
        if i+1+w>n: return None
        mn=OP.get(op,"op_%02X"%op); arg=""
        if op in (0x00,0x01,0x02,0x33,0x48,0x6C,0x0F,0x14,0x42,0x5F,0x64) and w==8:
            lo,hi=struct.unpack_from("<2i",bc,i+1)
            idx = hi if HIGH.get(op, True) else lo
            arg=names[idx] if 0<=idx<len(names) else "#raw=0x%X"%lo
        elif op in (0x1B,0x45,0x63,0x4B,0x61) and w==8:
            a,b=struct.unpack_from("<2i",bc,i+1)
            arg=names[a] if 0<=a<len(names) else "#%d"%a
        elif op in (0x1C,0x46,0x68) and w==4:
            v=struct.unpack_from("<i",bc,i+1)[0]
            arg="pkg#%d"%v
        elif op==0x1D: arg=str(struct.unpack_from("<i",bc,i+1)[0])
        elif op==0x1E: arg="%.4f"%struct.unpack_from("<f",bc,i+1)[0]
        elif op==0x24 or op==0x2C: arg=str(bc[i+1])
        elif op in (0x06,0x4C,0x5B,0x18,0x4E): arg="+0x%X"%struct.unpack_from("<I",bc,i+1)[0]
        elif op in (0x1F,0x29,0x34):
            j=bc.find(b"\x00",i+1)
            arg=repr(bc[i+1:j].decode("latin1","replace")) if j>0 else ""
            out.append((i,mn,arg)); i=(j+1) if j>=0 else n; continue
        out.append((i,mn,arg)); i+=1+w
    return out if i==n else None

def main():
    d=json.load(io.open(sys.argv[1],encoding="utf-8"))
    limit=int(sys.argv[2]) if len(sys.argv)>2 else 200
    lines=[]; cnt=0
    for a,p in d.items():
        names=p["names"]
        for f in p["funcs"]:
            bc=bytes.fromhex(f["bc"])
            dis=disasm(bc,names)
            if not dis: continue
            cnt+=1
            lines.append("=== %s :: %s (%d B)" % (a, f["name"], len(bc)))
            for off,mn,arg in dis:
                lines.append("  %+04X  %-26s %s" % (off,mn,arg))
            lines.append("")
            if cnt>=limit: break
        if cnt>=limit: break
    io.open("out/kismet_golden_disasm.txt","w",encoding="utf-8",newline="\n").write("\n".join(lines))
    print("已反汇编 %d 个函数 -> out/kismet_golden_disasm.txt" % cnt)
if __name__=="__main__": main()
