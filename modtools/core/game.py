# -*- coding: utf-8 -*-
"""游戏目录探测、路径、启动。"""
from __future__ import annotations

import os
import subprocess
from pathlib import Path

from . import config


def _try_root(p: Path) -> Path | None:
    """验证一个候选根目录是否是 boundary-game（或 ProjectBoundary）。返回根。"""
    if not p or not p.is_dir():
        return None
    cands = [p, p / "boundary-game"]
    for r in cands:
        for sub in (r / "ProjectBoundary" / "Binaries" / "Win64", r / "Binaries" / "Win64"):
            if sub.is_dir():
                return r
    return None


def detect_game_dir() -> str:
    """尽力自动探测；失败返回空串（UI 里手动选）。"""
    tried: list[Path] = []
    # 1) Steam libraries
    try:
        import winreg
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam") as k:
            steam = winreg.QueryValueEx(k, "SteamPath")[0]
        vdf = Path(steam) / "steamapps" / "libraryfolders.vdf"
        if vdf.is_file():
            txt = vdf.read_text(encoding="utf-8", errors="ignore")
            import re
            for m in re.finditer(r'"path"\s+"([^"]+)"', txt):
                tried.append(Path(m.group(1).replace("\\\\", "\\")))
    except Exception:
        pass
    tried += [Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Steam" / "steamapps" / "common"]

    for base in tried:
        common = base / "steamapps" / "common" if (base / "steamapps").is_dir() else base / "common"
        for name in ("Boundary", "ProjectBoundary"):
            r = _try_root(common / name)
            if r:
                return str(r)
    # 2) 环境变量 / 仓库旁边的常见位置（clone 约定：boundary-game 放在仓库同级或内部；见 REPRODUCE.md「路径约定」）
    guesses: list[Path] = []
    env_dir = os.environ.get("BOUNDARY_GAME_DIR")
    if env_dir:
        guesses.append(Path(env_dir))
    repo = Path(__file__).resolve().parents[2]
    guesses += [repo.parent / "boundary-game", repo.parent / "Boundary", repo / "boundary-game"]
    for guess in guesses:
        r = _try_root(guess)
        if r:
            return str(r)
    return ""


def _root(game_dir: str | Path) -> Path:
    return Path(game_dir)


def exe_path(game_dir: str | Path, exe_name: str | None = None) -> Path:
    root = _root(game_dir)
    name = exe_name or config.load().get("exe_name") or "ProjectBoundarySteam-Win64-Shipping.exe"
    for base in (root / "ProjectBoundary", root):
        p = base / "Binaries" / "Win64" / name
        if p.is_file():
            return p
    # 没找到也返回最可能的位置
    return root / "ProjectBoundary" / "Binaries" / "Win64" / name


def paks_dir(game_dir: str | Path) -> Path:
    root = _root(game_dir)
    for base in (root / "ProjectBoundary", root):
        d = base / "Content" / "Paks"
        if d.is_dir():
            return d
    return root / "ProjectBoundary" / "Content" / "Paks"


def win64_dir(game_dir: str | Path) -> Path:
    return exe_path(game_dir).parent


def launch_game(game_dir: str | Path, extra_args: list[str] | None = None,
                logic_server_url: str | None = None) -> subprocess.Popen:
    exe = exe_path(game_dir)
    if not exe.is_file():
        raise FileNotFoundError("找不到游戏 exe: %s" % exe)
    args = [str(exe)]
    url = logic_server_url
    if url is None:
        url = config.load().get("logic_server_url", "")
    if url:
        args.append("-LogicServerURL=%s" % url)
    if extra_args:
        args += list(extra_args)
    return subprocess.Popen(args, cwd=str(exe.parent))

    # 注：游戏由 Steam 启动时可能已带 SteamAPI 环境；直接起 exe 在本机实测可用。
