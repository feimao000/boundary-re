# pie_payload.py -- IN-EDITOR telemetry payload delivered via python remote execution.
# Registers a slate post-tick timeline: PIE detection, alive marks, HighResShots, staged quit.
# Writes live state to C:\PiePIE\pie_status.json for the external driver to read.
import json
import time
import unreal

LOGPFX = "PIEH:"
T0 = time.time()
STATUS_PATH = r"C:\PiePIE\pie_status.json"


def log(msg):
    try:
        unreal.log_warning(LOGPFX + " " + msg)
    except Exception as e:
        print(LOGPFX, "logfail", repr(e))


def safe(name, fn, *a, **kw):
    try:
        return fn(*a, **kw)
    except Exception as e:
        log("ERR %s %r" % (name, e))
        return None


state = {
    "candidates": [],
    "real_trigger_api": None,
    "has_level_utils": False,
    "has_simulate": False,
    "pie_entered": False,
    "pie_entered_at": 0.0,
    "pie_stopped": False,
    "quit_requested": False,
    "triggered": False,
    "trigger_api": None,
    "pc_class": None,
    "gamemode_class": None,
    "pawn_class": None,
    "alive_marks": [],
    "shots": [],
    "map_at_start": None,
    "map_now": None,
    "last_poll": 0.0,
    "next_alive_mark": 10,
    "worlds_seen": [],
}


def write_status():
    try:
        with open(STATUS_PATH, "w", encoding="utf-8") as f:
            json.dump({k: v for k, v in state.items()}, f, ensure_ascii=False)
    except Exception as e:
        log("ERR write_status %r" % e)


# ---- intro ----
log("payload_entered engine=%s" % safe("ver", unreal.SystemLibrary.get_engine_version))
try:
    w = unreal.EditorLevelLibrary.get_editor_world()
    state["map_at_start"] = w.get_path_name() if w else None
    log("editor_world %s" % state["map_at_start"])
except Exception as e:
    log("ERR world %r" % e)

cands = []
try:
    for n in dir(unreal.EditorLevelLibrary):
        ln = n.lower()
        if "replay" in ln:
            continue
        if "play" in ln or "pie" in ln:
            cands.append(n)
    real = [n for n in cands if "simulate" not in n]
    state["candidates"] = cands
    state["has_simulate"] = "editor_play_simulate" in cands
    state["real_trigger_api"] = real[0] if real else None
except Exception as e:
    log("ERR introspect %r" % e)
state["has_level_utils"] = hasattr(unreal, "EditorLevelUtils")
log("candidates %s" % state["candidates"])
log("real_trigger_api %s has_simulate %s has_level_utils %s" %
    (state["real_trigger_api"], state["has_simulate"], state["has_level_utils"]))

# level actor census
try:
    actors = unreal.EditorLevelLibrary.get_all_level_actors()
    names = {}
    for act in actors:
        cn = act.get_class().get_name()
        names[cn] = names.get(cn, 0) + 1
    top = sorted(names.items(), key=lambda kv: -kv[1])[:60]
    log("census %d actors %d kinds" % (len(actors), len(names)))
    log("census_detail %s" % top)
    log("player_starts %s" % [a.get_path_name() for a in actors if a.get_class().get_name() == "PlayerStart"])
except Exception as e:
    log("ERR census %r" % e)

write_status()


def shot(tag):
    key = "shot_" + str(tag)
    if key in state["shots"]:
        return
    state["shots"].append(key)
    log("HIGHRESSHOT %s" % tag)
    safe("cmd", unreal.SystemLibrary.execute_console_command, None, "HighResShot 1920x1080")


def ensure_map():
    try:
        w = unreal.EditorLevelLibrary.get_editor_world()
        pn = w.get_path_name() if w else ""
        state["map_now"] = pn
        if "Tutorial_Radar" in pn:
            return
        log("MAP_MISMATCH %s -- opening via API" % pn)
        asset = safe("load", unreal.EditorAssetLibrary.load_asset,
                     "/Game/Maps/LevelsRebuilt/EA/Tutorial/Tutorial_Radar")
        if asset:
            safe("open", unreal.EditorLevelLibrary.open_level, asset)
    except Exception as e:
        log("ERR ensure_map %r" % e)


def tick():
    t = time.time() - T0
    if t >= state["last_poll"] + 1.0 or state["last_poll"] == 0.0:
        state["last_poll"] = t
        pc = safe("gpc", unreal.GameplayStatics.get_player_controller, None, 0)
        if pc is not None and not state["pie_entered"]:
            state["pie_entered"] = True
            state["pie_entered_at"] = time.time()
            state["pc_class"] = pc.get_class().get_name()
            log("PIE_ENTERED T+%.1fs pc=%s trigger=%s" % (t, state["pc_class"], state["trigger_api"]))
            gm = safe("gm", unreal.GameplayStatics.get_game_mode, None)
            state["gamemode_class"] = gm.get_class().get_name() if gm else None
            log("gamemode %s" % state["gamemode_class"])
        elif pc is not None:
            pe = time.time() - state["pie_entered_at"]
            if pe >= state["next_alive_mark"]:
                log("PIE_ALIVE_%ds" % state["next_alive_mark"])
                state["alive_marks"].append(state["next_alive_mark"])
                if state["next_alive_mark"] in (10, 30):
                    log("PIE_SURVIVED_%ds" % state["next_alive_mark"])
                    shot(state["next_alive_mark"])
                if state["next_alive_mark"] == 10:
                    pawn = safe("pawn", unreal.GameplayStatics.get_player_pawn, None, 0)
                    state["pawn_class"] = pawn.get_class().get_name() if pawn else "NONE_after_5s_10s"
                    log("pawn %s" % state["pawn_class"])
                state["next_alive_mark"] += 10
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
        if not state["pie_entered"] and t >= 300.0 and not state["quit_requested"]:
            state["quit_requested"] = True
            log("FAILSAFE_QUIT_no_pie_after_300s")
            safe("quit_editor", unreal.SystemLibrary.quit_editor)
        if state["pie_entered"] and not state["quit_requested"]:
            pe = time.time() - state["pie_entered_at"]
            if pe >= 75.0:
                state["quit_requested"] = True
                log("FAILSAFE_QUIT_pie_stop_unconfirmed")
                safe("quit_editor", unreal.SystemLibrary.quit_editor)
        write_status()


if hasattr(unreal, "register_slate_post_tick_callback"):
    H = unreal.register_slate_post_tick_callback(tick)
    log("slate_registered %s" % H)
    log("READY_FOR_TRIGGER")
    write_status()
else:
    log("FATAL no slate callback API")
    write_status()
