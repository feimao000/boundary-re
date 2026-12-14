# -*- coding: utf-8 -*-
"""BRT（Boundary Resurrection Toolkit）探测与联动。

BRT = Boundary Resurrection Toolkit：Rust 工具箱 BRT.exe + Payload.dll
（本机人机/联机房间/托管档案）。BRT 通过它自己的界面启动游戏；
我们的加载器与 BRT 共存，提供“状态检测 + 一键启动 BRT”。
"""
from __future__ import annotations

import json
import os
import subprocess
from pathlib import Path

from . import config, game


def _looks_like_brt(p: Path) -> bool:
    return (p / "BRT.exe").is_file()


def detect_dir() -> str:
    """返回 BRT 目录（含 BRT.exe），找不到返回空串。"""
    cfg = config.load()
    d = cfg.get("brt_dir") or ""
    if d:
        p = Path(d)
        if _looks_like_brt(p):
            return str(p)
        if _looks_like_brt(p.parent):
            return str(p.parent)
    # 常见位置：桌面上的 BRT-* / BRT
    home = Path(os.environ.get("USERPROFILE", ""))
    roots = [home / "Desktop", home / "下载", home / "Downloads",
             Path(os.environ.get("LOCALAPPDATA", "")) / "Programs"]
    for r in roots:
        if not r.is_dir():
            continue
        try:
            for c in r.iterdir():
                if c.is_dir() and _looks_like_brt(c):
                    return str(c)
        except OSError:
            pass
    return ""


def version(brt_dir: str | Path) -> str:
    """从目录名猜版本（BRT-19224 → 19.22.4 之类不做强行转换，只返回目录名）。"""
    p = Path(brt_dir)
    return p.name


def read_app_config(brt_dir: str | Path) -> dict:
    p = Path(brt_dir) / "orbital_profile" / "app_config.json"
    if p.is_file():
        try:
            return json.loads(p.read_text(encoding="utf-8"))
        except Exception:
            pass
    return {}


def community_installed(game_dir: str | Path) -> bool:
    """BRT 的社区环境（Payload.dll）是否已装进游戏目录。"""
    try:
        return (game.win64_dir(game_dir) / "Payload.dll").is_file()
    except Exception:
        return False


def launch(brt_dir: str | Path) -> subprocess.Popen:
    p = Path(brt_dir)
    exe = p / "BRT.exe"
    if not exe.is_file():
        raise FileNotFoundError("找不到 BRT.exe: %s" % exe)
    return subprocess.Popen([str(exe)], cwd=str(p))
