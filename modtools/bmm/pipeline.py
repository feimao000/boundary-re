# -*- coding: utf-8 -*-
"""Mod Maker 的制作流水线（无 GUI 依赖，可单测/命令行复用）。

新增武器流程（与 NOVA-01 手工流程一致）：
    1) 把原始表放回 UE 工程 Content（可选，prepare_tables）
    2) commandlet 写表：`UE4Editor-Cmd.exe <uproject> -run=PBNewWeapon -Spec=<json>`
    3) cook：`-run=cook -targetplatform=WindowsNoEditor -cookall -unversioned`
       （cook 前把 Content/UI 挪走，结束后挪回）
    4) 从 cooked 里取固定文件列表 → stage → repak → sign → 写 mods/<id>/
"""
from __future__ import annotations

import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

from ..core import config, manifest, pak
from ..core import constants as C
from ..core.manifest import Manifest

# 新增武器会改动/依赖的表（相对 Content）
TABLE_FILES = [
    "GameData/CSVConfig/Item/Release/DT_WeaponDefinition_Release",
    "GameData/CSVConfig/Item/Release/DT_CharacterDefinition_EarlyAccess",
    "GameData/CSVConfig/Item/DT_RawItemType",
    "GameData/CSVConfig/Item/DT_ItemType",
    "GameData/CSVConfig/Item/DT_WeaponDefinition",
    "GameData/CSVConfig/Item/DT_CharacterDefinition",
    "GameData/CSVConfig/ItemIDRedirection/DT_WeaponDefinitionRedirection",
    "GameData/CSVConfig/ItemIDRedirection/DT_WeaponPartSlotPaintingScope",
    "GameData/CSVConfig/Quest/DT_Progression",
    "GameData/CSVConfig/Quest/Release/DT_Progression_Weapon",
    "GameData/CSVConfig/Quest/DT_ProgressionItem",
    "StringTable/Localization/Item/Weapon/Weapon",
]

# 放回原始表（相对 base_tables_dir / Content 的路径；不含扩展名，会成对拷 uasset+uexp）
RESTORE_FILES = [
    "GameData/CSVConfig/Item/Release/DT_WeaponDefinition_Release",
    "GameData/CSVConfig/Item/Release/DT_CharacterDefinition_EarlyAccess",
    "GameData/CSVConfig/Item/DT_RawItemType",
    "GameData/CSVConfig/Item/DT_ItemType",
    "GameData/CSVConfig/ItemIDRedirection/DT_WeaponDefinitionRedirection",
    "GameData/CSVConfig/ItemIDRedirection/DT_WeaponPartSlotPaintingScope",
    "GameData/CSVConfig/Quest/Release/DT_Progression_Weapon",
    "GameData/CSVConfig/Quest/DT_ProgressionItem",
    "StringTable/Localization/Item/Weapon/Weapon",
]


def default_spec() -> dict:
    return {
        "id": "NEW-WEAPON",
        "source": "GSW-AR",
        "display_name": "NEW-WEAPON",
        "description": "A brand new weapon.",
        "quota": 9,
        "roles": ["PEACE", "PROBE", "SNIPER", "FORT", "SPIKE", "FIXER"],
        "add_hidden_weapons": False,
        "add_progression_weapon": True,
        "add_progression_item": False,
        "add_part_slot_painting_scope": True,
    }


# ---------------------------------------------------------------- helpers
def _run(args, cwd=None, log=None, timeout=None):
    if log:
        log("$ " + " ".join(str(a) for a in args))
    r = subprocess.run(args, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       text=True, encoding="utf-8", errors="replace", timeout=timeout)
    if log and r.stdout:
        for line in r.stdout.splitlines()[-80:]:
            log("  " + line)
    return r


def project_content(cfg: dict) -> Path:
    return Path(cfg["ue_project"]) / "Content"


def write_spec(cfg: dict, spec: dict) -> Path:
    """把 spec 写到 UE 工程目录下，并返回路径。"""
    p = Path(cfg["ue_project"]) / "Saved" / "PBNewWeaponSpec.json"
    p.parent.mkdir(parents=True, exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        json.dump(spec, f, ensure_ascii=False, indent=2)
    return p


# ---------------------------------------------------------------- steps
def prepare_tables(cfg: dict, log=None) -> list[str]:
    """把原始表（base_tables_dir）拷回 UE 工程 Content。可跳过（工程里已是原始表时）。"""
    base = Path(cfg.get("base_tables_dir") or "")
    if not base.is_dir():
        raise RuntimeError("base_tables_dir 未设置或不存在: %s" % base)
    content = project_content(cfg)
    done = []
    for rel in RESTORE_FILES:
        for ext in (".uasset", ".uexp"):
            src = base / (rel + ext)
            dst = content / (rel + ext)
            if not src.is_file():
                raise FileNotFoundError("原始表缺失: %s" % src)
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, dst)
        done.append(rel)
    if log:
        log("已恢复原始表 %d 个" % len(done))
    return done


def run_commandlet(cfg: dict, spec: dict, log=None) -> Path:
    ue = cfg.get("ue_editor_cmd") or ""
    if not ue or not Path(ue).is_file():
        raise RuntimeError("ue_editor_cmd 未设置或不存在: %s" % ue)
    spec_path = write_spec(cfg, spec)
    args = [ue, str(Path(cfg["ue_project"]) / "ProjectBoundary.uproject"),
            "-run=PBNewWeapon", "-Spec=%s" % spec_path,
            "-stdout", "-log", "-unattended", "-nosplash"]
    r = _run(args, log=log)
    # 注意：编辑器里的 Content/UI 有历史占位文件，启动 AssetRegistry 会刷一堆 error，
    # 导致编辑器进程返回 1；真正的成功判据看命令自己的 "=== done ..." 行。
    out = r.stdout or ""
    done = None
    for line in out.splitlines():
        if "PBNewWeapon: Display: === done " in line:
            done = line
    if done is None:
        raise RuntimeError("commandlet 未输出 done 行 (rc=%d)" % r.returncode)
    if "=0" in done:
        raise RuntimeError("commandlet 有步骤失败: %s" % done.strip()[-160:])
    if r.returncode != 0:
        if log:
            log("提示: 编辑器退出码 %d（UI 占位文件的 AssetRegistry 噪声），但 PBNewWeapon 全部步骤成功" % r.returncode)
    return spec_path


def run_cook(cfg: dict, log=None) -> Path:
    ue = cfg.get("ue_editor_cmd") or ""
    if not ue or not Path(ue).is_file():
        raise RuntimeError("ue_editor_cmd 未设置或不存在: %s" % ue)
    proj = Path(cfg["ue_project"])
    content = proj / "Content"
    ui = content / "UI"
    ui_bak = proj / "Saved" / "ui_backup_temp"
    moved = False
    if ui.is_dir():
        if ui_bak.exists():
            shutil.rmtree(ui_bak)
        shutil.move(str(ui), str(ui_bak))
        moved = True
        if log:
            log("已临时挪走 Content/UI")
    cooked = proj / "Saved" / "Cooked"
    try:
        args = [ue, str(proj / "ProjectBoundary.uproject"),
                "-run=cook", "-targetplatform=WindowsNoEditor", "-cookall",
                "-unversioned", "-stdout", "-log", "-unattended", "-nosplash"]
        r = _run(args, log=log)
        if r.returncode != 0:
            raise RuntimeError("cook 失败 (rc=%d)" % r.returncode)
    finally:
        if moved and ui_bak.is_dir():
            if ui.exists():
                shutil.rmtree(ui)
            shutil.move(str(ui_bak), str(ui))
            if log:
                log("已恢复 Content/UI")
    return cooked / "WindowsNoEditor" / "ProjectBoundary" / "Content"


def stage_and_pack(cfg: dict, spec: dict, cooked_content: str | Path, log=None) -> Path:
    """从 cooked 拷贝文件列表 → repak pack → sign → 写 mods 目录。返回 mod 目录。"""
    proj = Path(cfg["ue_project"])
    # mod_id 可单独指定（一个 mod 里含多把武器时用）；默认 = spec.id
    mod_id = spec.get("mod_id") or spec["id"]
    weapon_id = spec["id"]
    stage = proj / "Saved" / ("pak_stage_" + mod_id)
    if stage.exists():
        shutil.rmtree(stage)
    (stage / "ProjectBoundary" / "Content").mkdir(parents=True, exist_ok=True)
    (stage / "ProjectBoundary" / "Config").mkdir(parents=True, exist_ok=True)
    cc = Path(cooked_content)
    copied = 0
    for rel in TABLE_FILES:
        for ext in (".uasset", ".uexp"):
            src = cc / (rel + ext)
            if src.is_file():
                dst = stage / "ProjectBoundary" / "Content" / (rel + ext)
                dst.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(src, dst)
                copied += 1
    if log:
        log("staged %d files" % copied)
    # 把新武器加进 ini 的 DefaultWeaponDefinitionTableIDScope（如果模板 ini 可用）
    ini_out = stage / "ProjectBoundary" / "Config" / "DefaultEngine.ini"
    base_ini = cfg.get("base_ini") or ""
    if base_ini and Path(base_ini).is_file():
        txt = Path(base_ini).read_text(encoding="utf-8", errors="ignore")
        line = "+DefaultWeaponDefinitionTableIDScope=%s" % weapon_id
        if line not in txt:
            if not txt.endswith("\n"):
                txt += "\n"
            txt += line + "\n"
        ini_out.write_text(txt, encoding="utf-8")
    elif log:
        log("警告: 未设置 base_ini，stage 里没有 Config/DefaultEngine.ini（新武器可能不出现在图鉴）")

    out_dir = config.mods_dir() / mod_id
    out_dir.mkdir(parents=True, exist_ok=True)
    pak_path = out_dir / (mod_id + ".pak")
    pak.pack(stage, pak_path, repak_path=cfg.get("repak"))
    sig = pak.sign(pak_path)
    m = Manifest(id=mod_id, name=spec.get("display_name", mod_id),
                 version=spec.get("version", "1.0.0"),
                 chunk=spec.get("chunk", C.MOD_CHUNK_BASE),
                 description=spec.get("description", ""),
                 paks=[mod_id + ".pak"])
    m.save(out_dir / "manifest.json")
    if log:
        log("输出 mod:", out_dir, "pak:", pak_path.name, "sig:", sig.name)
    return out_dir
