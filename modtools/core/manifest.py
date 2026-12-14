# -*- coding: utf-8 -*-
"""mod manifest（`manifest.json`）读写。

一个 mod = 一个文件夹：
    mods/<id>/
        manifest.json
        <name>.pak
        <name>.sig
"""
from __future__ import annotations

import json
from dataclasses import dataclass, field
from pathlib import Path

from . import constants as C

SCHEMA = 1


@dataclass
class Manifest:
    id: str
    name: str
    version: str = "1.0.0"
    game_build: str = C.GAME_BUILD
    chunk: int = C.MOD_CHUNK_BASE
    description: str = ""
    paks: list = field(default_factory=list)   # 相对 mod 目录的 pak 文件名
    extra: dict = field(default_factory=dict)

    @property
    def pak(self) -> str:
        if self.paks:
            return self.paks[0]
        return "%s.pak" % self.id

    @property
    def sig(self) -> str:
        p = self.pak
        return (p[:-4] if p.lower().endswith(".pak") else p) + ".sig"

    def to_dict(self) -> dict:
        d = {
            "schema": SCHEMA,
            "id": self.id,
            "name": self.name,
            "version": self.version,
            "game_build": self.game_build,
            "chunk": int(self.chunk),
            "description": self.description,
            "paks": list(self.paks) or [self.pak],
        }
        d.update(self.extra)
        return d

    @classmethod
    def from_dict(cls, d: dict) -> "Manifest":
        m = cls(
            id=str(d.get("id", "")),
            name=str(d.get("name", d.get("id", ""))),
            version=str(d.get("version", "1.0.0")),
            game_build=str(d.get("game_build", C.GAME_BUILD)),
            chunk=int(d.get("chunk", C.MOD_CHUNK_BASE)),
            description=str(d.get("description", "")),
        )
        paks = d.get("paks")
        if isinstance(paks, list) and paks:
            m.paks = [str(x) for x in paks]
        else:
            m.paks = ["%s.pak" % m.id]
        known = {"schema", "id", "name", "version", "game_build", "chunk",
                 "description", "paks"}
        m.extra = {k: v for k, v in d.items() if k not in known}
        return m

    @classmethod
    def load(cls, path: str | Path) -> "Manifest":
        with open(path, "r", encoding="utf-8") as f:
            return cls.from_dict(json.load(f))

    def save(self, path: str | Path) -> None:
        with open(path, "w", encoding="utf-8") as f:
            json.dump(self.to_dict(), f, ensure_ascii=False, indent=2)
            f.write("\n")
