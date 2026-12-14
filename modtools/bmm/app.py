# -*- coding: utf-8 -*-
"""Boundary Mod Maker — Tkinter GUI（打包器 + 新增武器模板）。"""
from __future__ import annotations

import tkinter as tk
import traceback
from pathlib import Path
from tkinter import filedialog, messagebox, ttk

from ..core import config as cfg_mod
from ..core import pak as pak_mod
from . import pipeline

ROLES = ["PEACE", "PROBE", "SNIPER", "FORT", "SPIKE", "FIXER"]


class App:
    def __init__(self, root: tk.Tk):
        self.root = root
        self.root.title("Boundary Mod Maker")
        self.root.geometry("920x760")
        self.cfg = cfg_mod.load()
        self.role_vars = {}
        self._build()

    # ------------------------------------------------------------ ui
    def _entry_row(self, parent, label, key, browse_dir=False, browse_file=False, title=""):
        row = ttk.Frame(parent); row.pack(fill="x", padx=6, pady=2)
        ttk.Label(row, text=label, width=16).pack(side="left")
        var = tk.StringVar(value=str(self.cfg.get(key) or ""))
        ttk.Entry(row, textvariable=var).pack(side="left", fill="x", expand=True, padx=4)

        def pick():
            if browse_dir:
                d = filedialog.askdirectory(title=title or label)
                if d:
                    var.set(d)
            else:
                f = filedialog.askopenfilename(title=title or label)
                if f:
                    var.set(f)
            self.cfg[key] = var.get()

        ttk.Button(row, text="浏览…", command=pick).pack(side="left")
        setattr(self, "var_" + key, var)
        return row

    def _build(self):
        frm = ttk.Frame(self.root, padding=8)
        frm.pack(fill="both", expand=True)

        env = ttk.LabelFrame(frm, text="制作环境")
        env.pack(fill="x", pady=(0, 6))
        self._entry_row(env, "UE4Editor-Cmd.exe", "ue_editor_cmd", browse_file=True)
        self._entry_row(env, "UE 工程目录", "ue_project", browse_dir=True)
        self._entry_row(env, "原始表目录", "base_tables_dir", browse_dir=True)
        self._entry_row(env, "原始 DefaultEngine.ini", "base_ini", browse_file=True)
        self._entry_row(env, "repak.exe", "repak", browse_file=True)
        row = ttk.Frame(env); row.pack(fill="x", padx=6, pady=(2, 6))
        ttk.Button(row, text="保存配置", command=self._save_cfg).pack(side="left")
        ttk.Button(row, text="恢复原始表到工程", command=self._prepare).pack(side="left", padx=6)
        self.lbl_env = ttk.Label(env, text="")
        self.lbl_env.pack(anchor="w", padx=6, pady=(0, 4))

        # 武器模板
        w = ttk.LabelFrame(frm, text="新增武器模板")
        w.pack(fill="x", pady=(0, 6))
        row = ttk.Frame(w); row.pack(fill="x", padx=6, pady=2)
        ttk.Label(row, text="新武器 ID:", width=12).pack(side="left")
        self.var_id = tk.StringVar(value="NOVA-02")
        ttk.Entry(row, textvariable=self.var_id, width=18).pack(side="left")
        ttk.Label(row, text="抄自:", width=8).pack(side="left", padx=(10, 0))
        self.var_src = tk.StringVar(value="GSW-AR")
        ttk.Entry(row, textvariable=self.var_src, width=16).pack(side="left")

        row = ttk.Frame(w); row.pack(fill="x", padx=6, pady=2)
        ttk.Label(row, text="显示名:", width=12).pack(side="left")
        self.var_name = tk.StringVar(value="NOVA-02")
        ttk.Entry(row, textvariable=self.var_name).pack(side="left", fill="x", expand=True, padx=4)

        row = ttk.Frame(w); row.pack(fill="x", padx=6, pady=2)
        ttk.Label(row, text="描述:", width=12).pack(side="left")
        self.var_desc = tk.StringVar(value="A brand new weapon.")
        ttk.Entry(row, textvariable=self.var_desc).pack(side="left", fill="x", expand=True, padx=4)

        row = ttk.Frame(w); row.pack(fill="x", padx=6, pady=2)
        ttk.Label(row, text="配额:", width=12).pack(side="left")
        self.var_quota = tk.IntVar(value=9)
        ttk.Spinbox(row, from_=1, to=20, textvariable=self.var_quota, width=6).pack(side="left")
        ttk.Label(row, text="版本:").pack(side="left", padx=(10, 0))
        self.var_ver = tk.StringVar(value="1.0.0")
        ttk.Entry(row, textvariable=self.var_ver, width=10).pack(side="left", padx=4)
        ttk.Label(row, text="chunk:").pack(side="left", padx=(10, 0))
        self.var_chunk = tk.StringVar(value="1000")
        ttk.Entry(row, textvariable=self.var_chunk, width=6).pack(side="left", padx=4)

        row = ttk.Frame(w); row.pack(fill="x", padx=6, pady=2)
        ttk.Label(row, text="角色:", width=12).pack(side="left")
        for r in ROLES:
            v = tk.BooleanVar(value=True)
            self.role_vars[r] = v
            ttk.Checkbutton(row, text=r, variable=v).pack(side="left", padx=2)

        row = ttk.Frame(w); row.pack(fill="x", padx=6, pady=2)
        self.var_hidden = tk.BooleanVar(value=False)
        self.var_progw = tk.BooleanVar(value=True)
        self.var_progi = tk.BooleanVar(value=False)
        self.var_paint = tk.BooleanVar(value=True)
        ttk.Checkbutton(row, text="WeaponScope 加隐藏武器", variable=self.var_hidden).pack(side="left")
        ttk.Checkbutton(row, text="Progression_Weapon 行", variable=self.var_progw).pack(side="left", padx=6)
        ttk.Checkbutton(row, text="ProgressionItem（实验）", variable=self.var_progi).pack(side="left", padx=6)
        ttk.Checkbutton(row, text="PartSlotPaintingScope", variable=self.var_paint).pack(side="left", padx=6)

        # 操作
        ops = ttk.LabelFrame(frm, text="操作")
        ops.pack(fill="x", pady=(0, 6))
        row = ttk.Frame(ops); row.pack(fill="x", padx=6, pady=4)
        ttk.Button(row, text="生成 spec + commandlet", command=self._commandlet).pack(side="left")
        ttk.Button(row, text="Cook", command=self._cook).pack(side="left", padx=6)
        ttk.Button(row, text="打包 + 签名 → mods/", command=self._pack).pack(side="left", padx=6)
        self.btn_all = ttk.Button(row, text="一键全部", command=self._all)
        self.btn_all.pack(side="left", padx=6)

        self.txt = tk.Text(frm, height=18)
        self.txt.pack(fill="both", expand=True, pady=(6, 0))

    # ------------------------------------------------------------ helpers
    def log(self, *a):
        msg = " ".join(str(x) for x in a)
        self.txt.insert("end", msg + "\n")
        self.txt.see("end")
        self.root.update_idletasks()

    def _save_cfg(self):
        for k in ("ue_editor_cmd", "ue_project", "base_tables_dir", "base_ini", "repak"):
            self.cfg[k] = getattr(self, "var_" + k).get().strip()
        cfg_mod.save(self.cfg)
        self.log("配置已保存")

    def _cfg(self) -> dict:
        self._save_cfg()
        return self.cfg

    def _spec(self) -> dict:
        return {
            "id": self.var_id.get().strip(),
            "source": self.var_src.get().strip(),
            "display_name": self.var_name.get().strip(),
            "description": self.var_desc.get().strip(),
            "quota": int(self.var_quota.get()),
            "roles": [r for r in ROLES if self.role_vars[r].get()],
            "add_hidden_weapons": bool(self.var_hidden.get()),
            "add_progression_weapon": bool(self.var_progw.get()),
            "add_progression_item": bool(self.var_progi.get()),
            "add_part_slot_painting_scope": bool(self.var_paint.get()),
            "version": self.var_ver.get().strip() or "1.0.0",
            "chunk": int(self.var_chunk.get() or 1000),
        }

    def _run(self, fn):
        try:
            fn()
        except Exception as ex:
            self.log("错误:", ex)
            self.log(traceback.format_exc())
            messagebox.showerror("出错", str(ex))

    # ------------------------------------------------------------ steps
    def _prepare(self):
        self._run(lambda: pipeline.prepare_tables(self._cfg(), self.log))

    def _commandlet(self):
        self._run(lambda: self.log("spec:", pipeline.run_commandlet(self._cfg(), self._spec(), self.log)))

    def _cook(self):
        self._run(lambda: self.log("cooked:", pipeline.run_cook(self._cfg(), self.log)))

    def _pack(self):
        def go():
            cfg = self._cfg()
            spec = self._spec()
            proj = Path(cfg["ue_project"])
            cooked = proj / "Saved" / "Cooked" / "WindowsNoEditor" / "ProjectBoundary" / "Content"
            out = pipeline.stage_and_pack(cfg, spec, cooked, self.log)
            self.log("mod 输出:", out)
        self._run(go)

    def _all(self):
        def go():
            cfg = self._cfg()
            spec = self._spec()
            if cfg.get("base_tables_dir"):
                pipeline.prepare_tables(cfg, self.log)
            pipeline.run_commandlet(cfg, spec, self.log)
            cc = pipeline.run_cook(cfg, self.log)
            pipeline.stage_and_pack(cfg, spec, cc, self.log)
        self._run(go)


def main():
    root = tk.Tk()
    App(root)
    root.mainloop()


if __name__ == "__main__":
    main()
