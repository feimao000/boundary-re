# -*- coding: utf-8 -*-
"""add_entities_in_ue.py -- run INSIDE the UE4.27 editor: load rebuilt maps, add the non-mesh entities that the
StaticMesh/Light rebuild did not cover, then save in place.

Entities added:
  * volumes: BlockingVolume, PostProcessVolume (unbound/priority/blend_weight/enabled), LightmassImportanceVolume,
    PrecomputedVisibilityVolume, TriggerVolume, PhysicsVolume  -> spawned with the exported root transform (loc/rot/scale)
  * other: BoxReflectionCapture, SphereReflectionCapture, CameraActor, TextRenderActor (Text), PlayerStart
  * skipped (recorded in stats): BP actors / gameplay volumes / DecalActor / SkeletalMeshActor / Niagara / Emitter / etc.

Config (env DSH_LEVELS_ENT_CONFIG or DSH_LEVELS_REBUILD_CONFIG): same shape as rebuild config
  {"jobs":[{"map","json","asset"}], "results_dir","log","skip_existing":true}
Writes <results_dir>/<map with __>.json with per-class counts.
"""
import unreal, json, os, sys, time, traceback, re

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from nav_bounds import load_block_reason, prepare_pass

CFG_PATH = os.environ.get("DSH_LEVELS_ENT_CONFIG", "") or os.environ.get("DSH_LEVELS_REBUILD_CONFIG", "")
with open(CFG_PATH, encoding="utf-8-sig") as f:
    CFG = json.load(f)
prepare_pass(CFG, "entities")
LOG = CFG.get("log") or os.path.join(CFG["results_dir"], "entities.log")
RESULTS = CFG["results_dir"]
os.makedirs(RESULTS, exist_ok=True)
_t0 = time.time()

def log(*a):
    line = "[%7.1fs] %s" % (time.time() - _t0, " ".join(str(x) for x in a))
    try:
        with open(LOG, "a", encoding="utf-8") as f:
            f.write(line + "\n")
    except Exception:
        pass

def V(l):
    v = unreal.Vector(); v.x = float(l[0]); v.y = float(l[1]); v.z = float(l[2]); return v

def R(r):
    x = unreal.Rotator(); x.pitch = float(r[0]); x.yaw = float(r[1]); x.roll = float(r[2]); return x

VOLS = ["BlockingVolume", "PostProcessVolume", "LightmassImportanceVolume", "PrecomputedVisibilityVolume", "TriggerVolume", "PhysicsVolume"]
OTHERS = ["BoxReflectionCapture", "SphereReflectionCapture", "CameraActor", "TextRenderActor", "PlayerStart"]
SKIP_OTHER = {"WSWaypoint", "PBTeamStart", "PBTeamStartZone", "Emitter", "SkeletalMeshActor", "NiagaraActor",
              "LevelSequenceActor", "DecalActor", "Actor", "Model", "Character"}

def spawn_one(it, stats):
    cls = it.get("cls")
    if cls not in VOLS and cls not in OTHERS:
        stats["ent_skipped_" + cls] = stats.get("ent_skipped_" + cls, 0) + 1
        stats["ent_skipped_total"] += 1
        return False
    ucls = getattr(unreal, cls, None)
    if ucls is None:
        stats["ent_no_ucls"] += 1
        return False
    try:
        actor = unreal.EditorLevelLibrary.spawn_actor_from_class(ucls, V(it["loc"]), R(it["rot"]))
    except Exception:
        actor = None
    if actor is None:
        stats["ent_spawn_fail"] += 1
        return False
    try:
        actor.set_actor_scale3d(V(it.get("scale") or [1, 1, 1]))
    except Exception:
        pass
    pr = it.get("props") or {}
    if cls == "PostProcessVolume":
        for k, py in (("bUnbound", "unbound"), ("Priority", "priority"), ("BlendWeight", "blend_weight"), ("bEnabled", "enabled")):
            if k in pr:
                try:
                    actor.set_editor_property(py, pr[k])
                except Exception:
                    pass
    if cls == "TextRenderActor":
        t = pr.get("Text") or pr.get("text")
        if isinstance(t, str):
            try:
                comps = actor.get_components_by_class(unreal.TextRenderComponent)
                if comps:
                    comps[0].set_editor_property("text", t)
            except Exception:
                pass
    try:
        actor.set_actor_label((str(it.get("name") or cls))[:100])
    except Exception:
        pass
    stats["ent_spawned"] += 1
    stats["ent_" + cls] = stats.get("ent_" + cls, 0) + 1
    return True

def main():
    log("=== entities start === config=%s jobs=%d" % (CFG_PATH, len(CFG["jobs"])))
    okn = 0
    for i, job in enumerate(CFG["jobs"]):
        rpath = os.path.join(RESULTS, job["map"].replace("/", "__") + ".json")
        if CFG.get("skip_existing", True) and os.path.exists(rpath):
            try:
                with open(rpath, encoding="utf-8-sig") as f:
                    old = json.load(f)
                if old.get("ok") and old.get("asset") == job["asset"] and "ent_spawned" in old:
                    okn += 1
                    continue
            except Exception:
                pass
        t = time.time()
        st = {"map": job["map"], "asset": job["asset"], "ok": False, "ent_spawned": 0, "ent_spawn_fail": 0,
              "ent_skipped_total": 0, "ent_no_ucls": 0}
        try:
            with open(job["json"], encoding="utf-8-sig") as f:
                data = json.load(f)
            reason = load_block_reason(CFG, job, need_nav=False, export=data)
            if reason:
                st.update(loaded=False, saved=False, nav_skip=reason, error="navigation preflight: " + reason)
            elif unreal.EditorLevelLibrary.load_level(job["asset"]):
                st["loaded"] = True
                n_before = len(unreal.EditorLevelLibrary.get_all_level_actors())
                for it in data["items"]:
                    if it.get("kind") in ("volume", "other"):
                        spawn_one(it, st)
                st["actors_before"] = n_before
                st["actors_after"] = len(unreal.EditorLevelLibrary.get_all_level_actors())
                st["saved"] = bool(unreal.EditorLevelLibrary.save_current_level())
                st["ok"] = bool(st["saved"])
            else:
                st.update(loaded=False, error="load_level failed")
        except Exception:
            st["error"] = traceback.format_exc()[-1200:]
        st["elapsed_s"] = round(time.time() - t, 1)
        with open(rpath, "w", encoding="utf-8") as f:
            json.dump(st, f, ensure_ascii=False, indent=1)
        if st.get("ok"):
            okn += 1
        log("[%d/%d] %s ok=%s spawned=%d fail=%d skipped=%d %.1fs %s" % (
            i + 1, len(CFG["jobs"]), job["map"], st.get("ok"), st.get("ent_spawned", 0), st.get("ent_spawn_fail", 0),
            st.get("ent_skipped_total", 0), st.get("elapsed_s", 0), st.get("error", "")[:200]))
    log("=== entities done === %d/%d ok" % (okn, len(CFG["jobs"])))

try:
    main()
except Exception:
    log("FATAL " + traceback.format_exc())
try:
    unreal.SystemLibrary.quit_editor()
except Exception:
    pass
