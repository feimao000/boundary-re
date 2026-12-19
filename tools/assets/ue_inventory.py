#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ue_inventory.py -- UE4.27 cooked .uasset+.uexp 全量资产清单扫描器.

只读 uasset 的摘要/名字表/导入表/导出表, 不碰 .uexp 载荷.
输出 TSV: pak, relpath, uasset_bytes, uexp_bytes, cls, exports, primary, export_names
  cls      = 导出[0] 的类名(由 ClassIndex -> 导入表 ObjectName 解析)
  primary  = 导出[0] 的对象名
  export_names = 前 8 个导出名, '|' 分隔

用法:
  python tools/assets/ue_inventory.py --assets DIR [--out TSV] [--jobs N]
DIR 是解包后的 Content 根(其下 pakchunk*/... 目录).
"""
import argparse
import csv
import os
import struct
import sys
import time
from concurrent.futures import ProcessPoolExecutor

STRIDE = 104  # cooked 4.27 FObjectExport 记录大小, 已实测 (= 4*4 + FName 8 + flags 4 + size 8 + off 8 + 尾 56)


class Reader:
    __slots__ = ("d", "p")

    def __init__(self, d, p=0):
        self.d = d
        self.p = p

    def i32(self):
        v = struct.unpack_from("<i", self.d, self.p)[0]
        self.p += 4
        return v

    def u32(self):
        v = struct.unpack_from("<I", self.d, self.p)[0]
        self.p += 4
        return v

    def fstr(self):
        n = self.i32()
        if n == 0:
            return ""
        if n > 0:
            s = self.d[self.p:self.p + n - 1].decode("utf-8", "replace")
            self.p += n
        else:
            n = -n
            s = self.d[self.p:self.p + 2 * n - 2].decode("utf-16le", "replace")
            self.p += 2 * n
        return s


def parse_summary(d):
    r = Reader(d)
    o = {}
    o["tag"] = r.u32()
    if o["tag"] != 0x9E2A83C1:
        raise ValueError("bad magic 0x%X" % o["tag"])
    o["legacy"] = r.i32()
    if o["legacy"] != 0:
        o["legacy_ue3"] = r.i32()
    o["ue4"] = r.i32()
    o["licensee"] = r.i32()
    if o["legacy"] != 0:
        cc = r.i32()
        r.p += cc * 20
    o["total_header"] = r.i32()
    o["folder"] = r.fstr()
    o["flags"] = r.u32()
    o["name_count"] = r.i32()
    o["name_offset"] = r.i32()
    o["gath_count"] = r.i32()
    o["gath_offset"] = r.i32()
    o["exp_count"] = r.i32()
    o["exp_offset"] = r.i32()
    o["imp_count"] = r.i32()
    o["imp_offset"] = r.i32()
    o["dep_offset"] = r.i32()
    o["thumb_offset"] = r.i32()
    o["guid"] = d[r.p:r.p + 16].hex()
    return o


def read_names(d, o):
    r = Reader(d, o["name_offset"])
    names = []
    for _ in range(o["name_count"]):
        names.append(r.fstr())
        r.p += 4  # name hash (case-preserving hash in 4.27)
    return names


def read_imports(d, o, names):
    """返回 [(class_package, class_name, outer, object_name)]"""
    out = []
    n = len(names)

    def nm(idx):
        if idx == 0:
            return "None"
        if idx < 0:
            return "<imp %d>" % (-idx - 1)
        return names[idx] if idx < n else "<bad %d>" % idx

    for i in range(o["imp_count"]):
        p = o["imp_offset"] + i * 28
        ci, _ch, mi, _mh, oi, ni, _nh = struct.unpack_from("<7i", d, p)
        out.append((nm(ci), nm(mi), oi, nm(ni)))
    return out


def read_exports(d, o, names):
    out = []
    n = len(names)
    for i in range(o["exp_count"]):
        p = o["exp_offset"] + i * STRIDE
        cls, sup, tpl, outr, nidx, nnum = struct.unpack_from("<6i", d, p)
        flags, = struct.unpack_from("<I", d, p + 24)
        size, off = struct.unpack_from("<qq", d, p + 28)
        nm = names[nidx] if 0 <= nidx < n else "<bad %d>" % nidx
        out.append((cls, sup, tpl, outr, nm, flags, size, off))
    return out


def scan_one(path):
    try:
        with open(path, "rb") as f:
            d = f.read()
        o = parse_summary(d)
        if o["ue4"] not in (0,) and o["legacy"] != -7:
            # 老版本(非 unversioned)包: 头/名字表布局不同, 仅记录版本, 不按 4.27 布局解析.
            return {"ok": True, "cls": "<legacy-ue4-%d>" % o["ue4"], "primary": "",
                    "exports": -1, "exports_names": "", "classes": "", "imports": -1,
                    "names": -1, "ue4": o["ue4"], "flags": "0x%X" % o["flags"], "exp_span": -1}
        names = read_names(d, o)
        imps = read_imports(d, o, names)
        exps = read_exports(d, o, names)

        def cls_name(cidx):
            if cidx < 0:
                k = -cidx - 1
                return imps[k][3] if 0 <= k < len(imps) else "<imp %d>" % k
            if cidx > 0:
                k = cidx - 1
                return exps[k][4] if 0 <= k < len(exps) else "<exp %d>" % k
            return "Class"

        # 该类资产的主导出 = 与包名(文件名)同名的导出; 找不到再退回"非子对象"导出的第一个.
        # (StaticMesh 包导出顺序是 BodySetup/NavCollision/.../Mesh_<name>, 导出[0] 不是主资产.)
        base = os.path.splitext(os.path.basename(path))[0].lower()
        sub = {"BodySetup", "NavCollision", "StaticMeshSocket", "RB_BodySetup"}
        all_cls = [cls_name(e[0]) for e in exps]
        # 只取最后一个 '.' 之后的类名
        all_cls = [c.rsplit(".", 1)[-1] for c in all_cls]
        # 蓝图包: 含 *BlueprintGeneratedClass 导出 → 归类为 Blueprint / WidgetBlueprint 等
        BP_MAP = {
            "WidgetBlueprintGeneratedClass": "WidgetBlueprint",
            "AnimBlueprintGeneratedClass": "AnimBlueprint",
            "ControlRigBlueprintGeneratedClass": "ControlRigBlueprint",
            "BlueprintGeneratedClass": "Blueprint",
        }
        bp_cls = ""
        for k in ("WidgetBlueprintGeneratedClass", "AnimBlueprintGeneratedClass",
                  "ControlRigBlueprintGeneratedClass", "BlueprintGeneratedClass"):
            if k in all_cls:
                bp_cls = BP_MAP[k]
                break
        if bp_cls:
            # 仍按类名找主导出名(生成类 <Name>_C 或导出[0]); 类名归为 bp_cls
            main = next((e for e in exps if all_cls[exps.index(e)] ==
                         ("WidgetBlueprintGeneratedClass" if bp_cls == "WidgetBlueprint" else
                          "AnimBlueprintGeneratedClass" if bp_cls == "AnimBlueprint" else
                          "ControlRigBlueprintGeneratedClass" if bp_cls == "ControlRigBlueprint" else
                          "BlueprintGeneratedClass")), exps[0] if exps else None)
            return {
                "ok": True, "cls": bp_cls, "primary": main[4] if main else "",
                "exports": len(exps), "exports_names": "|".join(e[4] for e in exps[:8]),
                "classes": "|".join(dict.fromkeys(all_cls)), "imports": len(imps),
                "names": len(names), "ue4": o["ue4"], "flags": "0x%X" % o["flags"],
                "exp_span": (max(e[7] + e[6] for e in exps) - len(d)) if exps else 0,
            }
        pick = 0
        for i, e in enumerate(exps):
            if e[4].lower() == base:
                pick = i
                break
        else:
            for i, e in enumerate(exps):
                if all_cls[i] not in sub:
                    pick = i
                    break
        # BP 包: 第一个导出通常是 BlueprintGeneratedClass, 它自身的类通过 ClassIndex 解析
        if exps and exps[0][4].lower() == base and all_cls[0] in ("BlueprintGeneratedClass", "WidgetBlueprintGeneratedClass"):
            # 保留 generated class 类名, 另记 asset 类 = ClassIndex 指向的导入(Blueprint / WidgetBlueprint)?
            pass
        primary_cls = all_cls[pick] if exps else "<no-export>"
        primary = exps[pick][4] if exps else ""
        # 实测: handoff 的 .uexp = 53 字节头 + 导出数据; 导出 SerialOffset 是相对 uasset 末端的.
        exp_span = (max(e[7] + e[6] for e in exps) - len(d)) if exps else 0
        return {
            "ok": True,
            "cls": primary_cls,
            "primary": primary,
            "exports": len(exps),
            "exports_names": "|".join(e[4] for e in exps[:8]),
            "classes": "|".join(dict.fromkeys(all_cls)),
            "imports": len(imps),
            "names": len(names),
            "ue4": o["ue4"],
            "flags": "0x%X" % o["flags"],
            "exp_span": exp_span,
        }
    except Exception as e:  # noqa: BLE001 - report and continue
        return {"ok": False, "err": "%s: %s" % (type(e).__name__, e)}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--assets", required=True, help="解包后的 Content 根目录 (包含 pakchunk*)")
    ap.add_argument("--out", default="", help="输出 TSV (默认 stdout)")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 4) // 2))
    args = ap.parse_args()

    assets = os.path.abspath(args.assets)
    pairs = []  # (pak, relpath)
    for root, dirs, files in os.walk(assets):
        dirs.sort()
        for fn in sorted(files):
            if fn.endswith(".uasset"):
                full = os.path.join(root, fn)
                rel = os.path.relpath(full, assets).replace("\\", "/")
                pak = rel.split("/", 1)[0]
                pairs.append((pak, rel, full))
    t0 = time.time()
    rows = []
    with ProcessPoolExecutor(max_workers=args.jobs) as ex:
        for (pak, rel, full), r in zip(pairs, ex.map(scan_one, [p[2] for p in pairs], chunksize=64)):
            uexp = os.path.splitext(full)[0] + ".uexp"
            ubytes = os.path.getsize(full)
            ebytes = os.path.getsize(uexp) if os.path.exists(uexp) else -1
            rows.append({
                "pak": pak,
                "relpath": rel,
                "uasset_bytes": ubytes,
                "uexp_bytes": ebytes,
                "prefix": (ebytes - r["exp_span"]) if r.get("ok") and r.get("exp_span", -1) >= 0 else "",
                **r,
            })

    out = args.out or os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "out", "assets_work", "inventory.tsv")
    os.makedirs(os.path.dirname(os.path.abspath(out)) or ".", exist_ok=True)
    cols = ["pak", "relpath", "uasset_bytes", "uexp_bytes", "ok", "cls", "primary", "exports",
            "exports_names", "classes", "imports", "names", "ue4", "flags", "prefix", "err"]
    with open(out, "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t", extrasaction="ignore")
        w.writeheader()
        for r in rows:
            w.writerow(r)

    ok = [r for r in rows if r["ok"]]
    bad = [r for r in rows if not r["ok"]]
    from collections import Counter
    print("scanned=%d ok=%d bad=%d elapsed=%.1fs -> %s" % (len(rows), len(ok), len(bad), time.time() - t0, out))
    for c, n in Counter(r["cls"] for r in ok).most_common():
        print("  %-36s %d" % (c, n))
    if bad:
        print("FAILED (first 10):")
        for r in bad[:10]:
            print("  ", r["relpath"], r["err"])


if __name__ == "__main__":
    main()
