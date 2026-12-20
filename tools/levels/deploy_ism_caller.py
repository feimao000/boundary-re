import json
import os
import sys

import unreal

cfg_path = os.environ.get("DSH_LEVELS_DEPLOY_CONFIG") or os.environ.get("DSH_LEVELS_REBUILD_CONFIG")
cfg = json.load(open(cfg_path, encoding="utf-8"))
job = cfg["jobs"][0]
export = json.load(open(job["json"], encoding="utf-8"))
tools_dir = os.path.dirname(os.path.abspath(__file__))
table = json.load(open(os.path.join(tools_dir, "ism_bp_mesh.json"), encoding="utf-8"))

groups = {}
missing = 0
for it in export.get("items", []):
    if it.get("kind") != "static_mesh":
        continue
    cls = str(it.get("actor_cls", ""))
    mesh = it.get("mesh") or (table.get(cls) or {}).get("mesh")
    if not mesh:
        missing += 1
        continue
    loc = it.get("loc") or (0, 0, 0)
    rot = it.get("rot") or (0, 0, 0)
    scale = it.get("scale") or (1, 1, 1)
    trs = [loc[0], loc[1], loc[2], rot[0], rot[1], rot[2], scale[0], scale[1], scale[2]]
    groups.setdefault(mesh, []).append({"trs": trs})

asset = job["asset"]
unreal.EditorLevelLibrary.new_level(asset)

total = 0
deployed_groups = 0
for mesh, inst in sorted(groups.items()):
    ip = os.path.join(cfg["deploy_dir"], "inst_%d.json" % len(groups))
    json.dump({"instances": inst}, open(ip, "w"))
    n = unreal.PBDeployISMBPLib.pb_deploy_ism_instances(mesh, ip)
    if n >= 0:
        deployed_groups += 1
        total += n

unreal.EditorLevelLibrary.save_current_level()

res = {"map": job["map"], "ok": True, "groups_requested": len(groups),
       "groups_deployed": deployed_groups, "instances": total, "missing": missing,
       "asset": asset}
rp = os.path.join(cfg["deploy_results"], job["map"].replace("/", "__") + ".json")
json.dump(res, open(rp, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
unreal.log("DEPLOY-DONE %s groups=%d/%d instances=%d missing=%d" % (job["map"], deployed_groups, len(groups), total, missing))
