#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""material_refs.py -- 材质 → 父材质/贴图 引用表 (给 levels 重连材质/贴图用).

来源 (两路, 合并):
  A. umodel 的 .props.txt (export/material/**): MIC 的 Parent / TextureParameterValues,
     Material 的 ReferencedTextures / CachedExpressionData 参数名 → 精确参数名+对象路径.
  B. uasset import 表 (自己解析): 对象 import 的 class + outer 链 → 完整对象路径;
     用于 props 缺失的材质 (空参数材质 / MaterialFunction / 空贴图 MIC) 兜底, 也用于交叉校验.
  并通过 Parent 链做闭包: textures_all = 自身 ∪ 父材质 ∪ 祖父 ... (深度<=6).

输出 (RE/out/assets_work/manifests/):
  materials.tsv             material_path, cls, parent, n_textures, textures, textures_all,
                            props_status, mat_status, sources
  material_texture_refs.tsv material_path, source, param, texture_path, texture_png, texture_exported
  material_edges.tsv        material_path, parent_path, parent_in_table
用法: python tools/assets/material_refs.py   (纯默认路径; 可 --work 覆盖)
"""
import argparse
import csv
import os
import re
import sys

import _paths

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.abspath(os.path.join(HERE, "..")))
from uasset_parse import parse_summary, read_names, read_imports  # noqa: E402

MAT_CLASSES = {"Material", "MaterialInstanceConstant", "MaterialFunction", "MaterialParameterCollection",
               "PBCustomMaterialAsset", "PBWeaponPartSkin_Material", "PBJetpackSkin_Material",
               "PBMeleeWeaponSkin_Material"}
TEX_CLASSES = {"Texture2D", "TextureCube", "VolumeTexture", "TextureRenderTarget2D", "TextureRenderTargetCube",
               "MediaTexture", "LightMapTexture2D", "TextureLightProfile", "ShadowMapTexture2D"}
PARENT_CLASSES = {"Material", "MaterialInstanceConstant", "MaterialFunction"}

RE_OBJ = re.compile(r"(\w+)'([^']+)'")


def norm_obj(p):
    """'/Game/A/B.B' -> '/Game/A/B' ; 非 /Game|/Engine 开头则原样返回."""
    if not p:
        return p
    if "." in p.rsplit("/", 1)[-1]:
        p = p.rsplit(".", 1)[0]
    return p


def resolve_import(imps, i, depth=0):
    if i < 0 or i >= len(imps) or depth > 8:
        return ""
    cp, cn, oi, on = imps[i]
    if oi == 0:
        return on
    if oi < 0:
        parent = resolve_import(imps, -oi - 1, depth + 1)
        if not parent:
            return on
        if on and on not in parent:
            return parent + "." + on
        return parent
    return on


def resolve_import_path(imps, i, names=None):
    """resolve_import + 兜底: 有些 import 的 outer 是 Package 'None' (实测 Mesh_St_GACIIIHelmet 的 knife)
    → 在 names 里找以 /<on> 结尾的包路径 (/Game/... 或 /Engine/...)."""
    p = resolve_import(imps, i)
    if (not p) or p.startswith("None.") or p == "None":
        on = imps[i][3] if 0 <= i < len(imps) else ""
        if names and on:
            cands = [n for n in names if (n.startswith("/Game/") or n.startswith("/Engine/"))
                     and n.rsplit("/", 1)[-1] == on]
            if cands:
                return cands[0]
    return p


def parse_props(text):
    """返回 parent, texparams[(name, path)], reftextures[path]"""
    parent = ""
    m = re.search(r"^Parent\s*=\s*(\w+)'([^']+)'", text, re.M)
    if m:
        parent = norm_obj(m.group(2))
    texparams = []
    for m in re.finditer(r"ParameterInfo\s*=\s*\{\s*Name=([^}\s]+)\s*\}\s*\r?\n\s*ParameterValue\s*=\s*(\w+)'([^']+)'", text):
        texparams.append((m.group(1), norm_obj(m.group(3))))
    refs = []
    for m in re.finditer(r"ReferencedTextures\[\d+\]\s*=\s*(\w+)'([^']+)'", text):
        refs.append(norm_obj(m.group(2)))
    return parent, texparams, refs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work", default="")
    args = ap.parse_args()
    W = _paths.assets_work(args.work)
    content = os.path.join(W, "repak_content", "ProjectBoundary", "Content")
    inv = list(csv.DictReader(open(os.path.join(W, "inventory_repak.tsv"), encoding="utf-8"), delimiter="\t"))
    mat_rows = {r["game_path"]: r for r in csv.DictReader(
        open(os.path.join(W, "manifests", "material.tsv"), encoding="utf-8"), delimiter="\t")}
    tex_rows = {r["game_path"]: r for r in csv.DictReader(
        open(os.path.join(W, "manifests", "texture.tsv"), encoding="utf-8"), delimiter="\t")}
    mat_exports = os.path.join(W, "export", "material")

    rows = [r for r in inv if r["cls"] in MAT_CLASSES]
    print("material packages:", len(rows))

    table = {}
    refs_long = []
    for r in rows:
        rel = r["relpath"][:-7]
        gp = "/Game/" + rel
        cls = r["cls"]
        parent = ""
        texp = []       # (param, tex)
        reft = []       # tex
        props_status = "none"
        pp = os.path.join(mat_exports, "Game", rel.replace("/", os.sep) + ".props.txt")
        if os.path.exists(pp):
            props_status = "ok"
            try:
                parent, texp, reft = parse_props(open(pp, encoding="utf-8", errors="replace").read())
            except Exception as e:  # noqa: BLE001
                props_status = "parse_err:" + str(e)[:60]
        # imports 兜底
        imp_tex, imp_par = [], []
        try:
            d = open(os.path.join(content, r["relpath"]), "rb").read()
            o = parse_summary(d)
            names = read_names(d, o)
            imps = read_imports(d, o, names)
            for i, (cp, cn, oi, on) in enumerate(imps):
                pth = resolve_import(imps, i)
                if cn in TEX_CLASSES and pth.startswith(("/Game/", "/Engine/")):
                    imp_tex.append(norm_obj(pth))
                elif cn in PARENT_CLASSES and not on.startswith("Default__") and on != cn \
                        and pth.startswith(("/Game/", "/Engine/")):
                    imp_par.append(norm_obj(pth))
        except Exception:  # noqa: BLE001
            pass
        own = []
        for name, t in texp:
            own.append(t)
            refs_long.append({"material_path": gp, "source": "TextureParameterValues", "param": name, "texture_path": t})
        for t in reft:
            own.append(t)
            refs_long.append({"material_path": gp, "source": "ReferencedTextures", "param": "", "texture_path": t})
        if not own and imp_tex:
            for t in imp_tex:
                own.append(t)
                refs_long.append({"material_path": gp, "source": "import", "param": "", "texture_path": t})
        if not parent and imp_par:
            parent = imp_par[0]
        table[gp] = {"material_path": gp, "cls": cls, "parent": parent,
                     "own": list(dict.fromkeys(own)), "props_status": props_status,
                     "mat_status": (mat_rows.get(gp) or {}).get("status", "absent"),
                     "sources": ("props" if props_status == "ok" else "") + ("+imports" if imp_tex or imp_par else "")}

    # parent 闭包
    def closure(gp, depth=0, seen=None):
        if seen is None:
            seen = set()
        if gp in seen or depth > 6:
            return []
        seen.add(gp)
        t = table.get(gp)
        if not t:
            return []
        out = list(t["own"])
        if t["parent"]:
            out += closure(t["parent"], depth + 1, seen)
        return out

    out_rows = []
    edges = []
    for gp, t in table.items():
        alltex = list(dict.fromkeys(t["own"] + closure(t["parent"]) if t["parent"] else t["own"]))
        t["textures_all"] = alltex
        out_rows.append({"material_path": gp, "cls": t["cls"], "parent": t["parent"],
                         "n_textures": len(t["own"]), "textures": ";".join(t["own"]),
                         "textures_all": ";".join(alltex), "props_status": t["props_status"],
                         "mat_status": t["mat_status"], "sources": t["sources"]})
        edges.append({"material_path": gp, "parent_path": t["parent"],
                      "parent_in_table": "1" if t["parent"] in table else ("0" if t["parent"] else "")})
    # 长表加 texture_png / exported
    _seen = set()
    _dedup = []
    for x in refs_long:
        k = (x["material_path"], x["source"], x["param"], x["texture_path"])
        if k in _seen:
            continue
        _seen.add(k)
        _dedup.append(x)
    refs_long = _dedup
    for x in refs_long:
        tr = tex_rows.get(x["texture_path"])
        if tr and tr.get("status") == "ok" and tr.get("files"):
            f0 = tr["files"].split(";")[0]
            x["texture_png"] = "export/texture/" + f0 if not f0.startswith("export/") else f0
            x["texture_exported"] = "ok"
        else:
            x["texture_png"] = ""
            x["texture_exported"] = ("fail" if (tr and tr.get("status") == "fail") else "absent")

    md = os.path.join(W, "manifests")
    with open(os.path.join(md, "materials.tsv"), "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["material_path", "cls", "parent", "n_textures", "textures",
                                          "textures_all", "props_status", "mat_status", "sources"],
                           delimiter="\t")
        w.writeheader()
        w.writerows(sorted(out_rows, key=lambda x: x["material_path"]))
    with open(os.path.join(md, "material_texture_refs.tsv"), "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["material_path", "source", "param", "texture_path",
                                          "texture_png", "texture_exported"], delimiter="\t")
        w.writeheader()
        w.writerows(sorted(refs_long, key=lambda x: (x["material_path"], x["texture_path"], x["param"])))
    with open(os.path.join(md, "material_edges.tsv"), "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["material_path", "parent_path", "parent_in_table"], delimiter="\t")
        w.writeheader()
        w.writerows(edges)

    from collections import Counter
    print("materials.tsv:", len(out_rows), "with parent:", sum(1 for x in out_rows if x["parent"]),
          "with textures:", sum(1 for x in out_rows if x["n_textures"]),
          "props ok:", sum(1 for x in out_rows if x["props_status"] == "ok"))
    print("material_texture_refs.tsv:", len(refs_long),
          dict(Counter(x["texture_exported"] for x in refs_long)))
    print("material_edges.tsv:", len(edges))


if __name__ == "__main__":
    main()
