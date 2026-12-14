#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# datatable.py -- UE4.27 UDataTable 读取/写回（实测格式）
#
# 格式（boundary 实测）:
#   [属性标签...][None] [int32 pad=0] [int32 rowCount]
#   row := [FName rowName][tag...][None]
#   tag := [FName name][FName type][i32 size][i32 arrayIndex]
#          [类型附加][1 字节 bHasGuid][16 字节 Guid 若 StructProperty]
#          [value size 字节]
#   类型附加: StructProperty:+8(structName)  EnumProperty:+8(enumName)
#             ByteProperty:+8(enumName)    ArrayProperty:+8(inner)
#             MapProperty:+16              BoolProperty: 见下
import struct

EXTRA = {"StructProperty": 8, "EnumProperty": 8, "ByteProperty": 8,
         "ArrayProperty": 8, "SetProperty": 8, "MapProperty": 16,
         "DelegateProperty": 8}

class FName:
    __slots__ = ("idx", "num")
    def __init__(self, idx, num): self.idx, self.num = idx, num
    def __repr__(self): return "FName(%d,%d)" % (self.idx, self.num)

class Tag:
    __slots__ = ("name", "type", "size", "array_index", "extra", "value_off", "has_guid", "guid")
    def __init__(self):
        self.name = self.type = None
        self.size = self.array_index = 0
        self.extra = None
        self.value_off = 0
        self.has_guid = 0
        self.guid = b""

class DataTable:
    def __init__(self, uasset_bytes, uexp_bytes, names):
        self.A = uasset_bytes; self.U = uexp_bytes; self.names = names
        self.data_start = 0; self.rows = []   # [(FName rowName, [Tag])]

    def fname(self, i):
        idx, num = struct.unpack_from("<ii", self.U, i)
        if not (0 <= idx < len(self.names)):
            raise ValueError("bad name index %d @0x%X" % (idx, i))
        return FName(idx, num), i + 8

    def name_str(self, fn):
        s = self.names[fn.idx]
        return s if fn.num == 0 else "%s_%d" % (s, fn.num - 1)

    def read_tag(self, i):
        t = Tag()
        t.name, i = self.fname(i)
        t.type, i = self.fname(i)
        t.size, t.array_index = struct.unpack_from("<ii", self.U, i); i += 8
        ty = self.name_str(t.type)
        ex = EXTRA.get(ty, 0)
        if ty == "BoolProperty":
            i += 1                          # BoolVal 内联在标签里
        elif ex:
            t.extra, i = self.fname(i)
            if ex > 8:
                _x, i = self.fname(i)      # MapProperty 的 value type
        # 1 字节 bHasGuid
        t.has_guid = self.U[i]; i += 1
        if t.has_guid:
            t.guid = self.U[i:i+16]; i += 16
        # 实测: StructProperty 即使 has_guid=0 也带 16 字节
        if ty == "StructProperty" and not t.has_guid:
            t.guid = self.U[i:i+16]; i += 16
        t.value_off = i
        i += t.size
        return t, i

    def read_tag_list(self, i):
        out = []
        while True:
            idx, _ = struct.unpack_from("<ii", self.U, i)
            if 0 <= idx < len(self.names) and self.names[idx] == "None":
                return out, i + 8
            t, i = self.read_tag(i)
            out.append(t)

    def parse(self):
        # 顶层属性标签
        i = 0
        self.top_tags, i = self.read_tag_list(i)
        self.pad, self.row_count = struct.unpack_from("<ii", self.U, i); i += 8
        self.rows_start = i
        for _ in range(self.row_count):
            rn, i = self.fname(i)
            tags, i = self.read_tag_list(i)
            self.rows.append((rn, tags))
        self.rows_end = i
        self.uasset_len = len(self.A)
        return self

    def dump(self, limit=3):
        print("pad=%d 行数=%d 行区 0x%X..0x%X uexp=%d 剩余=%d" %
              (self.pad, self.row_count, self.rows_start, self.rows_end,
               len(self.U), len(self.U) - self.rows_end))
        for rn, tags in self.rows[:limit]:
            print("  %-16r %s" % (self.name_str(rn),
                  ", ".join("%s/%s(sz=%d)" % (self.name_str(t.name), self.name_str(t.type), t.size) for t in tags)))

def load(uasset_path, uexp_path):
    import sys, os
    sys.path.insert(0, "tools")
    from uasset_parse import parse_summary, read_names
    A = open(uasset_path, "rb").read()
    U = open(uexp_path, "rb").read()
    o = parse_summary(A)
    names = read_names(A, o)
    return DataTable(A, U, names).parse()

if __name__ == "__main__":
    import sys
    dt = load(sys.argv[1], sys.argv[2])
    dt.dump(int(sys.argv[3]) if len(sys.argv) > 3 else 3)
