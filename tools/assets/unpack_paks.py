#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""unpack_paks.py -- 用 repak 把官方《边境》pak 全量解包成标准 UE4.27 Content 树.

背景: RE/_handoff/05-assets 的 .uexp 带非标准 53 字节记录头(大文件多段), 且路径↔内容
与官方 pak 不一致(见 RE/out/team/assets.md §1); 官方安装目录的 pak 用 repak 可正常解包,
产物是标准 uasset/uexp (uexp = 导出序列化 + 4 字节 PACKAGE_FILE_TAG 尾).

解包顺序: pakchunk0,1,2,3,4,5,6,1001,1002,1003,1004 (升序 → 高 chunk 覆盖低 chunk,
与 UE chunk 覆盖语义一致)。pakchunk1000 是之前 NOVA-01 实验的自制 mod pak, 排除;
pakchunk2optional 也不在 _handoff 的 11 个 pak 内, 排除。

用法:
  python tools/assets/unpack_paks.py --paks "C:\\Games\\Boundary\\ProjectBoundary\\Content\\Paks" \
      --out RE/out/assets_work/repak_content --repak RE/thirdparty/repak/repak.exe \
      --key 3E7BD41F...1F6E
"""
import argparse
import json
import os
import subprocess
import time

import _paths

CHUNKS = ["pakchunk0", "pakchunk1", "pakchunk2", "pakchunk3", "pakchunk4", "pakchunk5",
          "pakchunk6", "pakchunk1001", "pakchunk1002", "pakchunk1003", "pakchunk1004"]
KEY_DEFAULT = "3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--paks", default="", help="游戏 Paks 目录 (默认: $BOUNDARY_PAKS_DIR / $BOUNDARY_GAME_DIR/ProjectBoundary/Content/Paks / 自动探测)")
    ap.add_argument("--out", default="", help="解包输出目录 (默认 <assets_work>/repak_content)")
    ap.add_argument("--repak", default="", help="repak.exe 路径 (默认 $REPAK_EXE 或 <RE_ROOT>/thirdparty/repak/repak.exe)")
    ap.add_argument("--key", default=KEY_DEFAULT, help="AES-256 key (hex)")
    ap.add_argument("--chunks", default=",".join(CHUNKS))
    args = ap.parse_args()

    args.paks = args.paks or _paths.paks_dir()
    args.repak = args.repak or _paths.repak_exe()
    args.out = args.out or os.path.join(_paths.assets_work(), "repak_content")
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)
    info = {"repak": os.path.abspath(args.repak), "key": args.key, "paks_dir": os.path.abspath(args.paks),
            "chunks": [], "started": time.strftime("%Y-%m-%d %H:%M:%S")}
    t0 = time.time()
    for n in args.chunks.split(","):
        pak = os.path.join(args.paks, n + "-WindowsClient.pak")
        if not os.path.exists(pak):
            print("MISSING", pak)
            continue
        cmd = [args.repak, "-a", args.key, "unpack", pak, "-o", out, "-f"]
        p = subprocess.run(cmd, capture_output=True)
        msg = (p.stdout or b"").decode("utf-8", "replace").strip().splitlines()
        tail = msg[-1] if msg else ""
        print("%-14s rc=%d  %s" % (n, p.returncode, tail[:160]))
        info["chunks"].append({"chunk": n, "rc": p.returncode, "tail": tail})
    info["elapsed_s"] = round(time.time() - t0, 1)
    with open(os.path.join(out, "repak_unpack_info.json"), "w", encoding="utf-8") as f:
        json.dump(info, f, ensure_ascii=False, indent=1)
    print("done in %.0fs -> %s" % (info["elapsed_s"], out))


if __name__ == "__main__":
    main()
