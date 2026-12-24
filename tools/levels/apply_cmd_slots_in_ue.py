# -*- coding: utf-8 -*-
"""apply_cmd_slots_in_ue.py -- run INSIDE the UE4.27 full editor.

Post-pass for the 6 CrossDot/commandlet maps (PBDeployISMCommandlet output): the commandlet creates
StaticMeshActors each holding one InstancedStaticMeshComponent per resolved mesh, but (until fixed) did
not assign materials / lights. This pass:
  1) load the map;
  2) for every InstancedStaticMeshComponent: assign the original material per slot
       slot i = OverrideMaterials[i] (from export JSON; valid /Game|/Engine path) if valid
              else mesh default material slot i (mesh_default_materials.json = authoritative static_materials dump)
       via comp.set_material(i, UMaterialInterface)  -> saved as OverrideMaterials;
  3) spawn lights (Point/Rect/Spot/Directional/Sky/Fog), PlayerStart, and native PB gameplay actors
     (kind=other whose cls starts with CFG "native_cls_prefix" [default "PB"] -> load_class /Script/ProjectBoundary.<cls>,
      e.g. PBTeamStart x50 + PBTeamStartZone x2 for Minifarm_MODE_DMTN; props: numeric/bool direct,
      /Game|/Engine refs resolved via load_asset, in-map PersistentLevel refs + "None" skipped and counted);
  4) save_current_level; write per-map stats JSON (material slot coverage etc.), log progress.

Config (env DSH_LEVELS_ENT_CONFIG or DSH_LEVELS_REBUILD_CONFIG):
  {"jobs":[{"map","json","asset"}], "results_dir","log", "defaults":".../mesh_default_materials.json",
   "bp_table":".../ism_bp_mesh.json", "spawn_lights":true, "spawn_playerstarts":true, "skip_existing":true}
Outputs: <results_dir>/<map with __>.json  (+ append to log).
"""
import unreal, json, os, time, traceback, re

CFG_PATH = os.environ.get("DSH_LEVELS_ENT_CONFIG", "") or os.environ.get("DSH_LEVELS_REBUILD_CONFIG", "")
CFG = json.load(open(CFG_PATH, encoding="utf-8-sig"))
LOG = CFG.get("log") or os.path.join(CFG["results_dir"], "apply_cmd_run.log")
RESULTS = CFG["results_dir"]
os.makedirs(RESULTS, exist_ok=True)
DEFAULTS = {}
if CFG.get("defaults") and os.path.exists(CFG["defaults"]):
    DEFAULTS = json.load(open(CFG["defaults"], encoding="utf-8-sig"))
BP_TABLE = {}
if CFG.get("bp_table") and os.path.exists(CFG["bp_table"]):
    BP_TABLE = json.load(open(CFG["bp_table"], encoding="utf-8-sig"))
DEF_BY_BASE = {}
for k, v in DEFAULTS.items():
    DEF_BY_BASE.setdefault(k.split(".")[0], v)
SPAWN_LIGHTS = bool(CFG.get("spawn_lights", True))
SPAWN_PS = bool(CFG.get("spawn_playerstarts", True))
NATIVE_PREFIX = str(CFG.get("native_cls_prefix") or "PB")
SPAWN_NATIVE = bool(CFG.get("spawn_native_ents", False))
_t0 = time.time()

def log(*a):
    line = "[%7.1fs] %s" % (time.time() - _t0, " ".join(str(x) for x in a))
    try:
        with open(LOG, "a", encoding="utf-8") as f:
            f.write(line + "\n")
    except Exception:
        pass

# ---------------- helpers (same as rebuild_in_ue.py) ----------------
def V(l):
    v = unreal.Vector(); v.x = float(l[0]); v.y = float(l[1]); v.z = float(l[2]); return v

def R(r):
    x = unreal.Rotator(); x.pitch = float(r[0]); x.yaw = float(r[1]); x.roll = float(r[2]); return x

def C(rgba):
    c = unreal.Color(); c.r = int(rgba[0]); c.g = int(rgba[1]); c.b = int(rgba[2]); c.a = int(rgba[3]) if len(rgba) > 3 else 255; return c

def LC(rgba):
    c = unreal.LinearColor(); c.r = float(rgba[0]); c.g = float(rgba[1]); c.b = float(rgba[2]); c.a = float(rgba[3]) if len(rgba) > 3 else 1.0; return c

MOB = {"STATIC": unreal.ComponentMobility.STATIC, "STATIONARY": unreal.ComponentMobility.STATIONARY, "MOVABLE": unreal.ComponentMobility.MOVABLE}
LIGHT_UNIT = None
if hasattr(unreal, "LightUnits"):
    LIGHT_UNIT = {"CANDELAS": unreal.LightUnits.CANDELAS, "LUMENS": unreal.LightUnits.LUMENS, "UNITLESS": unreal.LightUnits.UNITLESS}

def mobility_of(v):
    if isinstance(v, int):
        return [unreal.ComponentMobility.STATIC, unreal.ComponentMobility.STATIONARY, unreal.ComponentMobility.MOVABLE][max(0, min(2, v))]
    return MOB.get(str(v).split("::")[-1].upper(), unreal.ComponentMobility.STATIC)

def snake(name):
    n = name
    if len(n) > 1 and n[0] == "b" and n[1].isupper():
        n = n[1:]
    s = re.sub(r"(?<=[a-z0-9])([A-Z])", r"_\1", n)
    s = re.sub(r"(?<=[A-Z])([A-Z][a-z])", r"_\1", s)
    return s.lower()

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
                if isinstance(val, (list, tuple)) and len(val) >= 3: nv = C(val)
                else: continue
            elif tname == "LinearColor":
                if isinstance(val, (list, tuple)) and len(val) >= 3: nv = LC(val)
                else: continue
            elif isinstance(cur, bool): nv = bool(val)
            elif isinstance(cur, int): nv = int(val)
            elif isinstance(cur, float): nv = float(val)
            elif tname == "ComponentMobility": nv = mobility_of(val)
            elif tname == "LightUnits":
                if LIGHT_UNIT is None: continue
                nv = LIGHT_UNIT.get(str(val).split("::")[-1].upper())
                if nv is None: continue
            elif isinstance(val, (int, float, bool)): nv = val
            elif isinstance(val, list) and val and all(isinstance(x, str) for x in val): nv = val
            elif isinstance(val, str):
                if val in ("None", "") or "PersistentLevel." in val:
                    stats["prop_skip"] = stats.get("prop_skip", 0) + 1
                    continue
                m = load_mat(val)  # /Game|/Engine object ref -> resolve asset (e.g. VelocityCurve)
                if m is not None:
                    nv = m
                else:
                    stats["prop_skip"] = stats.get("prop_skip", 0) + 1
                    continue
            else: continue
            comp.set_editor_property(py, nv)
            stats["prop_set"] += 1
        except Exception as e:
            stats["prop_fail"] += 1
            if stats["prop_fail"] <= 10:
                stats.setdefault("prop_fail_examples", []).append("%s: %r" % (py, e))

LIGHT_CLS = {"PointLight": "PointLight", "RectLight": "RectLight", "SpotLight": "SpotLight", "DirectionalLight": "DirectionalLight",
             "SkyLight": "SkyLight", "ExponentialHeightFog": "ExponentialHeightFog"}

def spawn_light(item, stats):
    clsname = item.get("cls")
    ucls = getattr(unreal, LIGHT_CLS.get(clsname, ""), None)
    if ucls is None:
        stats["light_unsupported"] += 1; return
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(ucls, V(item["loc"]), R(item["rot"]))
    if actor is None:
        stats["light_spawn_fail"] += 1; return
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
    else:
        set_props(comp, item.get("props"), stats)
    try: actor.set_actor_label(str(item.get("name") or clsname)[:100])
    except Exception: pass
    stats["light_spawned"] += 1

def spawn_playerstart(item, stats):
    try:
        actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.PlayerStart, V(item["loc"]), R(item["rot"]))
        if actor:
            stats["playerstart_spawned"] += 1
            try: actor.set_actor_label(str(item.get("name") or "PlayerStart")[:100])
            except Exception: pass
    except Exception:
        stats["playerstart_fail"] += 1

def load_native_cls(clsname):
    key = "nativecls:" + clsname
    if key in _mat_cache: return _mat_cache[key]
    try:
        ucls = unreal.load_class(None, "/Script/ProjectBoundary." + clsname)
    except Exception:
        ucls = None
    _mat_cache[key] = ucls
    return ucls

def spawn_native_ent(item, stats):
    clsname = str(item.get("cls") or "")
    ucls = load_native_cls(clsname)
    if ucls is None:
        stats["native_cls_load_fail"] = stats.get("native_cls_load_fail", 0) + 1
        return
    try:
        actor = unreal.EditorLevelLibrary.spawn_actor_from_class(ucls, V(item["loc"]), R(item["rot"]))
    except Exception:
        actor = None
    if actor is None:
        stats["native_spawn_fail"] = stats.get("native_spawn_fail", 0) + 1
        return
    set_props(actor, item.get("props"), stats)
    try: actor.set_actor_label(str(item.get("name") or clsname)[:100])
    except Exception: pass
    stats["native_spawned"] = stats.get("native_spawned", 0) + 1

# ---------------- material helpers ----------------
_mat_cache = {}

def mat_valid(m):
    return isinstance(m, str) and m not in ("None", "") and "None." not in m and ".PersistentLevel." not in m \
        and (m.startswith("/Game/") or m.startswith("/Engine/"))

def load_mat(ref):
    if ref in _mat_cache: return _mat_cache[ref]
    m = None
    base = ref.split(".")[0]
    try:
        m = unreal.load_asset(base)
    except Exception:
        m = None
    _mat_cache[ref] = m
    return m

def build_override_map(items):
    """mesh ref -> OverrideMaterials list (first non-empty list seen for that mesh group)."""
    out = {}
    for it in items:
        if it.get("kind") != "static_mesh": continue
        mesh = it.get("mesh") or ""
        if not mesh:
            cls = it.get("actor_cls") or ""
            r = BP_TABLE.get(cls)
            if r: mesh = r.get("mesh") or ""
        if not mesh: continue
        mats = it.get("materials") or []
        if mats and mesh not in out:
            out[mesh] = mats
        elif mesh not in out:
            out[mesh] = []
    return out

def apply_ism_materials(items):
    ov_map = build_override_map(items)
    ov_by_base = {k.split(".")[0]: v for k, v in ov_map.items()}
    st = {"ism_components": 0, "ism_instances": 0, "ism_with_materials": 0, "mat_slots": 0, "mat_set": 0,
          "mat_override": 0, "mat_default": 0, "mat_load_fail": 0, "mat_skip": 0, "mat_overflow": 0,
          "ism_no_mesh": 0, "ism_groups": []}
    actors = unreal.EditorLevelLibrary.get_all_level_actors()
    for a in actors:
        try:
            comps = a.get_components_by_class(unreal.InstancedStaticMeshComponent)
        except Exception:
            comps = []
        for comp in comps:
            st["ism_components"] += 1
            try:
                n_inst = int(comp.get_instance_count())
            except Exception:
                n_inst = -1
            if n_inst > 0: st["ism_instances"] += n_inst
            mesh = None
            try:
                mesh = comp.get_editor_property("static_mesh")
            except Exception:
                try: mesh = comp.static_mesh
                except Exception: mesh = None
            if mesh is None:
                st["ism_no_mesh"] += 1; continue
            try:
                key = mesh.get_path_name()
            except Exception:
                key = str(mesh)
            base = key.split(".")[0]
            ov = ov_map.get(key, ov_by_base.get(base, []))
            defs = DEFAULTS.get(key, DEF_BY_BASE.get(base, []))
            try:
                n = int(comp.get_num_materials())
            except Exception:
                n = 0
            st["mat_slots"] += n
            if len(ov) > n:
                st["mat_overflow"] += len(ov) - n
            g = {"mesh": base, "instances": n_inst, "slots": n, "set": 0, "ov": 0, "def": 0, "fail": 0}
            for i in range(n):
                mref = ov[i] if i < len(ov) and mat_valid(ov[i]) else (defs[i] if i < len(defs) and mat_valid(defs[i]) else None)
                if not mref:
                    st["mat_skip"] += 1; continue
                mat = load_mat(mref)
                if mat is None:
                    st["mat_load_fail"] += 1; g["fail"] += 1; continue
                try:
                    comp.set_material(i, mat)
                    st["mat_set"] += 1; g["set"] += 1
                    if i < len(ov) and mat_valid(ov[i]):
                        st["mat_override"] += 1; g["ov"] += 1
                    else:
                        st["mat_default"] += 1; g["def"] += 1
                except Exception:
                    st["mat_load_fail"] += 1; g["fail"] += 1
            if g["set"] > 0: st["ism_with_materials"] += 1
            st["ism_groups"].append(g)
    return st

def main():
    log("=== apply_cmd_slots start === config=%s jobs=%d defaults=%d bp_table=%d" % (CFG_PATH, len(CFG["jobs"]), len(DEFAULTS), len(BP_TABLE)))
    okn = 0
    for i, job in enumerate(CFG["jobs"]):
        rpath = os.path.join(RESULTS, job["map"].replace("/", "__") + ".json")
        if CFG.get("skip_existing", True) and os.path.exists(rpath):
            try:
                if json.load(open(rpath, encoding="utf-8-sig")).get("ok"):
                    okn += 1; continue
            except Exception:
                pass
        t = time.time()
        st = {"map": job["map"], "asset": job["asset"], "ok": False, "prop_set": 0, "prop_fail": 0, "prop_unknown": 0,
              "light_spawned": 0, "light_unsupported": 0, "light_spawn_fail": 0, "light_nocomp": 0,
              "playerstart_spawned": 0, "playerstart_fail": 0,
              "native_spawned": 0, "native_cls_load_fail": 0, "native_spawn_fail": 0, "prop_skip": 0}
        try:
            data = json.load(open(job["json"], encoding="utf-8-sig"))
            items = data["items"]
            loaded = bool(unreal.EditorLevelLibrary.load_level(job["asset"]))
            st["loaded"] = loaded
            if loaded:
                st.update(apply_ism_materials(items))
                if SPAWN_LIGHTS:
                    for it in items:
                        if it.get("kind") == "light": spawn_light(it, st)
                if SPAWN_PS:
                    for it in items:
                        if it.get("kind") == "other" and it.get("cls") == "PlayerStart": spawn_playerstart(it, st)
                if SPAWN_NATIVE:
                    for it in items:
                        if it.get("kind") == "other" and str(it.get("cls") or "").startswith(NATIVE_PREFIX) and it.get("cls") != "PlayerStart":
                            spawn_native_ent(it, st)
                st["actors_after"] = len(unreal.EditorLevelLibrary.get_all_level_actors())
                st["saved"] = bool(unreal.EditorLevelLibrary.save_current_level())
                st["ok"] = bool(st["saved"])
            else:
                st["error"] = "load_level failed"
        except Exception:
            st["error"] = traceback.format_exc()[-1600:]
        st["elapsed_s"] = round(time.time() - t, 1)
        with open(rpath, "w", encoding="utf-8") as f:
            json.dump(st, f, ensure_ascii=False, indent=1)
        if st.get("ok"): okn += 1
        log("[%d/%d] %s ok=%s ism=%s inst=%s mats=%s/%s (ov=%s def=%s fail=%s skip=%s ovf=%s) lights=%s props=%s/%s ps=%s saved=%s %.1fs %s" % (
            i + 1, len(CFG["jobs"]), job["map"], st.get("ok"), st.get("ism_components"), st.get("ism_instances"),
            st.get("mat_set"), st.get("mat_slots"), st.get("mat_override"), st.get("mat_default"), st.get("mat_load_fail"),
            st.get("mat_skip"), st.get("mat_overflow"), st.get("light_spawned"), st.get("prop_set"), st.get("prop_fail"),
            st.get("playerstart_spawned"), st.get("saved"), st.get("elapsed_s", 0), (st.get("error", "") or "")[:240]),
          "    native=%s (clsfail=%s spawnfail=%s) propskip=%s" % (
            st.get("native_spawned"), st.get("native_cls_load_fail"), st.get("native_spawn_fail"), st.get("prop_skip")))
    log("=== apply_cmd_slots done === %d/%d ok" % (okn, len(CFG["jobs"])))

try:
    main()
except Exception:
    log("FATAL " + traceback.format_exc())
try:
    unreal.SystemLibrary.quit_editor()
except Exception:
    pass
