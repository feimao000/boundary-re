# -*- coding: utf-8 -*-
"""build_nav_in_ue.py -- run INSIDE the UE4.27 full editor: load rebuilt maps, trigger navmesh build and WAIT for ticks.

The rebuild itself only places a NavMeshBoundsVolume + calls `RebuildNavigation`; `UNavigationSystemV1::Build()` is async
(needs editor ticks to finish tiling). This script uses `unreal.register_slate_post_tick_callback` to pump ticks for
`wait_seconds` per map, checks whether a RecastNavMesh actor appeared, optionally saves, then moves to the next map.

Config (env DSH_LEVELS_NAV_CONFIG or DSH_LEVELS_REBUILD_CONFIG):
  {"jobs":[{"map":"...","asset":"/Game/Maps/LevelsRebuilt/..."}], "rebuild_results_dir":"...", "results_dir":"...", "wait_seconds":25, "save":true}
Writes <results_dir>/<map with __>.json: {"map","asset","load_ok","wait_seconds","recast_found","nav_actors":[...],"saved","elapsed_s","error"}
"""
import unreal, json, os, sys, time, traceback

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from nav_bounds import load_block_reason, prepare_pass, plan_bounds

CFG_PATH = os.environ.get("DSH_LEVELS_NAV_CONFIG", "") or os.environ.get("DSH_LEVELS_REBUILD_CONFIG", "")
with open(CFG_PATH, encoding="utf-8-sig") as f:
    CFG = json.load(f)
prepare_pass(CFG, "nav")
LOG = CFG.get("log") or os.path.join(CFG["results_dir"], "nav.log")
RESULTS = CFG["results_dir"]
os.makedirs(RESULTS, exist_ok=True)
WAIT = float(CFG.get("wait_seconds", 120))
SAVE = bool(CFG.get("save", True))
_t0 = time.time()

def log(*a):
    line = "[%7.1fs] %s" % (time.time() - _t0, " ".join(str(x) for x in a))
    try:
        with open(LOG, "a", encoding="utf-8") as f:
            f.write(line + "\n")
    except Exception:
        pass

state = {"i": 0, "phase": "init", "start": 0.0, "handle": None, "job": None, "st": None, "ever_found": False}

def _ensure_nav_bounds(job, st):
    """Commandlet-built maps lack NavMeshBoundsVolume; spawn one from export positions."""
    try:
        vols = [a for a in unreal.EditorLevelLibrary.get_all_level_actors()
                if a.get_class().get_name() == "NavMeshBoundsVolume"]
        if vols:
            st["nav_bounds_spawned"] = "existing"
            return
        exp = job.get("json")
        if not exp or not os.path.exists(exp):
            st["nav_bounds_error"] = "no export json"
            return
        with open(exp, encoding="utf-8-sig") as f:
            data = json.load(f)
        mesh_locs, starts = [], []
        for it in data.get("items", []):
            loc = it.get("loc")
            if not loc:
                continue
            if it.get("kind") == "static_mesh":
                mesh_locs.append(loc)
            if it.get("cls") == "PlayerStart":
                starts.append(loc)
        plan = plan_bounds(mesh_locs, starts)
        st.update(plan)
        if "nav_skip" in plan:
            st["nav_bounds_error"] = plan["nav_skip"]
            return
        ctr, target = plan["nav_center"], plan["nav_target_extent"]
        actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
            unreal.NavMeshBoundsVolume, unreal.Vector(*ctr), unreal.Rotator(0, 0, 0))
        if actor is None:
            st["nav_bounds_error"] = "spawn failed"
            return
        _, extent = actor.get_actor_bounds(False)
        if extent.x < 1.0 or extent.y < 1.0 or extent.z < 1.0:
            st["nav_bounds_error"] = "invalid brush %r" % (extent,)
            unreal.EditorLevelLibrary.destroy_actor(actor)
            return
        actor.set_actor_scale3d(unreal.Vector(
            target[0] / extent.x, target[1] / extent.y, target[2] / extent.z))
        st["nav_bounds_spawned"] = "spawned"
        st["nav_center"] = ctr
        st["nav_target_extent"] = target
    except Exception:
        st["nav_bounds_error"] = traceback.format_exc()[-300:]


def _recast_actors():
    names = []
    try:
        for a in unreal.EditorLevelLibrary.get_all_level_actors():
            cn = ""
            try:
                cn = a.get_class().get_name()
            except Exception:
                pass
            if "RecastNavMesh" in cn or "NavigationData" in cn:
                try:
                    names.append("%s[%s]" % (a.get_name(), cn))
                except Exception:
                    names.append(cn)
    except Exception:
        pass
    return names

def _write_result(st):
    with open(os.path.join(RESULTS, st["map"].replace("/", "__") + ".json"), "w", encoding="utf-8") as f:
        json.dump(st, f, ensure_ascii=False, indent=1)

def _finish():
    state["phase"] = "done"
    if state["handle"] is not None:
        try:
            unreal.unregister_slate_post_tick_callback(state["handle"])
        except Exception:
            pass
    log("=== nav done ===")
    unreal.SystemLibrary.quit_editor()


def _start_next():
    state["phase"] = "loading"
    while state["i"] < len(CFG["jobs"]):
        job = CFG["jobs"][state["i"]]
        st = {"map": job["map"], "asset": job["asset"], "load_ok": False, "wait_seconds": WAIT,
              "recast_found": False, "nav_actors": [], "saved": False, "elapsed_s": 0.0}
        reason = load_block_reason(CFG, job, need_nav=True)
        if not reason:
            break
        st.update(nav_skip=reason, error="navigation preflight: " + reason)
        _write_result(st)
        log("skip before load", job["map"], reason)
        state["i"] += 1
    else:
        _finish()
        return
    state["job"] = job
    state["st"] = st
    state["ever_found"] = False
    try:
        st["load_ok"] = bool(unreal.EditorLevelLibrary.load_level(job["asset"]))
        world = unreal.EditorLevelLibrary.get_editor_world()
        st["world"] = world.get_path_name() if world else None
        if st["load_ok"] and world:
            _ensure_nav_bounds(job, st)
            try:
                unreal.SystemLibrary.execute_console_command(world, "RebuildNavigation")
                st["cmd_ok"] = True
            except Exception as e:
                st["cmd_ok"] = False
                st["cmd_error"] = repr(e)
            acts = _recast_actors()
            st["nav_actors_initial"] = acts
            log("map %s loaded; initial nav actors=%s; RebuildNavigation issued" % (job["map"], acts))
        else:
            log("map %s load_level=False -> skip" % job["map"])
            st["error"] = "load_level failed"
    except Exception:
        st["error"] = traceback.format_exc()[-900:]
        log("start exception " + st["error"][-300:])
    if st.get("error") or not st.get("cmd_ok"):
        _write_result(st)
        state["i"] += 1
        state["phase"] = "next"
        return
    state["start"] = time.monotonic()
    state["phase"] = "wait"

def tick(*args):
    try:
        if state["phase"] == "next":
            _start_next()
            return
        if state["phase"] != "wait":
            return
        st = state["st"]
        el = time.monotonic() - state["start"]
        if int(el * 2) != int((el - 0.02) * 2):
            acts = _recast_actors()
            if acts:
                state["ever_found"] = True
                st["nav_actors"] = acts
        if el >= WAIT:
            state["phase"] = "saving"
            st["elapsed_s"] = round(el, 1)
            st["nav_actors"] = _recast_actors()
            st["recast_found"] = bool(st["nav_actors"])
            st["ever_found"] = state["ever_found"]
            if SAVE and st.get("load_ok"):
                try:
                    st["saved"] = bool(unreal.EditorLevelLibrary.save_current_level())
                except Exception as e:
                    st["saved"] = False
                    st["save_error"] = repr(e)
            _write_result(st)
            log("map %s wait=%.1fs recast_found=%s nav_actors=%s saved=%s" % (
                st["map"], st["elapsed_s"], st["recast_found"], st["nav_actors"][:4], st["saved"]))
            state["i"] += 1
            state["phase"] = "next"
    except Exception:
        log("tick exception " + traceback.format_exc()[-500:])
        _finish()

def main():
    log("=== nav build start === config=%s jobs=%d wait=%ss" % (CFG_PATH, len(CFG["jobs"]), WAIT))
    try:
        state["handle"] = unreal.register_slate_post_tick_callback(tick)
        log("registered tick callback")
    except Exception:
        log("register tick callback FAILED " + traceback.format_exc()[-500:])
        raise
    _start_next()

try:
    main()
except Exception:
    log("FATAL " + traceback.format_exc())
    try:
        unreal.SystemLibrary.quit_editor()
    except Exception:
        pass
