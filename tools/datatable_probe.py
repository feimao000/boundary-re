# datatable_probe.py -- 探测 DataTable 行格式（两种假设 + 诊断）
import struct, sys, io

def load_names(uasset):
    sys.path.insert(0, "tools")
    from uasset_parse import parse_summary, read_names
    A = open(uasset, "rb").read(); o = parse_summary(A)
    return read_names(A, o)

TYPE_EXTRA = {"StructProperty":8,"BoolProperty":-1,"ByteProperty":8,"ArrayProperty":8,
              "SetProperty":8,"MapProperty":16,"EnumProperty":8,"DelegateProperty":8}

def fname_at(b, names, i):
    if i+8 > len(b): raise EOFError
    a,c = struct.unpack_from("<ii", b, i)
    if not (0 <= a < len(names)): raise ValueError("idx %d" % a)
    return names[a], c

def probe_tags(b, names, start, count):
    """假设 A: [FName rowname][tags..None] x count"""
    i = start; rows = 0
    try:
        for _ in range(count):
            rn,_ = fname_at(b, names, i); i += 8
            rows += 1
            while True:
                nm,_ = fname_at(b, names, i); i += 8
                if nm == "None": break
                ty,_ = fname_at(b, names, i); i += 8
                size, arr = struct.unpack_from("<ii", b, i); i += 8
                if size < 0 or size > (1<<24): raise ValueError("size")
                ex = TYPE_EXTRA.get(ty, 0)
                if ex == -1: i += 1
                elif ex:
                    for _ in range(ex//8): fname_at(b, names, i); i += 8
                i += size
                if i > len(b): raise EOFError
    except Exception as e:
        return rows, i, str(e)
    return rows, i, "ok"

def probe_tmap(b, names, start, count):
    """假设 B: [FName rowname][int32 size][bytes] x count"""
    i = start; rows = 0
    try:
        for _ in range(count):
            rn,_ = fname_at(b, names, i); i += 8
            sz = struct.unpack_from("<i", b, i)[0]; i += 4
            if sz < 0 or sz > (1<<24): raise ValueError("size")
            i += sz; rows += 1
            if i > len(b): raise EOFError
    except Exception as e:
        return rows, i, str(e)
    return rows, i, "ok"

def main(uexp, uasset):
    b = open(uexp,"rb").read(); names = load_names(uasset)
    print("uexp=%d B, names=%d" % (len(b), len(names)))
    best = []
    for off in range(0, 4096):
        cnt = struct.unpack_from("<i", b, off)[0]
        if not (100 <= cnt <= 20000): continue
        for fn, label in ((probe_tags,"tags"),(probe_tmap,"tmap")):
            rows, end, err = fn(b, names, off+4, cnt)
            if rows > cnt*0.5:
                best.append((rows, off, cnt, label, end, err))
    best.sort(reverse=True)
    print("最佳尝试 (rows, off, cnt, 格式, 结束, 错误):")
    seen=set()
    for r in best[:12]:
        key=(r[1],r[3])
        if key in seen: continue
        seen.add(key)
        print("   rows=%-5d off=0x%-4X cnt=%-5d %-5s end=0x%-6X %s" % r)
if __name__=="__main__": main(sys.argv[1], sys.argv[2])
