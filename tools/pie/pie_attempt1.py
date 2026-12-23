# pie_attempt1.py -- First real PIE attempt on Tutorial_Radar (ProjectBoundary rebuild)
# Runs inside the FULL editor via -ExecutePythonScript= (OnPostEngineInit timing).
# Read-only mission: never saves maps, never touches Source. Logs with PIEH: prefix.
# Timeline (slate post-tick driven):
#   T+0     introspection dump (PIE trigger candidates, API availability, level census)
#   T+2     trigger PIE via best available API candidate
#   monitor: PIE_ENTERED marker when a PlayerController exists (GWorld flips to PIE world)
#   PIE+12s / +32s : HighResShot screenshots (editor screenshot mechanism)
#   PIE+45s : console "quit" (stops PIE)
#   PIE-stop+8s : QUIT_EDITOR (graceful exit)
#   failsafe: never-entered T+180s -> simulate fallback; T+270s -> forced QUIT_EDITOR

import time
import unreal

T0 = time.time()
PIEH = "PIEH:"


def log(*a):
    try:
        unreal.log_warning(PIEH + " " + " ".join(str(x) for x in a))
    except Exception:
        print(PIEH, *a)


def safe(fn_name, fn, *a, **kw):
    try:
        return fn(*a, **kw)
    except Exception as e:
        log("ERR", fn_name, repr(e))
        return None


state = {
    "triggered": False,
    "trigger_api": None,
    "pie_entered": False,
    "pie_entered_at": 0.0,
    "pie_stopped": False,
    "simulate_fallback_tried": False,
    "quit_requested": False,
    "next_poll": 0.0,
    "next_alive_mark": 0,
    "shots_done": [],
    "breakpoint_logged": False,
}


def dump_intro():
    log("engine_version:", safe("get_engine_version", unreal.SystemLibrary.get_engine_version))
    try:
        w = unreal.EditorLevelLibrary.get_editor_world()
        log("editor_world:", w.get_path_name() if w else None)
    except Exception as e:
        log("ERR editor_world", repr(e))

    # PIE trigger candidates on EditorLevelLibrary
    cands = []
    try:
        for n in dir(unreal.EditorLevelLibrary):
            ln = n.lower()
            if ("play" in ln or "pie" in ln) and "replay" not in ln:
                cands.append(n)
    except Exception as e:
        log("ERR introspect ELL", repr(e))
    log("ELL pie/play candidates:", cands)
    log("has editor_play_simulate:", hasattr(unreal.EditorLevelLibrary, "editor_play_simulate"))
    log("has EditorLevelUtils:", hasattr(unreal, "EditorLevelUtils"))
    log("has LevelEditorSubsystem:", hasattr(unreal, "LevelEditorSubsystem"))
    log("has register_slate_post_tick_callback:", hasattr(unreal, "register_slate_post_tick_callback"))
    log("has get_game_world:", hasattr(unreal.EditorLevelLibrary, "get_game_world"))

    # level actor census (editor world): unique actor class names
    try:
        actors = unreal.EditorLevelLibrary.get_all_level_actors()
        names = {}
        for act in actors:
            cn = act.get_class().get_name()
            names[cn] = names.get(cn, 0) + 1
        top = sorted(names.items(), key=lambda kv: -kv[1])[:80]
        log("level_actor_kinds:", len(actors), "actors,", len(names), "unique classes")
        log("level_actor_census:", top)
        ps = [a.get_path_name() for a in actors if a.get_class().get_name() == "PlayerStart"]
        log("player_starts:", ps)
    except Exception as e:
        log("ERR census", repr(e))


def pick_trigger():
    """Return callable + name for the best PIE trigger available."""
    best = []
    try:
        for n in dir(unreal.EditorLevelLibrary):
            ln = n.lower()
            if "replay" in ln:
                continue
            if ("play" in ln or "pie" in ln):
                best.append(n)
    except Exception:
        pass
    # prefer anything that is not simulate; simulate is fallback-only
    for n in best:
        if "simulate" not in n:
            fn = getattr(unreal.EditorLevelLibrary, n, None)
            if callable(fn):
                return fn, n
    if hasattr(unreal.EditorLevelLibrary, "editor_play_simulate"):
        return unreal.EditorLevelLibrary.editor_play_simulate, "editor_play_simulate(SIMULATE_FALLBACK)"
    return None, None


def try_trigger():
    fn, name = pick_trigger()
    if fn is None:
        log("NO_PY_PIE_TRIGGER -- external UIA Play-button invoke is the only remaining path")
        return
    log("PIE_TRIGGER_TRY:", name)
    state["trigger_api"] = name
    try:
        fn()
        state["triggered"] = True
        log("PIE_TRIGGER_OK:", name)
    except Exception as e:
        log("PIE_TRIGGER_FAIL:", name, repr(e))


def try_simulate_fallback():
    if state["simulate_fallback_tried"]:
        return
    state["simulate_fallback_tried"] = True
    if hasattr(unreal.EditorLevelLibrary, "editor_play_simulate"):
        log("SIMULATE_FALLBACK_TRY")
        try:
            unreal.EditorLevelLibrary.editor_play_simulate()
            log("SIMULATE_FALLBACK_OK")
        except Exception as e:
            log("SIMULATE_FALLBACK_FAIL", repr(e))


def log_breakpoint_info():
    """First gameplay breakpoint evidence: PC / pawn / gamemode classes."""
    pc = safe("get_player_controller", unreal.GameplayStatics.get_player_controller, None, 0)
    if pc is None:
        return False
    log("PIE_PC_CLASS:", pc.get_class().get_name(), pc.get_path_name())
    gm = safe("get_game_mode", unreal.GameplayStatics.get_game_mode, None)
    log("PIE_GAMEMODE_CLASS:", gm.get_class().get_name() if gm else None)
    pawn = safe("get_player_pawn", unreal.GameplayStatics.get_player_pawn, None, 0)
    log("PIE_PAWN_AT_ENTER:", pawn.get_class().get_name() if pawn else None)
    return True


def shot(tag):
    key = "shot_" + tag
    if key in state["shots_done"]:
        return
    state["shots_done"].append(key)
    log("HIGHRESSHOT_REQUEST", tag)
    safe("execute_console_command", unreal.SystemLibrary.execute_console_command, None, "HighResShot 1920x1080")


def ensure_map():
    """Verify the editor world is Tutorial_Radar; open it via API if the cmdline map arg failed."""
    try:
        w = unreal.EditorLevelLibrary.get_editor_world()
        pn = w.get_path_name() if w else ""
        if "Tutorial_Radar" in pn:
            return
        log("MAP_MISMATCH:", pn, "-- opening via API")
        asset = unreal.EditorAssetLibrary.load_asset("/Game/Maps/LevelsRebuilt/EA/Tutorial/Tutorial_Radar")
        if asset is None:
            log("MAP_LOAD_FAIL: asset None")
            return
        unreal.EditorLevelLibrary.open_level(asset)
        w2 = unreal.EditorLevelLibrary.get_editor_world()
        log("MAP_AFTER_OPEN:", w2.get_path_name() if w2 else None)
    except Exception as e:
        log("ERR ensure_map", repr(e))


def tick():
    t = time.time() - T0

    # staged trigger (map verified first)
    if not state["triggered"] and t >= 2.0:
        ensure_map()
        try_trigger()

    # poll every 1.0s
    if t >= state["next_poll"]:
        state["next_poll"] = t + 1.0
        pc = safe("get_player_controller", unreal.GameplayStatics.get_player_controller, None, 0)
        if pc is not None and not state["pie_entered"]:
            state["pie_entered"] = True
            state["pie_entered_at"] = time.time()
            state["next_alive_mark"] = 10
            log("PIE_ENTERED at T+%.1fs" % t)
            if state["trigger_api"]:
                log("PIE_TRIGGER_API_WAS:", state["trigger_api"])
            log_breakpoint_info()
        elif pc is not None:
            pe = time.time() - state["pie_entered_at"]
            if pe >= state["next_alive_mark"]:
                mark = state["next_alive_mark"]
                log("PIE_ALIVE_%ds" % mark)
                if mark in (10, 30):
                    log("PIE_SURVIVED_%ds" % mark)
                    shot(str(mark))
                state["next_alive_mark"] = mark + 10
            if not state["breakpoint_logged"] and pe >= 5.0:
                state["breakpoint_logged"] = True
                pawn = safe("get_player_pawn", unreal.GameplayStatics.get_player_pawn, None, 0)
                log("GAMEPLAY_BREAKPOINT_CHECK pawn:", pawn.get_class().get_name() if pawn else "NONE (no pawn 5s after PIE)")
            if pe >= 45 and not state["pie_stopped"]:
                state["pie_stopped"] = True
                log("PIE_STOP_REQUESTED (console quit)")
                safe("exec_quit", unreal.SystemLibrary.execute_console_command, None, "quit")
            if state["pie_stopped"] and pc is None:
                log("PIE_STOPPED_CONFIRMED at PIE+%.1fs" % pe)
                if not state["quit_requested"]:
                    state["quit_requested"] = True
                    log("QUIT_EDITOR_REQUESTED")
                    safe("quit_editor", unreal.SystemLibrary.quit_editor)
        elif not state["pie_entered"]:
            pass  # still waiting for PIE

        # failsafes (only meaningful while PIE never entered)
        if not state["pie_entered"]:
            if t >= 180.0:
                try_simulate_fallback()
            if t >= 270.0 and not state["quit_requested"]:
                state["quit_requested"] = True
                log("FAILSAFE_QUIT (no PIE after 270s)")
                safe("quit_editor", unreal.SystemLibrary.quit_editor)
        else:
            pe = time.time() - state["pie_entered_at"]
            if pe >= 75.0 and not state["quit_requested"]:
                # stop path failed to confirm; force quit editor (diagnostic data already logged)
                state["quit_requested"] = True
                log("FAILSAFE_QUIT (PIE stop did not confirm within 30s)")
                safe("quit_editor", unreal.SystemLibrary.quit_editor)


log("script_entered (t0)")
dump_intro()

if hasattr(unreal, "register_slate_post_tick_callback"):
    HANDLE = unreal.register_slate_post_tick_callback(tick)
    log("slate_post_tick_registered:", HANDLE)
    log("READY_FOR_PIE")
else:
    # degraded mode: no staged timeline; trigger immediately, harness timeout is the backstop
    log("WARN no slate callback API -- degraded inline mode")
    try_trigger()
    log("READY_FOR_PIE (degraded)")
