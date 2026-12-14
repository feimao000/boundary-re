# -*- coding: utf-8 -*-
"""exe 补丁状态检测 / 应用 / 还原。

补丁表见 constants.py（来自 patches/apply_patch.py 的 5 处挂载补丁 +
tools/patch_unlock_hasitem.py 的 HasItem 补丁）。
"""
from __future__ import annotations

import hashlib
import shutil
import struct
from dataclasses import dataclass, field
from pathlib import Path

from . import constants as C


# ---------------------------------------------------------------- PE helpers
def _pe_sections(data: bytes):
    """返回 [(virtual_address, size, file_offset), ...]"""
    if data[:2] != b"MZ":
        raise ValueError("not a PE file")
    pe= struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe+4] != b"PE\x00\x00":
        raise ValueError("invalid PE header")
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe + 20)[0]
    sec_tbl = pe + 24 + opt_size
    out = []
    for k in range(nsec):
        s = sec_tbl + k * 40
        vsz, va, rsz, rp = struct.unpack_from("<IIII", data, s + 8)
        out.append((va, max(vsz, rsz), rp))
    return out


def rva_to_offset(data: bytes, rva: int) -> int:
    for va, size, rp in _pe_sections(data):
        if va <= rva < va + size:
            return rp + (rva - va)
    raise ValueError("RVA out of range: 0x%X" % rva)


def file_sha256(path: Path) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


# ---------------------------------------------------------------- state
@dataclass
class ExeState:
    path: Path
    exists: bool = False
    sha256: str = ""
    is_original: bool = False
    mount_patched: int = 0       # 5 处里已打补丁的个数
    mount_original: int = 0
    mount_unknown: int = 0
    hasitem: str = "unknown"     # patched / original / unknown
    note: str = ""

    @property
    def all_mount_patched(self) -> bool:
        return self.mount_patched == len(C.MOUNT_PATCHES)

    @property
    def any_mount_patched(self) -> bool:
        return self.mount_patched > 0

    def summary(self) -> str:
        if not self.exists:
            return "找不到 exe: %s" % self.path
        if self.is_original:
            return "原版 exe（SHA256 匹配）"
        parts = []
        parts.append("挂载补丁 %d/%d" % (self.mount_patched, len(C.MOUNT_PATCHES)))
        if self.hasitem == "patched":
            parts.append("HasItem%s" % "已打")
        elif self.hasitem == "original":
            parts.append("HasItem未打")
        else:
            parts.append("HasItem未知")
        s = "，".join(parts)
        if self.mount_unknown:
            s += "（另有 %d 处未知字节）" % self.mount_unknown
        return s


def detect(exe_path: str | Path) -> ExeState:
    p = Path(exe_path)
    st = ExeState(path=p)
    if not p.is_file():
        return st
    st.exists = True
    data = p.read_bytes()
    st.sha256 = hashlib.sha256(data).hexdigest()
    st.is_original = (st.sha256 == C.EXE_SHA256)
    for rva, old_hex, new_hex, _desc in C.MOUNT_PATCHES:
        off = rva_to_offset(data, rva)
        old = bytes.fromhex(old_hex); new = bytes.fromhex(new_hex)
        cur = data[off:off + len(new)]
        if cur == new:
            st.mount_patched += 1
        elif data[off:off + len(old)] == old:
            st.mount_original += 1
        else:
            st.mount_unknown += 1
    off = rva_to_offset(data, C.HASITEM_RVA)
    cur = data[off:off + 3]
    if cur == bytes.fromhex(C.HASITEM_NEW):
        st.hasitem = "patched"
    elif data[off:off + len(C.HASITEM_OLD) // 2] == bytes.fromhex(C.HASITEM_OLD):
        st.hasitem = "original"
    return st


# ---------------------------------------------------------------- apply / restore
def backup_path(exe_path: str | Path) -> Path:
    return Path(str(exe_path) + ".orig")


def ensure_backup(exe_path: str | Path) -> Path:
    p = Path(exe_path)
    bak = backup_path(p)
    if not bak.exists():
        shutil.copyfile(p, bak)
    return bak


def _apply(exe_path: Path, mount: bool, hasitem: bool) -> list[str]:
    """返回日志行。"""
    data = bytearray(exe_path.read_bytes())
    logs = []
    if mount:
        for rva, old_hex, new_hex, desc in C.MOUNT_PATCHES:
            off = rva_to_offset(data, rva)
            old = bytes.fromhex(old_hex); new = bytes.fromhex(new_hex)
            cur = bytes(data[off:off + len(new)])
            if cur == new:
                logs.append("挂载补丁 0x%X 已是目标状态" % rva)
                continue
            if bytes(data[off:off + len(old)]) != old:
                raise RuntimeError("挂载补丁 0x%X 处字节不匹配（游戏版本不同？）: %s"
                                   % (rva, cur.hex()))
            data[off:off + len(new)] = new
            logs.append("挂载补丁 0x%X: %s" % (rva, desc))
    if hasitem:
        off = rva_to_offset(data, C.HASITEM_RVA)
        old = bytes.fromhex(C.HASITEM_OLD); new = bytes.fromhex(C.HASITEM_NEW)
        cur = bytes(data[off:off + 3])
        if cur == new:
            logs.append("HasItem 补丁已是目标状态")
        elif bytes(data[off:off + len(old)]) != old:
            raise RuntimeError("HasItem 补丁处字节不匹配: %s" % cur.hex())
        else:
            data[off:off + len(new)] = new
            logs.append("HasItem 补丁（0x%X）: 恒真" % C.HASITEM_RVA)
    exe_path.write_bytes(bytes(data))
    return logs


def apply_patches(exe_path: str | Path, mount: bool = True, hasitem: bool = False) -> list[str]:
    """打补丁（先自动备份 exe.orig）。幂等。

    备份语义：第一次调用时把**当时的 exe** 存为 exe.orig；之后再调用不会覆盖备份。
    所以“还原”会回到本工具第一次动它之前的状态（可能是原版，也可能已经是别处打过补丁的版本）。
    """
    p = Path(exe_path)
    if not p.is_file():
        raise FileNotFoundError(p)
    ensure_backup(p)
    return _apply(p, mount=mount, hasitem=hasitem)


def restore_from_backup(exe_path: str | Path) -> Path:
    p = Path(exe_path)
    bak = backup_path(p)
    if not bak.exists():
        raise FileNotFoundError("没有找到备份: %s" % bak)
    shutil.copyfile(bak, p)
    return p
