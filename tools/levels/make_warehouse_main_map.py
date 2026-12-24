# -*- coding: utf-8 -*-
"""make_warehouse_main_map.py -- build the client-side main map that the retail DS
announces in NMT_Welcome: `/Game/Maps/EA/Domination/Warehouse/Warehouse`.

The retail Warehouse.umap (cooked) is NOT an empty container: it is a Blueprint map
(World + PersistentLevel + LevelScriptActor `Warehouse_C` + 4 LevelStreamingAlwaysLoaded /
2..4 LevelStreamingDynamic sublevel references, no placed actors):
  AlwaysLoaded: Warehouse_Art_OP, SEQ/Warehouse_Sequence
  Dynamic:      WarehouseT_MODE_Rush, Warehouse_MODE_Rush_PVE_{Easy,Normal,Hard}

This script recreates an equivalent editor map at that exact package path (the -game
client loads editor packages, not the retail cooked ones).  Sublevel asset paths are
taken from MAPGATE_SUB_BASE (default: the same /Game/Maps/EA/Domination/Warehouse prefix
that retail uses; can be pointed at /Game/Maps/LevelsRebuilt/EA/Domination/Warehouse).

Env:
  MAPGATE_SUB_BASE   base asset path for the sublevels
  MAPGATE_ALL_ALWAYS 1 => add every sublevel as LevelStreamingAlwaysLoaded (preload all)
  MAPGATE_LOG        log file (default: <repo>/RE/out/levels_work/mapgate_build.log)
  MAPGATE_DRY       1 => build into a scratch path /Game/Maps/_mapgate_scratch/Warehouse
"""
import os
import sys
import time
import traceback

import unreal

MAIN = "/Game/Maps/EA/Domination/Warehouse/Warehouse"
SCRATCH = "/Game/Maps/_mapgate_scratch/Warehouse"
SUB_BASE = os.environ.get("MAPGATE_SUB_BASE", "/Game/Maps/EA/Domination/Warehouse").rstrip("/")
ALL_ALWAYS = os.environ.get("MAPGATE_ALL_ALWAYS", "") == "1"
DRY = os.environ.get("MAPGATE_DRY", "") == "1"
TARGET = SCRATCH if DRY else MAIN
LOG = os.environ.get("MAPGATE_LOG", r"C:\Users\33735\Desktop\Daily\RE\out\levels_work\mapgate_build.log")

# (relative asset, always-loaded?) -- mirrors the retail main map's streaming levels.
SUBS = [
    ("Warehouse_Art_OP", True),
    ("SEQ/Warehouse_Sequence", True),
    ("WarehouseT_MODE_Rush", False),
    ("Warehouse_MODE_Rush_PVE_Easy", False),
    ("Warehouse_MODE_Rush_PVE_Normal", False),
    ("Warehouse_MODE_Rush_PVE_Hard", False),
]


def log(*a):
    msg = " ".join(str(x) for x in a)
    with open(LOG, "a", encoding="utf-8") as f:
        f.write("[%s] %s\n" % (time.strftime("%H:%M:%S"), msg))


def main():
    log("=== make_warehouse_main_map start target=%s sub_base=%s all_always=%s dry=%s" % (TARGET, SUB_BASE, ALL_ALWAYS, DRY))
    # fresh scratch map each dry run
    if DRY and unreal.EditorAssetLibrary.does_asset_exist(TARGET):
        try:
            # delete existing scratch map files via editor API
            unreal.EditorAssetLibrary.delete_asset(TARGET)
            log("deleted existing scratch")
        except Exception as ex:
            log("delete scratch failed", ex)
    ok = bool(unreal.EditorLevelLibrary.new_level(TARGET))
    log("new_level(%s) -> %s" % (TARGET, ok))
    if not ok:
        return
    world = unreal.EditorLevelLibrary.get_editor_world()
    log("editor world:", world.get_path_name() if world else None)

    made = []
    for rel, always in SUBS:
        path = SUB_BASE + "/" + rel
        cls = unreal.LevelStreamingAlwaysLoaded if (always or ALL_ALWAYS) else unreal.LevelStreamingDynamic
        try:
            sl = unreal.EditorLevelUtils.add_level_to_world(world, path, cls)
        except Exception:
            sl = None
            log("add_level_to_world EXC %s\n%s" % (path, traceback.format_exc()[-800:]))
        loaded = False
        try:
            loaded = bool(sl and sl.get_loaded_level())
        except Exception:
            pass
        log("add %-45s class=%-26s -> %s loaded=%s" % (rel, cls.__name__, sl, loaded))
        made.append((rel, sl is not None))
        try:
            # if the level was loaded, hide it again: this is a setup-only map.
            if loaded:
                lvl = sl.get_loaded_level()
                unreal.EditorLevelUtils.set_level_visibility(lvl, False, False)
        except Exception as ex:
            log("hide failed", ex)

    # current level is the last added sublevel; switch back to the persistent level so
    # SaveCurrentLevel only writes the new main map.
    for name in ("Warehouse",):
        try:
            r = unreal.EditorLevelLibrary.set_current_level_by_name(name)
            log("set_current_level_by_name(%s) -> %s" % (name, r))
        except Exception as ex:
            log("set_current_level_by_name failed", ex)

    try:
        n_actors = len(unreal.EditorLevelLibrary.get_all_level_actors())
        log("all_level_actors (all loaded levels) =", n_actors)
    except Exception as ex:
        log("count actors failed", ex)

    try:
        saved = bool(unreal.EditorLevelLibrary.save_current_level())
    except Exception:
        saved = False
        log("save_current_level EXC\n" + traceback.format_exc()[-800:])
    log("save_current_level ->", saved)

    # verify the result from the command line afterwards with tools/levels/umap.py:
    #   exports = World + PersistentLevel + 2 LevelStreamingAlwaysLoaded + 4 LevelStreamingDynamic
    log("=== make_warehouse_main_map done saved=%s subs=%s" % (saved, made))


try:
    main()
except Exception:
    log("FATAL\n" + traceback.format_exc())
try:
    unreal.SystemLibrary.quit_editor()
except Exception:
    pass
