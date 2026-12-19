#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""_paths.py -- tools/native 共用路径约定（无写死的个人绝对路径）。

与 tools/assets/_paths.py、REPRODUCE.md 的约定一致：
  - 仓库根 = 脚本位置推导（tools/native/../..；若脚本在 RE/out/native_work 里运行则取同级 boundary-re）
  - RE_ROOT: 工作区根（默认：<repo>/../RE 若存在 <repo>/../RE/out，否则仓库根）
  - 所有外部路径可用环境变量覆盖；默认值只做候选目录探测，不写用户名/盘符的个人路径。

环境变量：
  RE_ROOT            工作区根（含 out/ work/ thirdparty/ 的那一层）
  RE_OUT             覆盖 <RE_ROOT>/out
  PB_NATIVE_WORK     覆盖 <RE_OUT>/native_work
  PB_SRC_DIR         覆盖 <repo>/ue/Source/ProjectBoundary
  PB_GAME_EXE        覆盖 Shipping exe 路径（ninfo 反汇编用）
"""
import os

HERE = os.path.dirname(os.path.abspath(__file__))


def _find_repo():
    cands = [
        os.path.abspath(os.path.join(HERE, "..", "..")),                    # repo/tools/native -> repo
        os.path.abspath(os.path.join(HERE, "..", "..", "..", "boundary-re")),  # <parent>/RE/out/native_work -> <parent>/boundary-re
        os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", "boundary-re")),
    ]
    for c in cands:
        if os.path.isdir(os.path.join(c, "ue", "Source", "ProjectBoundary")):
            return c
    return cands[0]


REPO_ROOT = _find_repo()


def repo_root():
    env = os.environ.get("PB_REPO_ROOT")
    if env:
        return os.path.abspath(env)
    return REPO_ROOT


def re_root():
    env = os.environ.get("RE_ROOT")
    if env:
        return os.path.abspath(env)
    if os.path.basename(HERE) == "native_work" and os.path.basename(os.path.dirname(HERE)) == "out":
        return os.path.abspath(os.path.join(HERE, "..", ".."))
    sib = os.path.join(os.path.dirname(REPO_ROOT), "RE")
    if os.path.isdir(os.path.join(sib, "out")):
        return os.path.abspath(sib)
    return REPO_ROOT


def out_dir():
    return os.environ.get("RE_OUT") or os.path.join(re_root(), "out")


def work_dir():
    return os.environ.get("PB_NATIVE_WORK") or os.path.join(out_dir(), "native_work")


def src_dir():
    return os.environ.get("PB_SRC_DIR") or os.path.join(repo_root(), "ue", "Source", "ProjectBoundary")


def game_exe():
    env = os.environ.get("PB_GAME_EXE")
    if env:
        return os.path.abspath(env)
    return os.path.join(re_root(), "work", "game", "ProjectBoundary", "Binaries", "Win64",
                        "ProjectBoundarySteam-Win64-Shipping.exe")
