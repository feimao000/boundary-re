#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""_paths.py -- tools/assets 共用的路径约定 (round 32; 无写死的个人绝对路径).

约定见 REPRODUCE.md §0:
  - 仓库根 = tools/assets/../..  (脚本所在位置推导)
  - RE_ROOT: 工作区根 (默认: 仓库根; 若 <repo>/../RE/out 存在则取 <repo>/../RE)
  - 外部路径全部可被环境变量覆盖, 默认值只做「按候选目录探测」, 不写用户名/盘符的个人路径.

环境变量:
  RE_ROOT              工作区根 (放 out/ work/ thirdparty/ 的那一层)
  PBASSETS_WORK        assets 工作目录 (默认 <RE_ROOT>/out/assets_work)
  BOUNDARY_GAME_DIR    游戏根目录 (下有 ProjectBoundary/Content/Paks)  [BOUNDARY_PAKS_DIR 可直接指 paks]
  UE427_ROOT           UE 4.27 安装目录
  PB_UE_PROJECT        assets 用的 UE 工程目录 (默认 .../UEProjects/PBAssets)
  UMODEL_EXE           UEViewer umodel_64.exe
  REPAK_EXE            repak.exe
"""
import os

HERE = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))


def _first_dir(cands):
    for c in cands:
        if c and os.path.isdir(c):
            return os.path.abspath(c)
    return os.path.abspath(cands[-1]) if cands else ""


def re_root():
    env = os.environ.get("RE_ROOT")
    if env:
        return os.path.abspath(env)
    sib = os.path.join(os.path.dirname(REPO_ROOT), "RE")
    if os.path.isdir(os.path.join(sib, "out")):
        return os.path.abspath(sib)
    return REPO_ROOT


def assets_work(arg=""):
    if arg:
        return os.path.abspath(arg)
    env = os.environ.get("PBASSETS_WORK")
    if env:
        return os.path.abspath(env)
    return os.path.join(re_root(), "out", "assets_work")


def repak_exe(arg=""):
    if arg:
        return os.path.abspath(arg)
    return os.environ.get("REPAK_EXE") or os.path.join(re_root(), "thirdparty", "repak", "repak.exe")


def umodel_exe(arg=""):
    if arg:
        return os.path.abspath(arg)
    return os.environ.get("UMODEL_EXE") or os.path.join(re_root(), "thirdparty", "umodel", "umodel_64.exe")


def game_dir(arg=""):
    """游戏根目录 (其下 ProjectBoundary/Content/Paks)."""
    for c in (arg, os.environ.get("BOUNDARY_GAME_DIR")):
        if c and os.path.isdir(c):
            return os.path.abspath(c)
    cands = [
        os.path.join(os.path.dirname(REPO_ROOT), "boundary-game"),
        os.path.join(os.environ.get("SystemDrive", "C:") + os.sep, "Games", "Boundary"),
        os.path.join(re_root(), "work", "game"),
        os.path.expandvars(r"%ProgramFiles%\Steam\steamapps\common\Boundary"),
    ]
    for c in cands:
        if os.path.isdir(os.path.join(c, "ProjectBoundary", "Content", "Paks")):
            return os.path.abspath(c)
    return os.path.abspath(cands[0])


def paks_dir(arg=""):
    env = os.environ.get("BOUNDARY_PAKS_DIR")
    if arg:
        return os.path.abspath(arg)
    if env and os.path.isdir(env):
        return os.path.abspath(env)
    return os.path.join(game_dir(), "ProjectBoundary", "Content", "Paks")


def ue427_root():
    env = os.environ.get("UE427_ROOT")
    if env and os.path.isdir(env):
        return os.path.abspath(env)
    pf = os.environ.get("ProgramFiles", r"C:\Program Files")
    home = os.environ.get("USERPROFILE", "")
    cands = [
        os.path.join(pf, "Epic Games", "UE_4.27"),
        os.path.join(home, "Epic Games", "UE_4.27") if home else "",
        r"C:\Epic Games\UE_4.27",
    ]
    return _first_dir(cands)


def ue_editor_cmd():
    env = os.environ.get("UE427_EDITOR_CMD")
    if env and os.path.isfile(env):
        return os.path.abspath(env)
    return os.path.join(ue427_root(), "Engine", "Binaries", "Win64", "UE4Editor-Cmd.exe")


def pb_ue_project(arg=""):
    """assets 专用 UE 工程目录 (默认 PBAssets, 见 tools/assets/setup_pbassets.py)."""
    if arg:
        return os.path.abspath(arg)
    env = os.environ.get("PB_UE_PROJECT")
    if env:
        return os.path.abspath(env)
    cands = [
        os.path.join(os.path.dirname(REPO_ROOT), "UEProjects", "PBAssets"),
        os.path.join(os.environ.get("SystemDrive", "C:") + os.sep, "UEProjects", "PBAssets"),
        os.path.join(os.environ.get("SystemDrive", "C:") + os.sep, "UEProjects", "ProjectBoundary"),
    ]
    for c in cands:
        if os.path.isdir(c):
            return os.path.abspath(c)
    return os.path.abspath(cands[0])


if __name__ == "__main__":
    print("REPO_ROOT   =", REPO_ROOT)
    print("RE_ROOT     =", re_root())
    print("ASSETS_WORK =", assets_work())
    print("PAKS        =", paks_dir())
    print("UMODEL      =", umodel_exe())
    print("REPAK       =", repak_exe())
    print("UE427_ROOT  =", ue427_root())
    print("PB_UE_PROJECT =", pb_ue_project())
    print("GAME_DIR    =", game_dir())
