# -*- coding: utf-8 -*-
# ue_dump_mesh_slots.py -- 在 UE4.27 (PBAssets) 里 dump 每个 StaticMesh 的 static_materials:
#   列: game_path, n_slots, n_lods, status, slot_index, slot_name, material_path（原 /Game 路径）
# 输出 manifests/mesh_slot_materials.tsv （断点续跑: 已有 game_path 的行跳过）
# 为什么: glTF 的 material 顺序 != StaticMesh 的 slot 顺序（实测 Mesh_St_GACIIIHelmet: 6 个名字集合相同但顺序不同）
#   → levels 若按 glTF 顺序的 defaults[i] 设到 cooked 原 mesh 的 slot i 会上错材质；本表给真实 slot→material。
# 运行(环境变量同 _paths): PBASSETS_WORK / PBASSETS_LIMIT
import os
import unreal

W = os.environ.get("PBASSETS_WORK", "C:/Users/33735/Desktop/Daily/RE/out/assets_work")
LIMIT = int(os.environ.get("PBASSETS_LIMIT", "100000"))
OUT = os.path.join(W, "manifests", "mesh_slot_materials.tsv")
MESHES = os.path.join(W, "manifests", "meshes.tsv")
COLS = ["game_path", "n_slots", "n_lods", "status", "slot_index", "slot_name", "material_path"]


def read_done():
    done = set()
    if os.path.exists(OUT):
        for ln in open(OUT, encoding="utf-8"):
            p = ln.rstrip("\n").split("\t")
            if p and p[0] and p[0] != "game_path":
                done.add(p[0])
    return done


def main():
    unreal.log("UE_SLOTS start work=%s" % W)
    done = read_done()
    rows = []
    for ln in open(MESHES, encoding="utf-8"):
        p = ln.rstrip("\n").split("\t")
        if len(p) > 7 and p[0] != "game_path" and p[7] == "ok":
            rows.append(p[0])
    todo = [g for g in rows if g not in done]
    unreal.log("UE_SLOTS total=%d done=%d todo=%d limit=%d" % (len(rows), len(done), len(todo), LIMIT))
    new = not os.path.exists(OUT)
    with open(OUT, "a", encoding="utf-8", newline="") as f:
        if new:
            f.write("\t".join(COLS) + "\n")
        n = 0
        for gp in todo[:LIMIT]:
            try:
                a = unreal.load_asset(gp)
            except Exception:  # noqa: BLE001
                a = None
            if a is None:
                f.write("%s\t\t\tload_none\t\t\t\n" % gp)
                f.flush()
                n += 1
                continue
            try:
                sms = a.get_editor_property("static_materials")
            except Exception:  # noqa: BLE001
                sms = []
            try:
                nl = int(a.get_num_lods())
            except Exception:  # noqa: BLE001
                nl = ""
            if not sms:
                f.write("%s\t0\t%s\tno_slots\t\t\t\n" % (gp, nl))
                f.flush()
                n += 1
                continue
            for i, m in enumerate(sms):
                try:
                    mi = m.get_editor_property("material_interface")
                    mp = mi.get_path_name() if mi else ""
                    if mp:
                        mp = mp.split(".")[0]
                    sn = str(m.get_editor_property("material_slot_name"))
                except Exception:  # noqa: BLE001
                    mp, sn = "", ""
                f.write("%s\t%d\t%s\tok\t%d\t%s\t%s\n" % (
                    gp, len(sms), nl, i, sn.replace("\t", " ").replace("\n", " "), mp.replace("\t", " ")))
                f.flush()
            n += 1
            if n % 100 == 0:
                unreal.log("UE_SLOTS progress %d/%d" % (n, len(todo[:LIMIT])))
    unreal.log("UE_SLOTS done processed=%d" % n)


main()
