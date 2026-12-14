#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# uasset_names.py -- 往 .uasset 名字表追加名字（整体移位 + 修偏移）
import struct, sys

def parse_with_positions(A):
    """返回 (字段位置dict, 字段值dict)"""
    p=4
    legacy=struct.unpack_from("<i",A,p)[0]; p+=4
    if legacy!=0: p+=4
    p+=4; p+=4
    if legacy!=0:
        cc=struct.unpack_from("<i",A,p)[0]; p+=4
        p+=cc*(16+4)
    pos={}; val={}
    pos["total_header"]=p; val["total_header"]=struct.unpack_from("<i",A,p)[0]; p+=4
    ln=struct.unpack_from("<i",A,p)[0]; p+=4+ln      # folder FString
    p+=4                                            # flags
    for f in ("name_count","name_offset","gath_count","gath_offset",
              "exp_count","exp_offset","imp_count","imp_offset",
              "dep_offset","thumb_offset"):
        pos[f]=p; val[f]=struct.unpack_from("<i",A,p)[0]; p+=4
    return pos, val

def name_table_end(A, val):
    o=val["name_offset"]
    for _ in range(val["name_count"]):
        ln=struct.unpack_from("<i",A,o)[0]
        o+=4+ln+4
    return o

def append_names(A, names, hash_value=0):
    A=bytes(A)
    pos,val=parse_with_positions(A)
    end=name_table_end(A,val)
    blob=bytearray()
    for nm in names:
        b=nm.encode("latin1") if isinstance(nm,str) else bytes(nm)
        blob+=struct.pack("<i",len(b)+1)+b+b"\x00"+struct.pack("<I",hash_value)
    delta=len(blob)
    newA=bytearray(A[:end]+blob+A[end:])
    struct.pack_into("<i",newA,pos["total_header"],val["total_header"]+delta)
    struct.pack_into("<i",newA,pos["name_count"],val["name_count"]+len(names))
    for f in ("gath_offset","exp_offset","imp_offset","dep_offset","thumb_offset"):
        v=val[f]
        if v>0 and v>=end:
            struct.pack_into("<i",newA,pos[f],v+delta)
    return bytes(newA), delta, val, end

if __name__=="__main__":
    src,dst=sys.argv[1],sys.argv[2]
    names=sys.argv[3:]
    A=open(src,"rb").read()
    newA,delta,val,end=append_names(A,names)
    open(dst,"wb").write(newA)
    print("名字表结束=0x%X 追加=%d 字节" % (end,delta))
    print("原: names=%d imp=0x%X exp=0x%X header=%d" % (val["name_count"],val["imp_offset"],val["exp_offset"],val["total_header"]))
    p2,v2=parse_with_positions(newA)
    print("新: names=%d imp=0x%X exp=0x%X header=%d" % (v2["name_count"],v2["imp_offset"],v2["exp_offset"],v2["total_header"]))
