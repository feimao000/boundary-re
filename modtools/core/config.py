# -*- coding: utf-8 -*-
"""配置与路径约定。

便携模式：配置、mods、备份都放在 `modtools/` 目录旁边（打包成 exe 时就是 exe 同级）。
"""
from __future__ import annotations

import json
import os
import sys
from pathlib import Path

DEFAULTS = {
    "game_dir": "",
    "exe_name": "ProjectBoundarySteam-Win64-Shipping.exe",
    "brt_dir": "",
    "logic_server_url": "http://127.0.0.1:8000",
    # 制作器（Maker）
    "repak": "",
    "ue_editor_cmd": "",
    "ue_project": "",
    "base_tables_dir": "",
    "base_ini": "",
    "sign_key": "",
}


def app_dir() -> Path:
    """modtools 的运行目录（便携/解包）。"""
    if getattr(sys, "frozen", False):
        return Path(sys.executable).resolve().parent
    # 源码方式：boundary-re/modtools/core/config.py -> parents[2] = boundary-re
    return Path(__file__).resolve().parents[1]


def repo_root() -> Path:
    if getattr(sys, "frozen", False):
        return app_dir()
    return Path(__file__).resolve().parents[2]


def config_path() -> Path:
    return app_dir() / "config.json"


def mods_dir() -> Path:
    d = app_dir() / "mods"
    d.mkdir(parents=True, exist_ok=True)
    return d


def backups_dir() -> Path:
    d = app_dir() / "backups"
    d.mkdir(parents=True, exist_ok=True)
    return d


def load() -> dict:
    cfg = dict(DEFAULTS)
    p = config_path()
    if p.is_file():
        try:
            with open(p, "r", encoding="utf-8") as f:
                data = json.load(f)
            if isinstance(data, dict):
                cfg.update({k: v for k, v in data.items() if k in DEFAULTS})
        except Exception:
            pass
    # 环境变量覆盖（方便脚本/测试）
    for k in DEFAULTS:
        env = "BMT_" + k.upper()
        v = os.environ.get(env)
        if v:
            cfg[k] = v
    return cfg


def save(cfg: dict) -> None:
    data = dict(DEFAULTS)
    data.update({k: cfg.get(k, DEFAULTS[k]) for k in DEFAULTS})
    with open(config_path(), "w", encoding="utf-8") as f:
        json.dump(data, f, ensure_ascii=False, indent=2)
        f.write("\n")
