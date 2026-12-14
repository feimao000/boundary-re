# datatable_parse.py -- UE4 UDataTable 行序列化解析（穷举起始偏移 + 格式假设）
import struct, sys, io, json

def load_names(uasset):
    sys.path.insert(0, "tools")
    from uasset_parse import parse_summary, read_names
    A = open(uasset, "rb").read()
    o = parse_summary(A)
    return read_names(A, o)

TYPE_EXTRA = {
    "StructProperty": 8, "BoolProperty": -1, "ByteProperty": 8,
    "ArrayProperty": 8, "SetProperty": 8, "MapProperty": 16,
    "EnumProperty": 8, "DelegateProperty": 8,
}

class P:
    def __init__(self, buf, names):
        self.b = buf; self.n = names; self.i = 0
    def fname(self):
        if self.i + 8 > len(self.b): raise EOFError
        a, c = struct.unpack_from("<ii", self.b, self.i); self.i += 8
        if not (0 <= a < len(self.n)): raise ValueError("bad name idx %d @0x%X" % (a, self.i-8))
        return self.n[a], c
    def tag(self):
        name, _ = self.fname()
        if name == "None": return None
        ty, _ = self.fname()
        size, arr = struct.unpack_from("<ii", self.b, self.i); self.i += 8
        if size < 0 or size > (1 << 24):
            raise ValueError("bad size %d @0x%X" % (size, self.i-8))
        ex = TYPE_EXTRA.get(ty, 0)
        if ex == -1:      # BoolProperty: 1 byte value, size==0
            self.i += 1
        elif ex:
            for _ in range(ex // 8):
                self.fname()
        start = self.i
        self.i += size
        if self.i > len(self.b): raise EOFError("tag value past end")
        return (name, ty, size, arr, start)

def try_parse(uexp_path, uasset_path):
    b = open(uexp_path, "rb").read()
    names = load_names(uasset_path)
    good = []
    for off in range(0, 512):
        if off + 8 > len(b): break
        cnt = struct.unpack_from("<i", b, off)[0]
        if not (0 < cnt < 200000): continue
        p = P(b, names); p.i = off + 4
        ok = True; rows = 0
        try:
            for _ in range(cnt):
                rn, _num = p.fname()
                rows += 1
                while True:
                    t = p.tag()
                    if t is None: break
            # 期望恰好到末尾（允许 0..8 字节填充）
            if len(b) - p.i <= 8:
                good.append((off, cnt, rows, p.i, len(b)))
        except Exception:
            continue
        if len(good) >= 8: break
    return good

if __name__ == "__main__":
    for w in try_parse(sys.argv[1], sys.argv[2]):
        print("起始偏移=0x%X 行数=%d 解析行=%d 结束=0x%X 文件=%d" % w)
