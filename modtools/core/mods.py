# -*- coding: utf-8 -*-
"""mods 目录扫描、启用状态、部署到游戏 Content/Paks。"""
from __future__ import annotations

import json
import shutil
from dataclasses import dataclass, field
from pathlib import Path

from . import constants as C
from . import config
from .manifest import Manifest


@dataclass
class ModEntry:
    dir: Path
    manifest: Manifest
    active: bool = False

    @property
    def id(self) -> str:
        return self.manifest.id

    @property
    def pak_path(self) -> Path:
        return self.dir / self.manifest.pak

    @property
    def sig_path(self) -> Path:
        return self.dir / self.manifest.sig

    def missing(self) -> list[str]:
        miss = []
        if not self.pak_path.is_file():
            miss.append(self.manifest.pak)
        if not self.sig_path.is_file():
            miss.append(self.manifest.sig)
        return miss


class ModsRepo:
    def __init__(self, mods_dir: str | Path | None = None, state_file: str | Path | None = None):
        self.mods_dir = Path(mods_dir) if mods_dir else config.mods_dir()
        self.mods_dir.mkdir(parents=True, exist_ok=True)
        self.state_file = Path(state_file) if state_file else (config.app_dir() / "state.json")
        self._state = self._load_state()

    # ------------------------------------------------------------ state
    def _load_state(self) -> dict:
        if self.state_file.is_file():
            try:
                with open(self.state_file, "r", encoding="utf-8") as f:
                    d = json.load(f)
                if isinstance(d, dict):
                    d.setdefault("enabled", [])
                    d.setdefault("deployed", {})
                    return d
            except Exception:
                pass
        return {"enabled": [], "deployed": {}}

    def _save_state(self) -> None:
        with open(self.state_file, "w", encoding="utf-8") as f:
            json.dump(self._state, f, ensure_ascii=False, indent=2)
            f.write("\n")

    # ------------------------------------------------------------ scan
    def scan(self) -> list[ModEntry]:
        out: list[ModEntry] = []
        if not self.mods_dir.is_dir():
            return out
        for d in sorted(self.mods_dir.iterdir()):
            if not d.is_dir():
                continue
            mf = d / "manifest.json"
            if not mf.is_file():
                continue
            try:
                m = Manifest.load(mf)
            except Exception:
                continue
            if not m.id:
                m.id = d.name
            out.append(ModEntry(dir=d, manifest=m, active=(m.id in self._state["enabled"])))
        return out

    def enabled_ids(self) -> list[str]:
        return list(self._state.get("enabled", []))

    def set_enabled(self, mod_id: str, enabled: bool) -> None:
        en = list(self._state.get("enabled", []))
        if enabled and mod_id not in en:
            en.append(mod_id)
        if not enabled and mod_id in en:
            en.remove(mod_id)
        self._state["enabled"] = en
        self._save_state()

    # ------------------------------------------------------------ deploy
    @staticmethod
    def pak_name(chunk: int) -> str:
        return C.PAK_NAME.format(chunk=chunk)

    @staticmethod
    def sig_name(chunk: int) -> str:
        return C.SIG_NAME.format(chunk=chunk)

    def sync(self, paks_dir: str | Path) -> list[str]:
        """把启用中的 mod 部署到 Paks，并清理之前部署、现在禁用的。

        返回日志行；chunk 冲突 / 缺文件时抛 RuntimeError。
        """
        paks_dir = Path(paks_dir)
        if not paks_dir.is_dir():
            raise FileNotFoundError("Paks 目录不存在: %s" % paks_dir)
        logs: list[str] = []
        entries = {e.id: e for e in self.scan()}
        enabled = self.enabled_ids()

        # 冲突检查
        used: dict[int, str] = {}
        for mid in enabled:
            e = entries.get(mid)
            if not e:
                logs.append("警告: 已启用但找不到 manifest: %s" % mid)
                continue
            chunk = e.manifest.chunk
            if chunk in used and used[chunk] != mid:
                raise RuntimeError("chunk %d 冲突: %s 与 %s" % (chunk, used[chunk], mid))
            used[chunk] = mid

        deployed: dict = self._state.setdefault("deployed", {})

        # 1) 先清理不再启用 / 已不存在的部署
        for mid in list(deployed):
            if mid in enabled and mid in entries:
                continue
            info = deployed.get(mid) or {}
            for fn in info.get("files", []):
                p = paks_dir / fn
                if p.is_file():
                    try:
                        p.unlink()
                        logs.append("移除 %s (%s)" % (fn, mid))
                    except OSError as ex:
                        logs.append("移除失败 %s: %s" % (fn, ex))
            deployed.pop(mid, None)

        # 2) 部署启用的
        for mid in enabled:
            e = entries.get(mid)
            if not e:
                continue
            miss = e.missing()
            if miss:
                logs.append("跳过 %s: 缺少 %s" % (mid, ", ".join(miss)))
                continue
            chunk = e.manifest.chunk
            target_pak = paks_dir / self.pak_name(chunk)
            target_sig = paks_dir / self.sig_name(chunk)
            try:
                shutil.copyfile(e.pak_path, target_pak)
                shutil.copyfile(e.sig_path, target_sig)
            except OSError as ex:
                raise RuntimeError("复制失败 (%s): %s" % (mid, ex))
            deployed[mid] = {"chunk": chunk,
                             "files": [self.pak_name(chunk), self.sig_name(chunk)],
                             "source": str(e.dir)}
            logs.append("部署 %s -> %s (+sig)" % (mid, self.pak_name(chunk)))

        self._save_state()
        return logs
