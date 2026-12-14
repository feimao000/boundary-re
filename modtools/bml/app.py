# -*- coding: utf-8 -*-
"""Boundary Mod Loader — Tkinter GUI。"""
from __future__ import annotations

import sys
import traceback
import tkinter as tk
from pathlib import Path
from tkinter import filedialog, messagebox, ttk

from .. import core
from ..core import brt as brt_mod
from ..core import config as cfg_mod
from ..core import exe as exe_mod
from ..core import game as game_mod
from ..core import mods as mods_mod


class App:
    def __init__(self, root: tk.Tk):
        self.root = root
        self.root.title("Boundary Mod Loader")
        self.root.geometry("860x640")
        self.cfg = cfg_mod.load()
        self.repo = mods_mod.ModsRepo()
        self.entries = []
        self._build()
        self._refresh_all()

    # ------------------------------------------------------------ build
    def _build(self):
        frm = ttk.Frame(self.root, padding=8)
        frm.pack(fill="both", expand=True)

        # 游戏目录
        g = ttk.LabelFrame(frm, text="游戏")
        g.pack(fill="x", pady=(0, 6))
        row = ttk.Frame(g); row.pack(fill="x", padx=6, pady=4)
        ttk.Label(row, text="目录:").pack(side="left")
        self.var_game = tk.StringVar(value=self.cfg.get("game_dir", ""))
        ttk.Entry(row, textvariable=self.var_game).pack(side="left", fill="x", expand=True, padx=4)
        ttk.Button(row, text="浏览…", command=self._pick_game).pack(side="left")
        ttk.Button(row, text="自动探测", command=self._auto_game).pack(side="left", padx=4)
        self.lbl_exe = ttk.Label(g, text="exe: -")
        self.lbl_exe.pack(anchor="w", padx=6)
        self.lbl_exe2 = ttk.Label(g, text="状态: -")
        self.lbl_exe2.pack(anchor="w", padx=6, pady=(0, 4))
        btns = ttk.Frame(g); btns.pack(fill="x", padx=6, pady=(0, 6))
        ttk.Button(btns, text="检测", command=self._refresh_all).pack(side="left")
        ttk.Button(btns, text="打挂载补丁", command=lambda: self._patch(mount=True, hasitem=False)).pack(side="left", padx=4)
        ttk.Button(btns, text="打HasItem补丁", command=lambda: self._patch(mount=False, hasitem=True)).pack(side="left")
        ttk.Button(btns, text="全部补丁", command=lambda: self._patch(mount=True, hasitem=True)).pack(side="left", padx=4)
        ttk.Button(btns, text="还原 exe", command=self._restore).pack(side="left")

        # BRT
        b = ttk.LabelFrame(frm, text="BRT（Boundary Resurrection Toolkit）")
        b.pack(fill="x", pady=(0, 6))
        row = ttk.Frame(b); row.pack(fill="x", padx=6, pady=4)
        ttk.Label(row, text="BRT 目录:").pack(side="left")
        self.var_brt = tk.StringVar(value=self.cfg.get("brt_dir", ""))
        ttk.Entry(row, textvariable=self.var_brt).pack(side="left", fill="x", expand=True, padx=4)
        ttk.Button(row, text="浏览…", command=self._pick_brt).pack(side="left")
        ttk.Button(row, text="自动探测", command=self._auto_brt).pack(side="left", padx=4)
        ttk.Button(row, text="启动 BRT", command=self._launch_brt).pack(side="left")
        self.lbl_brt = ttk.Label(b, text="社区环境(Payload.dll): -")
        self.lbl_brt.pack(anchor="w", padx=6, pady=(0, 6))

        # mods
        m = ttk.LabelFrame(frm, text="Mod（mods/ 目录）")
        m.pack(fill="both", expand=True, pady=(0, 6))
        row = ttk.Frame(m); row.pack(fill="x", padx=6, pady=4)
        ttk.Button(row, text="刷新", command=self._refresh_mods).pack(side="left")
        ttk.Button(row, text="应用部署", command=self._apply_mods).pack(side="left", padx=4)
        ttk.Label(row, text="双击条目切换启用/禁用").pack(side="left", padx=6)
        cols = ("on", "name", "version", "chunk", "id", "files")
        self.tree = ttk.Treeview(m, columns=cols, show="headings", height=8)
        for c, w, t in (("on", 50, "启用"), ("name", 200, "名称"), ("version", 80, "版本"),
                        ("chunk", 60, "chunk"), ("id", 160, "ID"), ("files", 220, "文件")):
            self.tree.heading(c, text=t)
            self.tree.column(c, width=w, anchor="w")
        self.tree.pack(fill="both", expand=True, padx=6)
        self.tree.bind("<Double-1>", lambda e: self._toggle_selected())

        # 启动
        l = ttk.LabelFrame(frm, text="启动")
        l.pack(fill="x")
        row = ttk.Frame(l); row.pack(fill="x", padx=6, pady=4)
        ttk.Label(row, text="LogicServerURL:").pack(side="left")
        self.var_url = tk.StringVar(value=self.cfg.get("logic_server_url", ""))
        ttk.Entry(row, textvariable=self.var_url, width=40).pack(side="left", padx=4)
        ttk.Button(row, text="保存配置", command=self._save_cfg).pack(side="left", padx=4)
        ttk.Button(row, text="直接启动游戏", command=self._launch_game).pack(side="left", padx=4)

        # log
        self.txt = tk.Text(frm, height=7)
        self.txt.pack(fill="both", expand=False, pady=(6, 0))

    # ------------------------------------------------------------ helpers
    def log(self, *a):
        msg = " ".join(str(x) for x in a)
        self.txt.insert("end", msg + "\n")
        self.txt.see("end")

    def _game_dir(self) -> str:
        return self.var_game.get().strip()

    def _save_cfg(self):
        self.cfg["game_dir"] = self.var_game.get().strip()
        self.cfg["brt_dir"] = self.var_brt.get().strip()
        self.cfg["logic_server_url"] = self.var_url.get().strip()
        cfg_mod.save(self.cfg)
        self.log("配置已保存")

    def _pick_game(self):
        d = filedialog.askdirectory(title="选择游戏目录（含 ProjectBoundary 的那个）")
        if d:
            self.var_game.set(d)
            self._refresh_all()

    def _auto_game(self):
        d = game_mod.detect_game_dir()
        if d:
            self.var_game.set(d)
            self.log("自动探测到游戏目录:", d)
            self._refresh_all()
        else:
            self.log("自动探测失败，请手动选择")

    def _auto_brt(self):
        d = brt_mod.detect_dir()
        if d:
            self.var_brt.set(d)
            self.log("自动探测到 BRT:", d)
            self._refresh_brt()
        else:
            self.log("没找到 BRT，请手动选择")

    def _pick_brt(self):
        d = filedialog.askdirectory(title="选择 BRT 目录（含 BRT.exe）")
        if d:
            self.var_brt.set(d)
            self._refresh_brt()

    def _exe(self) -> Path | None:
        gd = self._game_dir()
        if not gd:
            return None
        return game_mod.exe_path(gd, self.cfg.get("exe_name"))

    # ------------------------------------------------------------ actions
    def _refresh_all(self):
        self._refresh_exe()
        self._refresh_brt()
        self._refresh_mods()

    def _refresh_exe(self):
        gd = self._game_dir()
        if not gd:
            self.lbl_exe.configure(text="exe: (未设置游戏目录)")
            self.lbl_exe2.configure(text="状态: -")
            return
        p = self._exe()
        if p is None or not p.is_file():
            self.lbl_exe.configure(text="exe: %s (不存在)" % p)
            self.lbl_exe2.configure(text="状态: 找不到 exe")
            return
        st = exe_mod.detect(p)
        self.lbl_exe.configure(text="exe: %s" % p)
        self.lbl_exe2.configure(text="状态: %s | SHA256 %s…" % (st.summary(), st.sha256[:12]))
        if st.hasitem != "patched":
            self.lbl_exe2.configure(text=self.lbl_exe2.cget("text") + "（HasItem 未打：新武器会显示未解锁）")

    def _refresh_brt(self):
        gd = self._game_dir()
        bd = self.var_brt.get().strip()
        if bd and (Path(bd) / "BRT.exe").is_file():
            self.log("BRT 找到:", bd)
        if gd and (game_mod.win64_dir(gd)).is_dir():
            ok = brt_mod.community_installed(gd)
            self.lbl_brt.configure(text="社区环境(Payload.dll): %s" % ("已安装" if ok else "未安装"))
        else:
            self.lbl_brt.configure(text="社区环境(Payload.dll): -")

    def _refresh_mods(self):
        self.tree.delete(*self.tree.get_children())
        self.entries = self.repo.scan()
        for i, e in enumerate(self.entries):
            act = "☑" if e.active else "☐"
            miss = e.missing()
            files = e.manifest.pak + (" + .sig" if not miss else "  ⚠缺:" + ",".join(miss))
            self.tree.insert("", "end", iid=str(i), values=(act, e.manifest.name, e.manifest.version,
                                                            e.manifest.chunk, e.id, files))
        self.log("mods:", len(self.entries), "已启用:", ", ".join(self.repo.enabled_ids()) or "(无)")

    def _toggle_selected(self):
        sel = self.tree.selection()
        if not sel:
            return
        i = int(sel[0])
        e = self.entries[i]
        self.repo.set_enabled(e.id, not e.active)
        self._refresh_mods()

    def _apply_mods(self):
        gd = self._game_dir()
        if not gd:
            self.log("先设置游戏目录")
            return
        try:
            logs = self.repo.sync(game_mod.paks_dir(gd))
            for x in logs:
                self.log(" ", x)
        except Exception as ex:
            self.log("部署失败:", ex)
            messagebox.showerror("部署失败", str(ex))

    def _patch(self, mount: bool, hasitem: bool):
        p = self._exe()
        if p is None or not p.is_file():
            self.log("找不到 exe")
            return
        try:
            for x in exe_mod.apply_patches(p, mount=mount, hasitem=hasitem):
                self.log(" ", x)
            self._refresh_exe()
        except Exception as ex:
            self.log("补丁失败:", ex)
            messagebox.showerror("补丁失败", str(ex))

    def _restore(self):
        p = self._exe()
        if p is None:
            return
        if not messagebox.askyesno("还原 exe", "用备份还原原版 exe？"):
            return
        try:
            exe_mod.restore_from_backup(p)
            self.log("已还原:", p)
            self._refresh_exe()
        except Exception as ex:
            self.log("还原失败:", ex)

    def _launch_brt(self):
        bd = self.var_brt.get().strip()
        if not bd or not (Path(bd) / "BRT.exe").is_file():
            self.log("先设置 BRT 目录")
            return
        try:
            brt_mod.launch(bd)
            self.log("已启动 BRT:", bd)
        except Exception as ex:
            self.log("启动 BRT 失败:", ex)

    def _launch_game(self):
        gd = self._game_dir()
        if not gd:
            self.log("先设置游戏目录")
            return
        try:
            self._save_cfg()
            p = game_mod.launch_game(gd, logic_server_url=self.var_url.get().strip())
            self.log("已启动游戏 PID=%s" % p.pid)
        except Exception as ex:
            self.log("启动失败:", ex)
            messagebox.showerror("启动失败", str(ex))


def main():
    root = tk.Tk()
    App(root)
    root.mainloop()


if __name__ == "__main__":
    main()
