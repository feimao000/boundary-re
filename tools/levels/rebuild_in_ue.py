# -*- coding: utf-8 -*-
"""rebuild_in_ue.py -- run INSIDE the UE4.27 editor (via run_ue_python.ps1 / -ExecCmds="py ...").

Reads a config JSON (env var DSH_LEVELS_REBUILD_CONFIG) and rebuilds .umap maps from the
entity exports produced by export_levels.py:

  StaticMeshActor per exported StaticMeshComponent / per ISM instance
  PointLight / RectLight / SpotLight / DirectionalLight / ExponentialHeightFog / SkyLight
  PlayerStart
  NavMeshBoundsVolume covering the map's playable bounds (approximate)

Mesh resolution: engine /Engine/BasicShapes/* assets are used directly; /Game/... meshes are
replaced by a placeholder cube unless a remap (orig mesh -> imported UE asset) is supplied.
Materials/textures are not reapplied (gap; see levels.md).

Config schema:
{
  "jobs": [{"map": "EA/Domination/Warehouse/Warehouse_Art_OP", "json": "<export json>", "asset": "/Game/Maps/LevelsRebuilt/..."}],
  "results_dir": "<dir>", "log": "<file>", "max_items": 0, "skip_existing": true,
  "remap": {"/Game/...Mesh.Mesh": "/Game/.../SM_Mesh"},
  "placeholder_mesh": "/Engine/BasicShapes/Cube", "nav": true, "verbose": true
}
"""
import unreal, json, os, sys, time, traceback, re

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from nav_bounds import START_TYPES, check_rebuild, plan_bounds, safe_extent, vector

BP_MESH_TABLE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "ism_bp_mesh.json")
BP_MESH = json.load(open(BP_MESH_TABLE, encoding="utf-8")) if os.path.exists(BP_MESH_TABLE) else {}
CFG_PATH = os.environ.get("DSH_LEVELS_REBUILD_CONFIG", "")
if not CFG_PATH or not os.path.exists(CFG_PATH):
    # fallback: look for default config next to script
    CFG_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "rebuild_config.json")
with open(CFG_PATH, encoding="utf-8-sig") as f:
    CFG = json.load(f)
LOG = CFG.get("log") or os.path.join(CFG["results_dir"], "rebuild.log")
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

def C(rgba):
    c = unreal.Color()
    c.r = int(rgba[0]); c.g = int(rgba[1]); c.b = int(rgba[2]); c.a = int(rgba[3]) if len(rgba) > 3 else 255
    return c

def LC(rgba):
    c = unreal.LinearColor()
    c.r = float(rgba[0]); c.g = float(rgba[1]); c.b = float(rgba[2]); c.a = float(rgba[3]) if len(rgba) > 3 else 1.0
    return c

MOB = {"STATIC": unreal.ComponentMobility.STATIC, "STATIONARY": unreal.ComponentMobility.STATIONARY, "MOVABLE": unreal.ComponentMobility.MOVABLE}
LIGHT_UNIT = None
if hasattr(unreal, "LightUnits"):
    LIGHT_UNIT = {"CANDELAS": unreal.LightUnits.CANDELAS, "LUMENS": unreal.LightUnits.LUMENS, "UNITLESS": unreal.LightUnits.UNITLESS}

def mobility_of(v):
    if isinstance(v, int):
        return [unreal.ComponentMobility.STATIC, unreal.ComponentMobility.STATIONARY, unreal.ComponentMobility.MOVABLE][max(0, min(2, v))]
    s = str(v).split("::")[-1].upper()
    return MOB.get(s, unreal.ComponentMobility.STATIC)

def snake(name):
    n = name
    if len(n) > 1 and n[0] == "b" and n[1].isupper():
        n = n[1:]
    s = re.sub(r"(?<=[a-z0-9])([A-Z])", r"_\1", n)
    s = re.sub(r"(?<=[A-Z])([A-Z][a-z])", r"_\1", s)
    return s.lower()

_mesh_cache = {}
_mesh_warned = set()
PLACEHOLDER = CFG.get("placeholder_mesh", "/Engine/BasicShapes/Cube")
REMAP = CFG.get("remap", {})
ENGINE_ALIAS = {"Cube1": "Cube"}
PREFER_ORIG = bool(CFG.get("prefer_original_mesh", False))
APPLY_MAT = bool(CFG.get("apply_materials", False))
MESH_DEFAULTS = {}
_md_file = CFG.get("mesh_defaults_file") or ""
if APPLY_MAT and _md_file and os.path.exists(_md_file):
    try:
        with open(_md_file, encoding="utf-8-sig") as f:
            MESH_DEFAULTS = json.load(f)
    except Exception:
        MESH_DEFAULTS = {}
_mat_cache = {}

def load_material(ref):
    """load original /Game/... (or /Engine/...) material asset; None if not loadable/valid."""
    if not isinstance(ref, str) or not ref:
        return None
    if ref in _mat_cache:
        return _mat_cache[ref]
    mat = None
    base = ref.split(".")[0]
    if base.startswith("/Game/") or base.startswith("/Engine/"):
        try:
            mat = unreal.load_asset(base)
        except Exception:
            mat = None
    _mat_cache[ref] = mat
    return mat

def resolve_mesh(orig):
    """returns (asset or None, how) ; how in engine|remap|placeholder|missing"""
    if not orig:
        return None, "missing"
    if orig in _mesh_cache:
        return _mesh_cache[orig]
    res = (None, "missing")
    base = orig.split(".")[0]
    if PREFER_ORIG and orig.startswith("/Game/"):
        # original cooked StaticMesh from the game content tree (authoritative material slots + LODs)
        try:
            mo = unreal.load_asset(base)
            if mo is not None:
                res = (mo, "orig")
        except Exception:
            pass
    rp = None if res[0] is not None else (REMAP.get(orig) or REMAP.get(base))
    if rp:
        try:
            m = unreal.load_asset(rp)
            if m:
                res = (m, "remap")
        except Exception:
            pass
    if res[0] is None and orig.startswith("/Engine/"):
        base = orig.split(".")[0]
        nm = base.rsplit("/", 1)[-1]
        cand = [base]
        if nm in ENGINE_ALIAS:
            cand = [base.rsplit("/", 1)[0] + "/" + ENGINE_ALIAS[nm]]
        for c in cand:
            try:
                m = unreal.load_asset(c)
                if m:
                    res = (m, "engine"); break
            except Exception:
                pass
    if res[0] is None and orig.startswith("/Engine/"):
        # unknown engine mesh: fall back to placeholder
        try:
            m = unreal.load_asset(PLACEHOLDER)
            if m: res = (m, "placeholder")
        except Exception:
            pass
    if res[0] is None:
        try:
            m = unreal.load_asset(PLACEHOLDER)
            if m: res = (m, "placeholder")
        except Exception:
            pass
    _mesh_cache[orig] = res
    return res

def set_props(comp, props, stats):
    for k, val in (props or {}).items():
        py = snake(k)
        try:
            cur = comp.get_editor_property(py)
        except Exception:
            stats["prop_unknown"] += 1
            continue
        try:
            nv = val
            tname = type(cur).__name__
            if tname == "Color":
                if isinstance(val, (list, tuple)) and len(val) >= 3:
                    nv = C(val)
                else:
                    continue
            elif tname == "LinearColor":
                if isinstance(val, (list, tuple)) and len(val) >= 3:
                    nv = LC(val)
                else:
                    continue
            elif isinstance(cur, bool):
                nv = bool(val)
            elif isinstance(cur, int):
                nv = int(val)
            elif isinstance(cur, float):
                nv = float(val)
            elif tname == "ComponentMobility":
                nv = mobility_of(val)
            elif tname == "LightUnits":
                if LIGHT_UNIT is None: continue
                nv = LIGHT_UNIT.get(str(val).split("::")[-1].upper())
                if nv is None: continue
            elif isinstance(val, (int, float, bool)):
                nv = val
            else:
                continue
            comp.set_editor_property(py, nv)
            stats["prop_set"] += 1
        except Exception as e:
            stats["prop_fail"] += 1
            if stats["prop_fail"] <= 12:
                stats.setdefault("prop_fail_examples", []).append("%s: %r" % (py, e))

LIGHT_CLS = {
    "PointLight": "PointLight", "RectLight": "RectLight", "SpotLight": "SpotLight", "DirectionalLight": "DirectionalLight",
    "SkyLight": "SkyLight", "ExponentialHeightFog": "ExponentialHeightFog",
}

def _mat_valid(m):
    return isinstance(m, str) and m not in ("None", "") and "None." not in m and ".PersistentLevel." not in m

def apply_materials(comp, item, stats):
    """OverrideMaterials (per material slot index) with fallback to mesh default materials (manifest)."""
    raw = item.get("materials") or []
    defs = MESH_DEFAULTS.get(item.get("mesh") or "", []) or []
    try:
        n = int(comp.get_num_materials())
    except Exception:
        n = 0
    if len(raw) > n:
        stats["mat_overflow"] += len(raw) - n
    for i in range(n):
        mref = raw[i] if i < len(raw) else (defs[i] if i < len(defs) else None)
        if not _mat_valid(mref):
            stats["mat_skip_none"] += 1
            continue
        mat = load_material(mref)
        if mat is None:
            stats["mat_load_fail"] += 1
            continue
        try:
            comp.set_material(i, mat)
            if i < len(raw) and _mat_valid(raw[i]):
                stats["mat_from_override"] += 1
            else:
                stats["mat_from_default"] += 1
        except Exception:
            stats["mat_set_fail"] += 1

def spawn_static_mesh(item, stats):
    how = None
    mesh, how = resolve_mesh(item.get("mesh"))
    if mesh is None:
        stats["sm_missing_mesh"] += 1
        return False
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.StaticMeshActor, V(item["loc"]), R(item["rot"]))
    if actor is None:
        stats["sm_spawn_fail"] += 1
        return False
    try:
        actor.set_actor_scale3d(V(item.get("scale") or [1, 1, 1]))
    except Exception:
        stats["sm_scale_fail"] += 1
    comp = actor.static_mesh_component
    try:
        comp.set_static_mesh(mesh)
    except Exception:
        stats["sm_setmesh_fail"] += 1
    try:
        comp.set_editor_property("mobility", mobility_of(item.get("mobility", 0)))
    except Exception:
        stats["sm_mob_fail"] += 1
    if "cast_shadow" in item:
        try:
            comp.set_editor_property("cast_shadow", bool(item["cast_shadow"]))
        except Exception:
            pass
    if APPLY_MAT:
        try:
            apply_materials(comp, item, stats)
        except Exception:
            stats["mat_exc"] += 1
    try:
        actor.set_actor_label(str(item.get("name") or "SM")[:100])
    except Exception:
        pass
    stats["sm_" + (how or "none")] += 1
    return True

def spawn_light(item, stats):
    clsname = item.get("cls")
    ucls = getattr(unreal, LIGHT_CLS.get(clsname, ""), None)
    if ucls is None:
        stats["light_unsupported"] += 1
        return False
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(ucls, V(item["loc"]), R(item["rot"]))
    if actor is None:
        stats["light_spawn_fail"] += 1
        return False
    comp = None
    try:
        if clsname == "ExponentialHeightFog":
            cs = actor.get_components_by_class(unreal.ExponentialHeightFogComponent)
        elif clsname == "SkyLight":
            cs = actor.get_components_by_class(unreal.SkyLightComponent)
        else:
            cs = actor.get_components_by_class(unreal.LightComponent)
        comp = cs[0] if cs else None
    except Exception:
        comp = None
    if comp is None:
        stats["light_nocomp"] += 1
        return True
    set_props(comp, item.get("props"), stats)
    try:
        actor.set_actor_label(str(item.get("name") or clsname)[:100])
    except Exception:
        pass
    stats["light_spawned"] += 1
    return True

def spawn_playerstart(item, stats):
    try:
        actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.PlayerStart, V(item["loc"]), R(item["rot"]))
        if actor:
            stats["playerstart_spawned"] += 1
            try: actor.set_actor_label(str(item.get("name") or "PlayerStart")[:100])
            except Exception: pass
            return True
    except Exception as e:
        stats.setdefault("errors", []).append("PlayerStart: %r" % e)
    stats["playerstart_fail"] += 1
    return False

def spawn_nav(world, meshes, starts, stats):
    stats.update(plan_bounds(meshes, starts))
    if "nav_skip" in stats:
        log("skip navigation", stats["map"], stats["nav_skip"])
        return
    ctr, target = stats["nav_center"], stats["nav_target_extent"]
    actor = None
    try:
        actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.NavMeshBoundsVolume, V(ctr), R([0, 0, 0]))
        if actor is None:
            raise RuntimeError("cannot spawn navigation volume")
        _, extent = actor.get_actor_bounds(False)
        base = vector([extent.x, extent.y, extent.z])
        if not base or min(base) < 1.0:
            raise ValueError("invalid brush dimensions")
        actor.set_actor_scale3d(V([target[k] / base[k] for k in range(3)]))
        _, extent = actor.get_actor_bounds(False)
        actual = [extent.x, extent.y, extent.z]
        if not safe_extent(actual):
            raise ValueError("unexpected scaled brush dimensions")
        stats["nav_actual_extent"] = actual
        try:
            actor.set_actor_label("NavMeshBounds_Rebuilt")
        except Exception:
            pass
        stats["nav_bounds_spawned"] += 1
        # try to trigger an editor navmesh rebuild (may be a no-op in this unattended editor)
        try:
            unreal.SystemLibrary.execute_console_command(world, "RebuildNavigation")
            stats["nav_rebuild_cmd"] = 1
        except Exception:
            stats["nav_rebuild_cmd"] = 0
    except Exception as e:
        stats["nav_spawn_fail"] += 1
        stats.setdefault("errors", []).append("Nav: %r" % e)
        if actor is not None and not unreal.EditorLevelLibrary.destroy_actor(actor):
            raise RuntimeError("cannot remove invalid navigation volume; refusing to save")

def rebuild_one(job):
    rel = job["map"]
    with open(job["json"], encoding="utf-8-sig") as f:
        data = json.load(f)
    items = data["items"]
    asset = job["asset"]
    stats = {"map": rel, "asset": asset, "sm_engine": 0, "sm_placeholder": 0, "sm_remap": 0, "sm_orig": 0, "sm_missing": 0, "sm_missing_mesh": 0,
             "sm_spawn_fail": 0, "sm_setmesh_fail": 0, "sm_scale_fail": 0, "sm_mob_fail": 0,
             "light_spawned": 0, "light_unsupported": 0, "light_spawn_fail": 0, "light_nocomp": 0,
             "playerstart_spawned": 0, "playerstart_fail": 0, "prop_set": 0, "prop_fail": 0, "prop_unknown": 0,
             "mat_from_override": 0, "mat_from_default": 0, "mat_skip_none": 0, "mat_load_fail": 0,
             "mat_set_fail": 0, "mat_overflow": 0, "mat_exc": 0,
             "nav_bounds_spawned": 0, "nav_spawn_fail": 0}
    t = time.time()
    ok = False
    try:
        ok = bool(unreal.EditorLevelLibrary.new_level(asset))
        if not ok:
            stats["errors"] = ["new_level returned False (existing map? not clearing)"]
            stats["ok"] = False
            stats["elapsed_s"] = round(time.time() - t, 1)
            return stats
        world = unreal.EditorLevelLibrary.get_editor_world()
        stats["world"] = world.get_path_name() if world else None
        max_items = int(CFG.get("max_items") or 0)
        n_sm = 0
        skipped = 0
        meshes, starts, ism_groups = [], [], {}
        for it in items:
            kind = it.get("kind")
            if kind == "other" and it.get("cls") in START_TYPES:
                starts.append(it.get("loc"))
            if kind == "static_mesh":
                if not it.get("mesh") and it.get("source") == "ism":
                    _r = BP_MESH.get(it.get("actor_cls") or "")
                    if _r and _r.get("mesh"):
                        it["mesh"] = _r["mesh"]  # BP-template mesh resolved offline (bp_ism_mesh.json)
                if it.get("source") == "ism" and CFG.get("ism_as_ismc", True):
                    if vector(it.get("loc")) is None:
                        stats["sm_invalid_location"] = stats.get("sm_invalid_location", 0) + 1
                        continue
                    ism_groups.setdefault(it["mesh"], []).append(it)
                    continue
                if not it.get("mesh"):
                    stats["sm_missing"] += 1
                    continue
                if max_items and n_sm >= max_items:
                    skipped += 1
                    continue
                if vector(it.get("loc")) is None:
                    stats["sm_invalid_location"] = stats.get("sm_invalid_location", 0) + 1
                    continue
                if spawn_static_mesh(it, stats):
                    n_sm += 1
                    meshes.append(it["loc"])
            elif kind == "light":
                spawn_light(it, stats)
            elif kind == "other" and it.get("cls") == "PlayerStart":
                if vector(it.get("loc")) is not None:
                    spawn_playerstart(it, stats)
                else:
                    stats["playerstart_fail"] += 1
        stats["sm_ismc_groups"] = 0
        stats["sm_ismc_instances"] = 0
        for mi, (mpath, its) in enumerate(sorted(ism_groups.items())):
            label = mpath.rsplit("/", 1)[-1].split(".")[-1][:40]
            # resolve mesh; cooked meshes whose material/texture deps are broken fail to
            # load -> fall back to the engine cube placeholder (positions stay exact; the
            # offline SceneBatch route carries the real geometry for these).
            mesh = None
            try:
                if unreal.EditorAssetLibrary:
                    mesh = unreal.EditorAssetLibrary.load_asset(mpath)
            except Exception as ex:
                stats.setdefault("errors", []).append("load %s: %r" % (mpath.rsplit("/", 1)[-1], ex))
            placeholder = False
            if mesh is None:
                mesh = unreal.load_object(None, "/Engine/BasicShapes/Cube.Cube")
                placeholder = True
                label = "PH_" + label
            try:
                # Python cannot construct FInstancedStaticMeshInstanceData in 4.27.2
                # -> delegate to the native BPL (PBDeployISMBPLib in the built DLL)
                tmp = os.path.join(os.environ.get("TEMP", "."), "pb_ism_inst.json")
                payload = {"instances": [
                    {"trs": [it["loc"][0], it["loc"][1], it["loc"][2],
                             it["rot"][0], it["rot"][1], it["rot"][2],
                             it["scale"][0], it["scale"][1], it["scale"][2]]}
                    for it in its]}
                json.dump(payload, open(tmp, "w"))
                # PBDeployISMBPLib signature changed (current source: FString MeshPath);
                # older binaries took the UStaticMesh object.  Try path first, fall back to object.
                mesh_arg = "/Engine/BasicShapes/Cube.Cube" if placeholder else mpath
                try:
                    n = unreal.PBDeployISMBPLib.pb_deploy_ism_instances(mesh_arg, tmp)
                except TypeError:
                    n = unreal.PBDeployISMBPLib.pb_deploy_ism_instances(mesh, tmp)
                os.remove(tmp)
                if n <= 0:
                    raise RuntimeError("native deploy returned %d" % n)
                stats["sm_ismc_groups"] += 1
                stats["sm_ismc_instances"] += n
                meshes.append(its[0].get("loc"))
            except Exception as ex:
                stats.setdefault("errors", []).append("ISMC %s: %r" % (label, ex))
        stats["sm_total_spawned"] = n_sm
        stats["sm_skipped_budget"] = skipped
        if CFG.get("nav", True):
            spawn_nav(world, meshes, starts, stats)
        saved = bool(unreal.EditorLevelLibrary.save_current_level())
        stats["saved"] = saved
        stats["all_actor_count"] = len(unreal.EditorLevelLibrary.get_all_level_actors())
        stats["ok"] = bool(saved) and not stats["nav_spawn_fail"]
    except Exception:
        stats["ok"] = False
        stats["errors"] = stats.get("errors", []) + [traceback.format_exc()[-1200:]]
    stats["elapsed_s"] = round(time.time() - t, 1)
    return stats

def main():
    log("=== rebuild start === config=%s jobs=%d placeholder=%s remap=%d" % (CFG_PATH, len(CFG["jobs"]), PLACEHOLDER, len(REMAP)))
    os.makedirs(RESULTS, exist_ok=True)
    done = 0
    for i, job in enumerate(CFG["jobs"]):
        rpath = os.path.join(RESULTS, job["map"].replace("/", "__") + ".json")
        if CFG.get("skip_existing", True) and os.path.exists(rpath):
            try:
                with open(rpath, encoding="utf-8-sig") as f:
                    old = json.load(f)
                if old.get("ok") and old.get("asset") == job["asset"]:
                    reason = check_rebuild(old, job, need_nav=False)
                    if reason:
                        log("unsafe existing map; rebuild into a new prefix and results_dir", job["map"], reason)
                    else:
                        log("[%d/%d] skip existing ok %s" % (i + 1, len(CFG["jobs"]), job["map"]))
                        done += 1
                    continue
            except Exception:
                pass
        try:
            st = rebuild_one(job)
        except Exception:
            st = {"map": job["map"], "ok": False, "errors": [traceback.format_exc()[-1500:]]}
        with open(rpath, "w", encoding="utf-8") as f:
            json.dump(st, f, ensure_ascii=False, indent=1)
        if st.get("ok"):
            done += 1
        log("[%d/%d] %s ok=%s sm=%s(engine=%s orig=%s ph=%s remap=%s) lights=%s props=%s/%s nav=%s mat=ov:%s def:%s fail:%s ovf:%s saved=%s %.1fs %s" % (
            i + 1, len(CFG["jobs"]), job["map"], st.get("ok"), st.get("sm_total_spawned"), st.get("sm_engine"),
            st.get("sm_orig"), st.get("sm_placeholder"), st.get("sm_remap"), st.get("light_spawned"), st.get("prop_set"), st.get("prop_fail"),
            st.get("nav_bounds_spawned"), st.get("mat_from_override"), st.get("mat_from_default"),
            st.get("mat_load_fail"), st.get("mat_overflow"), st.get("saved"), st.get("elapsed_s", 0),
            ("; ".join(st.get("errors", []))[:300] if st.get("errors") else "")))
    log("=== rebuild done: %d/%d ok ===" % (done, len(CFG["jobs"])))

try:
    main()
except Exception:
    log("FATAL " + traceback.format_exc())
try:
    unreal.SystemLibrary.quit_editor()
except Exception:
    pass
