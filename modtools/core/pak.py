# -*- coding: utf-8 -*-
"""pak 打包（repak）与签名（patches/sign_pak.py）。"""
from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

from . import config


def _find_script(name: str) -> Path | None:
    """在常见位置找 patches/<name>（源码模式 / 便携模式）。"""
    cands = [
        config.repo_root() / "patches" / name,
        config.app_dir() / "patches" / name,
        config.app_dir().parent / "patches" / name,
    ]
    for c in cands:
        if c.is_file():
            return c
    return None


def default_key() -> Path | None:
    cfg = config.load()
    k = cfg.get("sign_key") or ""
    if k and Path(k).is_file():
        return Path(k)
    return _find_script("ours-key.xml")


def find_repak(explicit: str | Path | None = None) -> str | None:
    if explicit and Path(explicit).is_file():
        return str(explicit)
    cfg = config.load()
    r = cfg.get("repak") or ""
    if r and Path(r).is_file():
        return r
    w = shutil.which("repak")
    if w:
        return w
    for name in ("repak.exe", "repak"):
        c = config.repo_root() / name
        if c.is_file():
            return str(c)
    return None


def pack(src_dir: str | Path, out_pak: str | Path, version: str = "V11",
         mount_point: str = "../../../", repak_path: str | Path | None = None) -> Path:
    """调用 repak 把目录打成 pak。"""
    repak = find_repak(repak_path)
    if not repak:
        raise RuntimeError("找不到 repak（在 config.json 里填 repak 路径，或加入 PATH）")
    out = Path(out_pak)
    if out.exists():
        out.unlink()
    cmd = [repak, "pack", str(src_dir), str(out),
           "--version", version, "--mount-point", mount_point]
    r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0 or not out.exists():
        raise RuntimeError("repak 失败 (rc=%d): %s" % (r.returncode, r.stdout[-2000:]))
    return out


def sign(pak: str | Path, key: str | Path | None = None,
         out_sig: str | Path | None = None) -> Path:
    """调用 patches/sign_pak.py 生成 .sig。"""
    script = _find_script("sign_pak.py")
    if not script:
        raise RuntimeError("找不到 patches/sign_pak.py")
    keyp = Path(key) if key else default_key()
    if not keyp or not keyp.is_file():
        raise RuntimeError("找不到签名密钥（patches/ours-key.xml）")
    pak_p = Path(pak)
    cmd = [sys.executable, str(script), str(pak_p), "--key", str(keyp)]
    if out_sig:
        cmd += ["--out", str(out_sig)]
    r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0:
        raise RuntimeError("sign_pak 失败 (rc=%d): %s" % (r.returncode, r.stdout[-2000:]))
    sig = Path(out_sig) if out_sig else Path(str(pak_p)[:-4] + ".sig")
    if not sig.exists():
        # 有些版本默认输出名不同，兜底找同目录 .sig
        alt = list(pak_p.parent.glob(pak_p.stem + "*.sig"))
        if alt:
            sig = alt[0]
        else:
            raise RuntimeError("sign_pak 没有生成 .sig: %s" % r.stdout[-500:])
    return sig
