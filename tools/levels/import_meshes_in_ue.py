# -*- coding: utf-8 -*-
"""import_meshes_in_ue.py -- import glTF StaticMesh exports (assets manifest) into the UE project via editor Python.

Run INSIDE UE4.27 full editor with GLTFImporter enabled:
  run_ue_python.ps1 -Script tools/levels/import_meshes_in_ue.py -Config <import_config.json> \
      -ExtraPlugins "EditorScriptingUtilities,GLTFImporter" -Project <copy>\ProjectBoundary.uproject

Config (env DSH_LEVELS_IMPORT_CONFIG): {
  "jobs": [{"game_path": "/Game/Environments/...", "gltf": "C:/.../X.gltf", "dest_path": "/Game/LevelsRebuilt/Meshes/...", "dest_name": "X"}],
  "results_dir": "...", "log": "...", "skip_existing": true, "batch": 0
}
Writes one result JSON per job: {"game_path","dest","asset","ok","imported":[...],"error","elapsed_s"} and appends to log.
"""
import unreal, json, os, sys, time, traceback

CFG_PATH = os.environ.get("DSH_LEVELS_IMPORT_CONFIG", "") or os.environ.get("DSH_LEVELS_REBUILD_CONFIG", "")
CFG = json.load(open(CFG_PATH, encoding="utf-8"))
LOG = CFG.get("log") or os.path.join(CFG["results_dir"], "import.log")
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

def main():
    log("=== import start === config=%s jobs=%d" % (CFG_PATH, len(CFG["jobs"])))
    try:
        tools = unreal.AssetToolsHelpers.get_asset_tools()
        log("asset tools:", tools)
    except Exception:
        log("AssetToolsHelpers fail " + traceback.format_exc()[-600:])
        tools = None
    okn = 0
    for i, job in enumerate(CFG["jobs"]):
        gp = job["game_path"]
        rname = (gp[len("/Game/"):] if gp.startswith("/Game/") else gp).replace("/", "__") + ".json"
        rpath = os.path.join(RESULTS, rname)
        if CFG.get("skip_existing", True) and os.path.exists(rpath):
            try:
                old = json.load(open(rpath, encoding="utf-8"))
                if old.get("ok"):
                    okn += 1
                    continue
            except Exception:
                pass
        t = time.time()
        st = {"game_path": gp, "gltf": job["gltf"], "dest_path": job["dest_path"], "dest_name": job["dest_name"], "ok": False}
        try:
            if not os.path.exists(job["gltf"]):
                st["error"] = "gltf missing"
            elif tools is None:
                st["error"] = "no AssetTools"
            else:
                task = unreal.AssetImportTask()
                task.set_editor_property("filename", job["gltf"])
                task.set_editor_property("destination_path", job["dest_path"])
                task.set_editor_property("destination_name", job["dest_name"])
                task.set_editor_property("automated", True)
                task.set_editor_property("replace_existing", True)
                task.set_editor_property("replace_existing_settings", True)
                task.set_editor_property("save", True)
                try:
                    task.set_editor_property("import_into_level", False)
                except Exception:
                    pass
                tools.import_asset_tasks([task])
                imported = []
                try:
                    imported = [str(p) for p in task.get_editor_property("imported_object_paths")]
                except Exception:
                    pass
                st["imported"] = imported
                # glTF importer creates <dest_path>/<dest_name>/<N>_<dest_name> (StaticMesh + maybe materials).
                # Pick the imported asset whose class is StaticMesh; record its package path as the remap target.
                sm_path = None
                sm_cls = None
                other_paths = []
                for ip in imported:
                    objs = []
                    for cand in (ip, ip.split(".")[0]):
                        try:
                            o = unreal.load_asset(cand)
                            if o is not None:
                                objs.append(o)
                        except Exception:
                            pass
                    if not objs:
                        continue
                    o = objs[0]
                    cn = ""
                    try:
                        cn = o.get_class().get_name()
                    except Exception:
                        pass
                    if cn == "StaticMesh" and sm_path is None:
                        sm_path = ip.split(".")[0]
                        sm_cls = cn
                    else:
                        other_paths.append(ip)
                st["asset"] = sm_path
                st["asset_class"] = sm_cls
                st["other_imported"] = other_paths
                st["ok"] = sm_path is not None
                if sm_path is None:
                    st["error"] = "no StaticMesh among imported: %r" % (imported[:6],)
        except Exception:
            st["error"] = traceback.format_exc()[-1200:]
        st["elapsed_s"] = round(time.time() - t, 1)
        with open(rpath, "w", encoding="utf-8") as f:
            json.dump(st, f, ensure_ascii=False, indent=1)
        if st.get("ok"):
            okn += 1
        log("[%d/%d] %s ok=%s %.1fs %s" % (i + 1, len(CFG["jobs"]), gp, st.get("ok"), st.get("elapsed_s", 0), st.get("error", "")))
    log("=== import done: %d/%d ok ===" % (okn, len(CFG["jobs"])))

try:
    main()
except Exception:
    log("FATAL " + traceback.format_exc())
try:
    unreal.SystemLibrary.quit_editor()
except Exception:
    pass
