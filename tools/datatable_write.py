#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# datatable_write.py -- UDataTable 写入（等长改值 + 新增行）
import struct, sys, io
sys.path.insert(0, "tools")
from datatable import load

def patch_value(dt, row_idx, prop_name, new_bytes):
    """等长改值: 把某行某属性的值替换为 new_bytes（长度必须一致）"""
    rn, tags = dt.rows[row_idx]
    for t in tags:
        if dt.name_str(t.name) == prop_name:
            if len(new_bytes) != t.size:
                raise ValueError("%s 尺寸不符: %d != %d" % (prop_name, len(new_bytes), t.size))
            U = bytearray(dt.U)
            U[t.value_off:t.value_off + t.size] = new_bytes
            return bytes(U)
    raise KeyError(prop_name)

def add_row(uasset, uexp, src_row_idx=0, name_idx=None, name_num=1):
    """新增一行: 复制 src_row_idx 的原始字节, 改行名, 追加到末尾
    返回 (new_uasset, new_uexp, info)
    """
    dt = load_bytes(uasset, uexp)
    # 行跨度
    U = dt.U
    starts = []
    i = dt.rows_start
    for k in range(dt.row_count):
        starts.append(i)
        _rn, i = dt.fname(i)
        _tags, i = dt.read_tag_list(i)
    ends = starts[1:] + [i]
    s, e = starts[src_row_idx], ends[src_row_idx]
    row_bytes = bytearray(U[s:e])
    # 改行名 FName
    src_rn = dt.rows[src_row_idx][0]
    idx = src_rn.idx if name_idx is None else name_idx
    struct.pack_into("<ii", row_bytes, 0, idx, name_num)
    # 追加
    newU = bytearray(U[:i]) + row_bytes + bytearray(U[i:])
    # 行数 +1
    struct.pack_into("<i", newU, dt.rows_start - 4, dt.row_count + 1)
    # uasset SerialSize +row
    newA = bytearray(uasset)
    o = exp_offset(newA)
    old_ssz = struct.unpack_from("<q", newA, o + 28)[0]
    struct.pack_into("<q", newA, o + 28, old_ssz + len(row_bytes))
    # 裁剪到原 SerialSize 长度（去掉尾部多读的 4 字节）
    newU = newU[:old_ssz + len(row_bytes)]
    return bytes(newA), bytes(newU), dict(row_size=len(row_bytes),
                                          old_rows=dt.row_count, new_rows=dt.row_count + 1)

def exp_offset(A):
    from uasset_parse import parse_summary
    return parse_summary(A)["exp_offset"]

def load_bytes(uasset, uexp):
    from uasset_parse import parse_summary, read_names
    o = parse_summary(uasset)
    names = read_names(uasset, o)
    from datatable import DataTable
    return DataTable(uasset, uexp, names).parse()

def verify(uasset, uexp, expect_rows):
    dt = load_bytes(uasset, uexp)
    ok = dt.row_count == expect_rows
    print("  回读: 行数=%d (期望 %d) %s, 结束=0x%X uexp=%d 剩余=%d" %
          (dt.row_count, expect_rows, "OK" if ok else "FAIL", dt.rows_end, len(uexp), len(uexp) - dt.rows_end))
    return ok, dt
