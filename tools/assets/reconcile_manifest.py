#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""reconcile_manifest.py -- 按实际落盘的导出产物重建 umodel 导出 manifest.

umodel 的产物命名: 主模型/贴图直接落在 out/<pkg相对路径>.gltf 或 out/<pkg目录>/<MeshName>.gltf;
另外 umodel 会把被引用到的材质/贴图作为 sidecar 一并导出 (.mat/.props.txt/.tga/.hdr)。
本脚本不重跑 umodel, 只从产物反推每个包的状态, 用于修正 manifest。

用法: python tools/assets/reconcile_manifest.py --work <assets_work> --kind mesh
"""
import argparse
import csv
import os

import _paths

KINDS = {
    "mesh": ["StaticMesh"],
    "skeletal": ["SkeletalMesh"],
    "anim": ["AnimSequence"],
    "texture": ["Texture2D", "LightMapTexture2D", "TextureCube", "VolumeTexture", "TextureRenderTarget2D"],
    "sound": ["SoundWave"],
    "material": ["Material", "MaterialInstanceConstant", "MaterialFunction", "MaterialParameterCollection"],
}
EXTS = {"mesh": [".gltf"], "skeletal": [".gltf"], "anim": [".psa", ".gltf"], "texture": [".png", ".hdr"], "sound": [".wav", ".ogg", ".adpcm", ".xma", ".at9", ".wem", ".raw"], "material": [".mat"]}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work", default="", help="assets_work 目录 (默认 $PBASSETS_WORK 或 <RE_ROOT>/out/assets_work)")
    ap.add_argument("--kind", required=True, choices=list(KINDS))
    ap.add_argument("--inventory", default="")
    ap.add_argument("--out-subdir", default="")
    args = ap.parse_args()
    args.work = _paths.assets_work(args.work)
    inv = args.inventory or os.path.join(args.work, "inventory_repak.tsv")
    rows = list(csv.DictReader(open(inv, encoding="utf-8"), delimiter="\t"))
    classes = set(KINDS[args.kind])
    todo = [r for r in rows if r.get("cls") in classes]
    out_root = os.path.join(args.work, "export", args.out_subdir or args.kind)
    cols = ["game_path", "kind", "cls", "primary", "relpath", "status", "bytes", "nfiles", "files"]

    # 索引 out_root 下所有文件 (大小写不敏感: umodel 输出使用导出名的大小写)
    by_rel = {}
    by_lower = {}
    if os.path.isdir(out_root):
        for root, dirs, files in os.walk(out_root):
            for fn in files:
                fp = os.path.join(root, fn)
                rel = os.path.relpath(fp, out_root).replace("\\", "/")
                by_rel[rel] = fp
                by_lower[rel.lower()] = rel

    used = set()
    res = []
    for r in todo:
        rel = r["relpath"][:-7]
        primary = r.get("primary", "")
        rdir = rel.rsplit("/", 1)[0] if "/" in rel else ""
        base = rel.rsplit("/", 1)[-1]
        cands = []
        for ext in EXTS[args.kind]:
            for pre in ("", "Game/"):  # pak-direct 模式输出带 Game/ 前缀
                # 形式1: out/<rel>.<ext>  (贴图/声音; 或 mesh 名 == 包名)
                cands.append(pre + rel + ext)
                # 形式2: out/<rel>/<primary>.<ext>
                if primary:
                    cands.append(pre + rel + "/" + primary + ext)
                # 形式3: out/<rel>/<basename>.<ext>
                cands.append(pre + rel + "/" + base + ext)
                # 形式4: 与包同目录 out/<dir>/<primary>.<ext> (导出名大小写/后缀与包名不同)
                if primary:
                    cands.append(pre + (rdir + "/" if rdir else "") + primary + ext)
        cands = list(dict.fromkeys(c if c in by_rel else by_lower[c.lower()] for c in cands
                                   if c in by_rel or c.lower() in by_lower))
        if not cands:
            # 兜底1: L10N 重定向 — umodel 把非 L10N 包导出到了 L10N/<lang>/<rel>.<ext>
            #   (例: 加载 Environments/MeshDecal/Tex_X 实际输出到 Game/L10N/zh/Environments/MeshDecal/Tex_X.png)
            for ext in EXTS[args.kind]:
                suffix = ("/" + rel + ext).lower()
                hs = [k for k in by_lower if k.endswith(suffix)]
                if hs:
                    cands.extend(by_lower[k] for k in sorted(hs))
        if not cands:
            # 兜底2: TextureCube 等 ↗ 多文件输出: out/Game/<rel>/Side_0.hdr ...
            pref = ("game/" + rel + "/").lower()
            hs = sorted(k for k in by_lower if k.startswith(pref)
                        and os.path.splitext(k)[1] in EXTS[args.kind])
            cands.extend(by_lower[k] for k in hs)
        mainfiles = list(cands)
        for c in cands:  # .gltf 附带 .bin
            if c.endswith(".gltf"):
                b = c[:-5] + ".bin"
                if b in by_rel:
                    mainfiles.append(b)
        if mainfiles:
            for c in mainfiles:
                used.add(c)
            res.append({
                "game_path": "/Game/" + rel, "kind": args.kind, "cls": r["cls"],
                "primary": primary, "relpath": r["relpath"], "status": "ok",
                "bytes": sum(os.path.getsize(by_rel[c]) for c in mainfiles),
                "nfiles": len(mainfiles), "files": ";".join(mainfiles),
            })
        else:
            res.append({
                "game_path": "/Game/" + rel, "kind": args.kind, "cls": r["cls"],
                "primary": primary, "relpath": r["relpath"], "status": "fail",
                "bytes": 0, "nfiles": 0, "files": "",
            })

    man = os.path.join(args.work, "manifests", args.kind + ".tsv")
    os.makedirs(os.path.dirname(man), exist_ok=True)
    with open(man, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t", extrasaction="ignore")
        w.writeheader()
        for x in res:
            w.writerow(x)
    ok = sum(1 for x in res if x["status"] == "ok")
    print("kind=%s packages=%d ok=%d fail=%d -> %s" % (args.kind, len(res), ok, len(res) - ok, man))

    # sidecar: mesh 导出顺带产出的材质/贴图
    from collections import Counter
    side = [k for k in by_rel if k not in used]
    c = Counter(os.path.splitext(k)[1].lower() for k in side)
    print("sidecar files=%d  by_ext=%s" % (len(side), dict(c.most_common(8))))
    for x in [y for y in res if y["status"] == "fail"][:12]:
        print("  FAIL", x["relpath"], "primary=", x["primary"])


if __name__ == "__main__":
    main()
