#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""export_structure.py -- 全量「资产结构 JSON」导出 (自写 uasset 解析, 不依赖 umodel).

对 repak_content 里每个 .uasset:
  export/structure/<rel>.json = {
     game_path, cls, exports:[{index,name,class,outer,size}], imports:[{class,name}],
     widget_tree: (仅 WidgetBlueprint/Blueprint: 由 WidgetTree.RootWidget + 各 slot.Content 解析出的
                   {name,class,children:[...]} 树; 解析不到则 null),
     refs: {imports 里的对象引用列表(json 里 imports 已含)}
  }
WidgetBlueprint/Blueprint 的 UMG 树: widget 的 outer 是 WidgetTree 导出; 父子关系 = panel 的 slot
(slot 的 outer = panel) 的 `Content` 对象属性 → 子 widget。RootWidget 来自 WidgetTree 导出的
`RootWidget` 对象属性。属性 tag 解析只识别 ObjectProperty 的 4 字节 FPackageIndex, 其余按 Size 跳过。

输出 manifest: manifests/structure.tsv (game_path, cls, json, exports, imports, widgets, status)
"""
import csv
import json
import os
import struct
import sys

WORK = sys.argv[1] if len(sys.argv) > 1 else r"C:\Users\33735\Desktop\Daily\RE\out\assets_work"
CONTENT = os.path.join(WORK, "repak_content", "ProjectBoundary", "Content")
OUT = os.path.join(WORK, "export", "structure")

SLOT_CLASSES = {"CanvasPanelSlot", "HorizontalBoxSlot", "VerticalBoxSlot", "OverlaySlot", "BorderSlot",
                "SizeBoxSlot", "GridSlot", "UniformGridSlot", "ScrollBoxSlot", "VerticalBoxSlot",
                "WidgetSwitcherSlot", "SafeZoneSlot", "ScaleBoxSlot", "StackBoxSlot"}


class R:
    def __init__(self, d, p=0):
        self.d, self.p = d, p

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
    r = R(d)
    o = {"tag": r.u32()}
    if o["tag"] != 0x9E2A83C1:
        raise ValueError("bad magic")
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
    r.p += 8
    o["exp_count"] = r.i32()
    o["exp_offset"] = r.i32()
    o["imp_count"] = r.i32()
    o["imp_offset"] = r.i32()
    return o


def read_names(d, o):
    r = R(d, o["name_offset"])
    names = []
    for _ in range(o["name_count"]):
        names.append(r.fstr())
        r.p += 4
    return names


def read_imports(d, o, names):
    out = []
    for i in range(o["imp_count"]):
        p = o["imp_offset"] + i * 28
        ci, _ch, mi, _mh, oi, ni, _nh = struct.unpack_from("<7i", d, p)
        nm = lambda k: "None" if k == 0 else (names[k] if 0 <= k < len(names) else "?")
        out.append({"class": nm(mi), "name": nm(ni), "outer": oi})
    return out


def read_exports(d, o, names):
    out = []
    for i in range(o["exp_count"]):
        p = o["exp_offset"] + i * 104
        cls, sup, tpl, outr, nidx, nnum = struct.unpack_from("<6i", d, p)
        size, off = struct.unpack_from("<qq", d, p + 28)
        out.append({"class_raw": cls, "outer_raw": outr,
                    "name": names[nidx] if 0 <= nidx < len(names) else "?",
                    "size": size, "off": off})
    return out


def parse_object_ref(seg, want):
    """从 export serial 的 tagged properties 里取名为 want 的 ObjectProperty 的 FPackageIndex 值."""
    r = R(seg)
    found = None
    n = len(seg)
    while r.p + 16 <= n:
        name_i, name_n = r.i32(), r.i32()
        type_i, type_n = r.i32(), r.i32()
        if name_i == 0:  # None → 属性表结束
            break
        size = r.i32()
        arr = r.i32()
        # 名字不用字符串化: 我们只比较索引 (由调用方传入 name index)
        typ = type_i  # 名字索引; 用名字表在外部比较 too complex → 返回 (name_i, type_i, value_raw)
        # 类型相关头部 (UE4.27 FPropertyTag::Serialize, 顺序实测/源码核对):
        # StructProperty: StructName(8)+StructGuid(16); BoolProperty: BoolVal(1);
        # Byte/Enum: EnumName(8); Array/Set: InnerType(8); Map: InnerType(8)+ValueType(8);
        # 然后才是 HasPropertyGuid(1) [+16B guid]
        if typ == want["type_struct"]:
            r.p += 24
        elif typ == want["type_bool"]:
            r.p += 1
        elif typ in (want["type_byte"], want["type_enum"], want["type_array"], want["type_set"]):
            r.p += 8
        elif typ == want["type_map"]:
            r.p += 16
        hg = r.d[r.p]; r.p += 1
        if hg:
            r.p += 16
        val_start = r.p
        if name_i == want["name"] and typ == want["type_obj"] and size == 4:
            found = struct.unpack_from("<i", seg, val_start)[0]
        r.p = val_start + size
        # 若属性带 guid, guid 在 value 之后
        # (读取 hg 时已跳过前置; UE 4.27 中 guid 紧跟 has-guid 标记, 见 Texture 实测)
        if r.p > n:
            break
    return found


def build_widget_tree(exps, imports, segs, names):
    """返回嵌套树或 None."""
    if not names:
        return None
    nidx = {n: i for i, n in enumerate(names)}
    wb = "WidgetTree" in nidx
    if not wb:
        return None
    wt_idx = next((i for i, e in enumerate(exps) if e["class"] == "WidgetTree"), None)
    if wt_idx is None:
        return None
    type_obj = nidx.get("ObjectProperty")
    type_struct = nidx.get("StructProperty", -1)
    type_bool = nidx.get("BoolProperty", -1)
    type_byte = nidx.get("ByteProperty", -1)
    type_enum = nidx.get("EnumProperty", -1)
    type_array = nidx.get("ArrayProperty", -1)
    type_set = nidx.get("SetProperty", -1)
    type_map = nidx.get("MapProperty", -1)
    if type_obj is None:
        return None
    want = {"name": nidx.get("RootWidget"), "type_obj": type_obj, "type_struct": type_struct,
            "type_bool": type_bool, "type_byte": type_byte, "type_enum": type_enum,
            "type_array": type_array, "type_set": type_set, "type_map": type_map}
    # RootWidget: 从 WidgetTree 的 serial 取
    root = None
    if wt_idx is not None and segs[wt_idx]:
        v = parse_object_ref(segs[wt_idx], want)
        if v:
            if v > 0:
                root = v - 1
            elif v < 0:
                root = None  # import (rare)
    # slot.Content → child widget index
    content_map = {}   # slot export index -> child export index
    want2 = dict(want)
    want2["name"] = nidx.get("Content")

    def is_slot(cls):
        return cls in SLOT_CLASSES or cls.endswith("Slot")

    def is_widget(i):
        e = exps[i]
        c = e["class"]
        if c in ("WidgetTree", "WidgetBlueprintGeneratedClass", "Function") or c in ("WidgetBlueprint",):
            return False
        if is_slot(c) or c.startswith("MovieScene") or c.endswith("_GEN_VARIABLE") or c in ("CompiledData",):
            return False
        return True

    for i, e in enumerate(exps):
        if is_slot(e["class"]):
            v = parse_object_ref(segs[i], want2)
            if v and v > 0:
                content_map[i] = v - 1

    # parent: slot (outer=panel) with Content -> widget
    parent = {}
    for si, ci in content_map.items():
        outr = exps[si]["outer_raw"]
        if outr > 0:
            panel = outr - 1
            if 0 <= panel < len(exps) and is_widget(panel):
                parent[ci] = panel
    roots = []
    if root is not None and 0 <= root < len(exps) and is_widget(root):
        roots = [root]
    else:
        # fallback: 没 slot-parent 的 WidgetTree 直接子 widget
        for i, e in enumerate(exps):
            if is_widget(i) and e["outer_raw"] == wt_idx + 1 and i not in parent:
                roots.append(i)

    children = {}
    for ci, pi in parent.items():
        children.setdefault(pi, []).append(ci)

    def node(i, depth=0):
        if depth > 40:
            return {"name": exps[i]["name"], "class": exps[i]["class"]}
        out = {"name": exps[i]["name"], "class": exps[i]["class"]}
        ch = sorted(children.get(i, []), key=lambda k: exps[k]["name"])
        if ch:
            out["children"] = [node(c, depth + 1) for c in ch]
        return out

    return [node(r) for r in sorted(roots, key=lambda k: exps[k]["name"])]


def main():
    inv = list(csv.DictReader(open(os.path.join(WORK, "inventory_repak.tsv"), encoding="utf-8"), delimiter="\t"))
    os.makedirs(OUT, exist_ok=True)
    man = []
    for r in inv:
        rel = r["relpath"][:-7]
        gp = "/Game/" + rel
        p = os.path.join(CONTENT, r["relpath"])
        try:
            d = open(p, "rb").read()
            o = parse_summary(d)
            if o["ue4"] != 0:
                raise ValueError("versioned/old package (ue4=%d)" % o["ue4"])
            names = read_names(d, o)
            imps = read_imports(d, o, names)
            exps = read_exports(d, o, names)
            # 类名解析
            for e in exps:
                c = e["class_raw"]
                e["class"] = (imps[-c - 1]["name"] if c < 0 else ("" if c == 0 else "?"))
                e["class"] = e["class"].rsplit(".", 1)[-1]
            for e in exps:
                ou = e["outer_raw"]
                e["outer"] = ("None" if ou == 0 else (imps[-ou - 1]["name"] if ou < 0 else "#%d" % (ou - 1)))
            # uexp + 每个 export 的 serial 片段 (用于对象引用解析)
            ue = open(os.path.join(CONTENT, r["relpath"][:-7] + ".uexp"), "rb").read()
            ul = len(d)
            segs = []
            for e in exps:
                s = e["off"] - ul
                if s < 0 or s + e["size"] > len(ue):
                    segs.append(None)
                else:
                    segs.append(ue[s:s + e["size"]])
            wt = None
            if r["cls"] in ("WidgetBlueprint", "Blueprint", "AnimBlueprint", "ControlRigBlueprint"):
                try:
                    wt = build_widget_tree(exps, imps, segs, names)
                except Exception:  # noqa: BLE001
                    wt = None
            doc = {
                "game_path": gp, "cls": r["cls"], "uasset_bytes": len(d), "uexp_bytes": len(ue),
                "exports": [{"index": i, "name": e["name"], "class": e["class"], "outer": e["outer"],
                             "size": e["size"]} for i, e in enumerate(exps)],
                "imports": [{"class": x["class"], "name": x["name"]} for x in imps],
            }
            if wt is not None:
                doc["widget_tree"] = wt

            def count_widgets(nodes):
                n = 0
                for x in nodes:
                    n += 1 + count_widgets(x.get("children", []))
                return n

            jrel = "export/structure/" + rel + ".json"
            jp = os.path.join(WORK, jrel.replace("/", os.sep))
            os.makedirs(os.path.dirname(jp), exist_ok=True)
            with open(jp, "w", encoding="utf-8") as f:
                json.dump(doc, f, ensure_ascii=False, separators=(",", ":"))
            man.append({"game_path": gp, "cls": r["cls"], "json": jrel, "exports": len(exps),
                        "imports": len(imps), "widgets": count_widgets(wt) if wt else "",
                        "status": "ok"})
        except Exception as e:  # noqa: BLE001
            man.append({"game_path": gp, "cls": r["cls"], "json": "", "exports": "", "imports": "",
                        "widgets": "", "status": "fail", "err": "%s: %s" % (type(e).__name__, e)})
    dst = os.path.join(WORK, "manifests", "structure.tsv")
    cols = ["game_path", "cls", "json", "exports", "imports", "widgets", "status", "err"]
    with open(dst, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t", extrasaction="ignore")
        w.writeheader()
        w.writerows(man)
    ok = sum(1 for x in man if x["status"] == "ok")
    wcount = sum(int(x["widgets"]) for x in man if x.get("widgets"))
    print("structure: packages=%d ok=%d fail=%d widget_nodes=%d -> %s" % (len(man), ok, len(man) - ok, wcount, dst))


if __name__ == "__main__":
    main()
