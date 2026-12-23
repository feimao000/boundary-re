# pie_boot.py -- runs INSIDE the editor via [Python] +StartupScripts config injection
# (exec(open(...).read()) -- UE 4.27 runs StartupScripts via ExecPythonCommand at python init,
# which is BEFORE the first tick => EditorLevelLibrary etc. are delayed-cast and only appear
# after FPyWrapperTypeReinstancer processes pending types a few ticks in. All access is lazy.)
# Timeline: wait types -> wait Tutorial_Radar -> try real PIE API candidates -> 90s manual
# Play window (log asks a watching human to press Play/Alt+P) -> editor_play_simulate
# fallback -> PIE telemetry via PlayerController detection (simulate time-based) ->
# HighResShot at PIE+12/32s (real PIE only) -> stop at PIE+45s -> QUIT_EDITOR -> failsafes.
import json
import os
import time
import unreal

LOGPFX = "PIEH:"
T0 = time.time()
STATUS_PATH = "C:/PiePIE/pie_status.json"
TRIGGER_FLAG = "C:/PiePIE/pie_trigger.flag"


def log(msg):
    try:
        unreal.log_warning(LOGPFX + " " + msg)
    except Exception as ex:
        print(LOGPFX, "logfail", repr(ex))


def safe(name, fn, *a, **kw):
    try:
        return fn(*a, **kw)
    except Exception as ex:
        log("ERR %s %r" % (name, ex))
        return None


state = {
    "phase": "boot",
    "introspected": False,
    "candidates": [],
    "real_trigger_api": None,
    "has_simulate": False,
    "has_level_utils": False,
    "map_ready": False,
    "map_now": None,
    "mode": None,            # "pie" (real) or "simulate"
    "triggered": False,
    "trigger_api": None,
    "pie_entered": False,
    "pie_entered_at": 0.0,
    "sim_entered_at": 0.0,
    "pie_stopped": False,
    "quit_requested": False,
    "pc_class": None, "gamemode_class": None, "pawn_class": None,
    "alive_marks": [], "shots": [],
    "census_kinds": 0, "census_actors": 0, "player_starts": [],
    "next_alive_mark": 10,
    "map_ready_at": 0.0,
    "manual_window_until": 0.0,
    "last_log": 0.0,
    "last_types_log": 0.0,
    "errors": [],
}


def write_status():
    try:
        with open(STATUS_PATH, "w", encoding="utf-8") as f:
            json.dump(state, f, ensure_ascii=False)
    except Exception as ex:
        log("ERR write_status %r" % ex)


def ell():
    return getattr(unreal, "EditorLevelLibrary", None)


def introspect():
    e = ell()
    if e is None:
        return False
    try:
        cands = []
        for n in dir(e):
            ln = n.lower()
            if "replay" in ln:
                continue
            if "play" in ln or "pie" in ln:
                cands.append(n)
        real = [n for n in cands if "play" in ln_of(n) and "simulate" not in ln_of(n) and "end" not in ln_of(n)]
        state["candidates"] = cands
        state["has_simulate"] = "editor_play_simulate" in cands
        state["real_trigger_api"] = real[0] if real else None
        state["has_level_utils"] = hasattr(unreal, "EditorLevelUtils")
        state["introspected"] = True
        log("candidates %s real=%s simulate=%s level_utils=%s" %
            (cands, state["real_trigger_api"], state["has_simulate"], state["has_level_utils"]))
        return True
    except Exception as ex:
        state["errors"].append(repr(ex))
        log("ERR introspect %r" % ex)
        return False


def ln_of(name):
    return name.lower()


def do_census():
    e = ell()
    if e is None:
        return
    try:
        actors = e.get_all_level_actors()
        names = {}
        ws_actor = None
        for act in actors:
            cn = act.get_class().get_name()
            names[cn] = names.get(cn, 0) + 1
            if cn == "WorldSettings":
                ws_actor = act
        state["census_actors"] = len(actors)
        state["census_kinds"] = len(names)
        top = sorted(names.items(), key=lambda kv: -kv[1])[:60]
        log("census %d actors %d kinds" % (len(actors), len(names)))
        log("census_detail %s" % top)
        state["player_starts"] = [a.get_path_name() for a in actors if a.get_class().get_name() == "PlayerStart"]
        log("player_starts %s" % state["player_starts"])
        # GameMode decision-chain probe (find_object based; WorldSettings is not a level actor)
        try:
            e2 = e.get_editor_world()
            pn = e2.get_path_name() if e2 else ""
            ws = unreal.find_object(None, pn + ":PersistentLevel.WorldSettings")
            if ws:
                ov = getattr(ws, "game_mode_override", "NO_ATTR")
                log("WS_GameModeOverride %s" % (ov.get_path_name() if hasattr(ov, "get_path_name") else ov))
                dm = getattr(ws, "default_game_mode", "NO_ATTR")
                log("WS_DefaultGameMode %s" % (dm.get_path_name() if hasattr(dm, "get_path_name") else dm))
            else:
                log("WS_NOT_FOUND %s" % (pn + ":PersistentLevel.WorldSettings"))
        except Exception as ex:
            log("ERR ws_probe %r" % ex)
        try:
            gms = unreal.find_object(None, "/Script/EngineSettings.Default__GameMapsSettings")
            if gms:
                log("GMS_global_default_game_mode %s" % getattr(gms, "global_default_game_mode", "NO_ATTR"))
                log("GMS_game_default_map %s" % getattr(gms, "game_default_map", "NO_ATTR"))
            else:
                log("GMS_CDO_NOT_FOUND")
        except Exception as ex:
            log("ERR gms_probe %r" % ex)
        try:
            inst = unreal.GameMapsSettings.get_game_maps_settings()
            log("GMS_LIVE_global_default_game_mode %s" % getattr(inst, "global_default_game_mode", "NO_ATTR"))
        except Exception as ex:
            log("ERR gms_live %r" % ex)
        try:
            # python find_object CANNOT find UClass objects -- load_class is the way
            for cls_name in ("/Script/ProjectBoundary.APBGameMode",
                             "/Script/ProjectBoundary.WSWaypointManager",
                             "/Script/ProjectBoundary.PBGameInstance",
                             "/Script/ProjectBoundary.APBGameMode_Menu"):
                o = safe("load_class", unreal.load_class, None, cls_name)
                log("PROBE_load_class %s -> %s" % (cls_name, o.get_path_name() if o else "NOT_FOUND"))
        except Exception as ex:
            log("ERR loadclass_probe %r" % ex)
        try:
            log("PROBE_hasattr APBGameMode=%s WSWaypointManager=%s GameMapsSettings=%s PBGameMode=%s" % (
                hasattr(unreal, "APBGameMode"), hasattr(unreal, "WSWaypointManager"),
                hasattr(unreal, "GameMapsSettings"), hasattr(unreal, "PBGameMode")))
            try:
                pb = getattr(unreal, "PBGameMode", None)
                if pb is not None and hasattr(pb, "get_path_name"):
                    log("PROBE_PyPBGameMode path=%s class=%s" % (pb.get_path_name(), pb.get_class().get_name()))
            except Exception as ex:
                log("ERR pbgm_probe %r" % ex)
            lc = safe("load_class", unreal.load_class, None, "/Script/ProjectBoundary.APBGameMode")
            log("PROBE_load_class APBGameMode %s" % (lc.get_path_name() if lc else "FAILED"))
            gmc = getattr(unreal, "GameMapsSettings", None)
            if gmc:
                names = [n for n in dir(gmc) if "game" in n.lower()][:12]
                log("PROBE_GameMapsSettings_attrs %s" % names)
            # ground truth: enumerate live UClasses deriving GameModeBase
            try:
                it = unreal.ClassIterator(unreal.GameModeBase)
                gm = []
                for cls in it:
                    try:
                        outer = cls.get_outermost() if hasattr(cls, "get_outermost") else None
                        pk = outer.get_name() if outer else "?"
                        gm.append("%s(%s)" % (cls.get_name(), pk))
                    except Exception:
                        continue
                log("PROBE_live_gamemode_count %d" % len(gm))
                for chunk_start in range(0, min(len(gm), 60), 10):
                    log("PROBE_live_gamemode %s" % gm[chunk_start:chunk_start + 10])
            except Exception as ex:
                log("ERR classiter %r" % ex)
        except Exception as ex:
            log("ERR probe2 %r" % ex)
    except Exception as ex:
        log("ERR census %r" % ex)


def do_census_game_world():
    e = ell()
    if e is None:
        return
    try:
        gw = e.get_game_world()
        if gw is None:
            log("game_world NONE (no play world)")
            return
        log("game_world %s" % gw.get_path_name())
        acts = unreal.GameplayStatics.get_all_actors_of_class(gw, unreal.Actor)
        names = {}
        for act in acts:
            cn = act.get_class().get_name()
            names[cn] = names.get(cn, 0) + 1
        top = sorted(names.items(), key=lambda kv: -kv[1])[:40]
        log("game_census %d actors %d kinds" % (len(acts), len(names)))
        log("game_census_detail %s" % top)
    except Exception as ex:
        log("ERR game_census %r" % ex)


def shot(tag):
    key = "shot_" + str(tag)
    if key in state["shots"]:
        return
    state["shots"].append(key)
    log("HIGHRESSHOT %s" % tag)
    safe("cmd", unreal.SystemLibrary.execute_console_command, None, "HighResShot 1920x1080")


def trigger(name):
    e = ell()
    if e is None:
        return False
    state["trigger_api"] = name
    state["triggered"] = True
    log("TRIGGER_TRY %s" % name)
    try:
        if name == "editor_play_simulate":
            e.editor_play_simulate()
        else:
            getattr(e, name)()
        state["sim_entered_at"] = time.time()
        if name == "editor_play_simulate":
            state["mode"] = "simulate"
            log("SIMULATE_TRIGGERED")
        else:
            log("TRIGGER_OK %s (awaiting PIE world)" % name)
        return True
    except Exception as ex:
        log("TRIGGER_FAIL %s %r" % (name, ex))
        state["triggered"] = False
        return False


def tick(delta_time=None):  # 4.27 slate post-tick callbacks receive one arg (delta time)
    t = time.time() - T0

    # ---- phase 0: delayed python types ----
    if not state["introspected"]:
        if not introspect():
            if t - state["last_types_log"] >= 10.0:
                state["last_types_log"] = t
                log("TYPES_PENDING T+%.0fs" % t)
                try:
                    names = dir(unreal)
                    log("probe len(dir(unreal))=%d" % len(names))
                    sel = [n for n in names if "Editor" in n or "Level" in n][:25]
                    log("probe editor-ish names=%s" % sel)
                    import sys as _sys
                    log("probe sys.modules unreal_*=%s" % [m for m in _sys.modules if m.startswith("unreal")][:12])
                    ed = _sys.modules.get("unreal_editor")
                    log("probe unreal_editor=%s names=%s" % (
                        bool(ed), [n for n in dir(ed) if not n.startswith("_")][:20] if ed else None))
                    log("probe attrs: EditorLevelLibrary=%s EditorActorSubsystem=%s LevelEditorSubsystem=%s editor=%s" % (
                        hasattr(unreal, "EditorLevelLibrary"), hasattr(unreal, "EditorActorSubsystem"),
                        hasattr(unreal, "LevelEditorSubsystem"), hasattr(unreal, "editor")))
                except Exception as ex:
                    log("probe ERR %r" % ex)
            write_status()
            return

    # ---- phase 1: map ready? ----
    if not state["map_ready"]:
        e = ell()
        try:
            w = e.get_editor_world()
            pn = w.get_path_name() if w else ""
            state["map_now"] = pn
            if "Tutorial_Radar" in pn:
                state["map_ready"] = True
                state["map_ready_at"] = time.time()
                state["manual_window_until"] = time.time() + 3.0 + 240.0
                log("MAP_READY T+%.1fs %s" % (t, pn))
                do_census()
                if state["real_trigger_api"]:
                    log("REAL_API_AVAILABLE %s -- will trigger at map_ready+3s" % state["real_trigger_api"])
                else:
                    log("NO_PY_REAL_TRIGGER -- MANUAL PLAY WINDOW OPEN 240s (press Play button or Alt+P NOW; NO simulate fallback this round)")
        except Exception as ex:
            if t - state["last_log"] >= 4.5:
                state["last_log"] = t
                log("MAP_WAITING T+%.0fs current=%s err=%r" % (t, state.get("map_now"), ex))
        write_status()
        return

    # ---- phase 2: trigger ----
    if not state["triggered"]:
        if state["real_trigger_api"] and time.time() >= state["map_ready_at"] + 3.0:
            trigger(state["real_trigger_api"])
        elif not state["real_trigger_api"]:
            if os.path.exists(TRIGGER_FLAG):
                try:
                    want = open(TRIGGER_FLAG, encoding="utf-8").read().strip()
                except OSError:
                    want = ""
                if want:
                    try:
                        os.remove(TRIGGER_FLAG)
                    except OSError:
                        pass
                    trigger(want if want != "SIMULATE" else "editor_play_simulate")
            if not state["triggered"] and time.time() > state["manual_window_until"]:
                log("MANUAL_WINDOW_EXPIRED -- NO_SIMULATE_FALLBACK (true-PIE round); quitting editor")
                if not state["quit_requested"]:
                    state["quit_requested"] = True
                    safe("quit_editor", unreal.SystemLibrary.quit_editor)

    # ---- phase 3: PIE telemetry ----
    if state["triggered"]:
        gs = getattr(unreal, "GameplayStatics", None)
        pc = safe("gpc", gs.get_player_controller, None, 0) if gs else None
        if pc is not None and not state["pie_entered"]:
            state["pie_entered"] = True
            state["mode"] = "pie"
            state["pie_entered_at"] = time.time()
            state["pc_class"] = pc.get_class().get_name()
            log("PIE_ENTERED T+%.1fs pc=%s trigger=%s" % (t, state["pc_class"], state["trigger_api"]))
            gm = safe("gm", gs.get_game_mode, None)
            state["gamemode_class"] = gm.get_class().get_name() if gm else None
            log("gamemode %s" % state["gamemode_class"])
        elif pc is not None:
            pe = time.time() - state["pie_entered_at"]
            if pe >= state["next_alive_mark"]:
                mark = state["next_alive_mark"]
                log("PIE_ALIVE_%ds" % mark)
                state["alive_marks"].append(mark)
                if mark in (10, 30):
                    log("PIE_SURVIVED_%ds" % mark)
                    shot(mark)
                if mark >= 10:
                    do_census_game_world()
                if mark == 10:
                    pawn = safe("pawn", gs.get_player_pawn, None, 0)
                    state["pawn_class"] = pawn.get_class().get_name() if pawn else "NONE_at_10s"
                    log("pawn %s" % state["pawn_class"])
                state["next_alive_mark"] = mark + 10
            if pe >= 45 and not state["pie_stopped"]:
                state["pie_stopped"] = True
                log("PIE_STOP_REQUESTED")
                safe("quit_cmd", unreal.SystemLibrary.execute_console_command, None, "quit")
            if state["pie_stopped"] and pc is None:
                log("PIE_STOPPED_CONFIRMED")
                if not state["quit_requested"]:
                    state["quit_requested"] = True
                    log("QUIT_EDITOR_REQUESTED")
                    safe("quit_editor", unreal.SystemLibrary.quit_editor)
        elif state["mode"] == "simulate":
            se = time.time() - state["sim_entered_at"]
            if se >= state["next_alive_mark"]:
                mark = state["next_alive_mark"]
                state["alive_marks"].append(mark)
                log("SIMULATE_ALIVE_%ds" % mark)
                if mark >= 10:
                    do_census_game_world()  # every mark: catch late-spawning project classes
                if mark >= 30 and not state["pie_stopped"]:
                    state["pie_stopped"] = True
                    log("SIMULATE_STOP_REQUESTED (quit editor directly; no PC in simulate)")
                    if not state["quit_requested"]:
                        state["quit_requested"] = True
                        safe("quit_editor", unreal.SystemLibrary.quit_editor)
                state["next_alive_mark"] = mark + 10

        # editor-exit failsafes
        if not state["quit_requested"]:
            if state["mode"] == "pie" and state["pie_entered"]:
                pe = time.time() - state["pie_entered_at"]
                if pe >= 75.0:
                    state["quit_requested"] = True
                    log("FAILSAFE_QUIT_pie_stop_unconfirmed")
                    safe("quit_editor", unreal.SystemLibrary.quit_editor)
            if t >= 360.0:
                state["quit_requested"] = True
                log("FAILSAFE_QUIT_global_360s")
                safe("quit_editor", unreal.SystemLibrary.quit_editor)
    write_status()


log("boot_entered engine=%s" % safe("ver", unreal.SystemLibrary.get_engine_version))
if hasattr(unreal, "register_slate_post_tick_callback"):
    H = unreal.register_slate_post_tick_callback(tick)
    log("slate_registered %s phase=waiting_types" % H)
    log("READY_FOR_TRIGGER")
else:
    log("FATAL no slate callback API")
write_status()
