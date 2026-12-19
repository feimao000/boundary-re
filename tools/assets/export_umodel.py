#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""export_umodel.py -- 用 UEViewer(umodel) 批量把标准 UE4.27 cooked 包导出成开放格式.

输入: inventory.tsv (tools/assets/ue_inventory.py 生成) + repak 解包出的标准 Content 树.
按类选择包 -> 并行调用 umodel -> 每个包一行写入 manifest TSV (可断点续跑: 已有 status=ok 的跳过).

类别/参数:
  texture     -> -png            输出: out/<rel>.png
  mesh        -> -gltf           输出: out/<rel>/<MeshName>.gltf (+ .bin)
  skeletal    -> -gltf           输出: out/<rel>/<MeshName>.gltf (+ .bin)
  anim        -> -psa            输出: out/<rel>/<AnimName>.psa (umodel 对 AnimSequence 批导出)
  sound       -> -sounds         输出: out/<rel>.wav
  all         -> 依次处理 texture,mesh,skeletal,anim,sound

用法:
  python tools/assets/export_umodel.py --content <repak Content 根> --work <assets_work> \
      --umodel <umodel_64.exe> --kind mesh [--classes StaticMesh] [--limit N] [--jobs 8]
"""
import argparse
import csv
import os
import re
import shutil
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor

import _paths

DEFAULT_CLASSES = {
    "texture": ["Texture2D", "LightMapTexture2D", "TextureCube", "VolumeTexture", "TextureRenderTarget2D"],
    "mesh": ["StaticMesh"],
    "skeletal": ["SkeletalMesh"],
    "anim": ["AnimSequence"],
    "sound": ["SoundWave"],
    "material": ["Material", "MaterialInstanceConstant", "MaterialFunction", "MaterialParameterCollection"],
}
FLAGS = {
    "texture": ["-png"],
    "mesh": ["-gltf"],
    "skeletal": ["-gltf"],
    "anim": [],  # AnimSequence 默认导出 .psa (+ .props.txt/.config); -gltf 不支持单独 AnimSequence
    "sound": ["-sounds"],
    "material": [],  # Material 默认导出 .mat + .props.txt
}
EXT = {"texture": ".png", "mesh": "", "skeletal": "", "anim": "", "sound": ".wav", "material": ".mat"}

LOCK = threading.Lock()


def tail_lines(s, n=2, w=240):
    lines = [x.strip() for x in (s or "").splitlines() if x.strip()]
    return " || ".join(x[:w] for x in lines[-n:])


def run_one(args, row, out_root, logs_dir):
    rel = row["relpath"][:-len(".uasset")]
    pkg = rel.replace("/", "\\")
    pkg_arg = rel  # umodel accepts forward slashes
    kind = args.kind
    cmd = [args.umodel, "-game=ue4.27", "-path=" + args.content,
           "-export"] + FLAGS[kind] + list(args.extra or []) + ["-out=" + out_root, "-nooverwrite", pkg_arg]
    t0 = time.time()
    try:
        p = subprocess.run(cmd, capture_output=True, timeout=args.timeout)
        out = (p.stdout or b"").decode("utf-8", "replace") + (p.stderr or b"").decode("utf-8", "replace")
        rc = p.returncode
    except subprocess.TimeoutExpired as e:
        out = "TIMEOUT after %ss" % args.timeout
        rc = -9
    dt = time.time() - t0
    ok = rc == 0 and ("Exported " in out or "Exporting" in out) and "ERROR" not in out.upper()
    # 1) 首选: 解析 umodel 日志里的 "Exporting <Class> <Name> to <path>" 行 (含 L10N 重定向后的真实输出路径)
    produced = []
    exported_paths = re.findall(r"^Exporting .+? to (.+?)\s*$", out, re.M)
    for pth in exported_paths:
        pth = pth.strip()
        if not os.path.isfile(pth):
            continue
        ext = os.path.splitext(pth)[1].lower()
        keep = ((kind == "texture" and ext in (".png", ".hdr"))
                or (kind == "sound" and ext in (".wav", ".ogg", ".adpcm", ".xma", ".at9", ".wem", ".raw"))
                or (kind == "anim" and ext == ".psa")
                or (kind == "material" and ext == ".mat")
                or (kind in ("mesh", "skeletal") and ext in (".gltf", ".bin")))
        if keep:
            produced.append((pth, os.path.getsize(pth)))
    # 2) 兜底: 按约定路径找
    for pre in ("", "Game/"):  # pak-direct 模式(-path=<paks>)下 umodel 输出带 Game/ 前缀
        cand = os.path.join(out_root, (pre + rel).replace("/", os.sep))
        if produced:
            break
        if kind == "texture" or kind == "sound":
            exts = ([".png", ".hdr", ".tga", ".dds"] if kind == "texture"
                    else [".wav", ".ogg", ".adpcm", ".xma", ".at9", ".wem", ".raw"])
            for ext in exts:
                f = cand + ext
                if os.path.exists(f) and os.path.getsize(f) > 0:
                    produced.append((f, os.path.getsize(f)))
        else:
            for mext in (".gltf", ".psa"):
                if os.path.isfile(cand + mext):
                    produced.append((cand + mext, os.path.getsize(cand + mext)))
                    if mext == ".gltf" and os.path.isfile(cand + ".bin"):
                        produced.append((cand + ".bin", os.path.getsize(cand + ".bin")))
            if os.path.isdir(cand):
                for fn in sorted(os.listdir(cand)):
                    fp = os.path.join(cand, fn)
                    if os.path.isfile(fp) and os.path.getsize(fp) > 0:
                        produced.append((fp, os.path.getsize(fp)))
    if produced:
        # 主产物(gltf/bin/png/hdr...) 只留主扩展; sidecar (tga/mat/props) 不算本包主产物
        main_ext = EXT[kind] if kind != "sound" else None
        main = [(f, s) for f, s in produced if (kind == "texture" and os.path.splitext(f)[1].lower() in (".png", ".hdr"))
                or (kind == "sound" and os.path.splitext(f)[1].lower() in (".wav", ".ogg", ".adpcm", ".xma", ".at9", ".wem", ".raw"))
                or (kind == "material" and f.endswith(".mat"))
                or (kind not in ("texture", "sound") and (f.endswith(".gltf") or f.endswith(".bin") or f.endswith(".psa")))]
        produced = main or produced
    ok = bool(produced) and rc == 0
    if not ok or args.verbose:
        # 失败包保留日志尾部
        lp = os.path.join(logs_dir, rel.replace("/", "_") + ".log")
        os.makedirs(logs_dir, exist_ok=True)
        with open(lp, "w", encoding="utf-8") as f:
            f.write(out[-4000:])
    files = ";".join(os.path.relpath(f, out_root).replace("\\", "/") for f, _ in produced)
    total = sum(s for _, s in produced)
    return {
        "game_path": "/Game/" + rel,
        "kind": kind,
        "cls": row.get("cls", ""),
        "relpath": row["relpath"],
        "status": "ok" if ok else "fail",
        "rc": rc,
        "secs": "%.1f" % dt,
        "bytes": total,
        "nfiles": len(produced),
        "files": files,
        "log": "" if ok else tail_lines(out, 3),
    }


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--content", default="", help="umodel -path: repak Content 根 或 paks 目录 (默认 <work>/paks_clean 若存在, 否则 <work>/repak_content/ProjectBoundary/Content)")
    ap.add_argument("--work", default="", help="assets_work 目录 (输出 export/ 与 manifests/; 默认 $PBASSETS_WORK 或 <RE_ROOT>/out/assets_work)")
    ap.add_argument("--umodel", default="", help="umodel_64.exe (默认 $UMODEL_EXE 或 <RE_ROOT>/thirdparty/umodel/umodel_64.exe)")
    ap.add_argument("--kind", required=True, choices=["texture", "mesh", "skeletal", "anim", "sound", "material"])
    ap.add_argument("--classes", default="", help="逗号分隔类名; 缺省用类别默认")
    ap.add_argument("--inventory", default="")
    ap.add_argument("--out-subdir", default="", help="导出输出到 work/export/<out-subdir>, 缺省 = kind")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--timeout", type=int, default=300)
    ap.add_argument("--retry-fail", action="store_true", help="重跑之前 status=fail 的项")
    ap.add_argument("--verbose", action="store_true")
    ap.add_argument("--only", default="", help="只处理 relpath 含该子串的包")
    ap.add_argument("--extra", action="append", default=[], help="额外 umodel 参数, 可多次; 如 --extra=-aes=0x<key>")
    args = ap.parse_args()

    args.work = _paths.assets_work(args.work)
    args.umodel = args.umodel or _paths.umodel_exe()
    if not args.content:
        _p = os.path.join(args.work, "paks_clean")
        if os.path.isdir(_p):
            args.content = _p
        else:
            args.content = os.path.join(args.work, "repak_content", "ProjectBoundary", "Content")
    inv = args.inventory or os.path.join(args.work, "inventory_repak.tsv")
    rows = list(csv.DictReader(open(inv, encoding="utf-8"), delimiter="\t"))
    classes = set((args.classes.split(",") if args.classes else DEFAULT_CLASSES[args.kind]))
    todo = [r for r in rows if r.get("cls") in classes]
    if args.only:
        todo = [r for r in todo if args.only in r["relpath"]]
    if args.limit:
        todo = todo[:args.limit]

    kind = args.kind
    out_sub = args.out_subdir or kind
    out_root = os.path.join(args.work, "export", out_sub)
    os.makedirs(out_root, exist_ok=True)
    man_dir = os.path.join(args.work, "manifests")
    os.makedirs(man_dir, exist_ok=True)
    man = os.path.join(man_dir, kind + ".tsv")
    logs_dir = os.path.join(args.work, "logs", "umodel_" + kind)

    cols = ["game_path", "kind", "cls", "relpath", "status", "rc", "secs", "bytes", "nfiles", "files", "log"]
    done = {}
    if os.path.exists(man):
        for r in csv.DictReader(open(man, encoding="utf-8"), delimiter="\t"):
            done[r["relpath"]] = r
    todo = [r for r in todo if (r["relpath"] not in done) or (args.retry_fail and done[r["relpath"]]["status"] != "ok")]
    print("kind=%s total=%d to_do=%d (already_done=%d)" % (kind, len(done), len(todo), len(done) - len([x for x in todo if x['relpath'] in done])))
    if not todo:
        return

    t0 = time.time()
    n_ok = n_fail = 0
    with open(man, "w", encoding="utf-8", newline="") as fout, ThreadPoolExecutor(max_workers=args.jobs) as ex:
        w = csv.DictWriter(fout, fieldnames=cols, delimiter="\t", extrasaction="ignore")
        w.writeheader()
        # 保留原有的行(保持稳定顺序: 原 done 的先写)
        for r in done.values():
            w.writerow(r)
        fout.flush()
        futs = {ex.submit(run_one, args, r, out_root, logs_dir): r for r in todo}
        from concurrent.futures import as_completed
        for i, fu in enumerate(as_completed(futs), 1):
            res = fu.result()
            with LOCK:
                w.writerow(res)
                fout.flush()
                if res["status"] == "ok":
                    n_ok += 1
                else:
                    n_fail += 1
                if i % 25 == 0 or i == len(todo):
                    print("  [%d/%d] ok=%d fail=%d elapsed=%.0fs" % (i, len(todo), n_ok, n_fail, time.time() - t0), flush=True)
                    if n_fail and i % 100 == 0:
                        fails = [r for r in futs if False]
    print("DONE kind=%s ok=%d fail=%d elapsed=%.0fs manifest=%s" % (kind, n_ok, n_fail, time.time() - t0, man))


if __name__ == "__main__":
    main()
