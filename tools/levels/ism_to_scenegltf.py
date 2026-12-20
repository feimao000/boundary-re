"""Convert levels export JSON (umap-parsed) to a glTF 2.0 scene for SceneBatch.

Input : RE/out/levels_work/export/<Map>.json  (tools/levels/umap.py format)
Output: <out>/<Name>.gltf + <Name>.bin + <Name>.scene.json (SceneBatch input)

The scene carries every `kind == "static_mesh"` item as one instance of a shared
unit-box mesh, grouped per mesh reference (resolved meshes) or per BP actor class
(BP-inherited instances whose mesh lives in the Blueprint template and is not
serialized in the map). Instances use the EXT_mesh_gpu_instancing extension with
full TRS attributes. Coordinates: UE cm / Z-up -> glTF m / Y-up, rotation basis
converted accordingly.

Usage:
  python tools/levels/ism_to_scenegltf.py export/EA__Tutorial__Tutorial_Combat.json --out gltf_out
"""
import argparse
import json
import math
import os
import struct

DEG2RAD = math.pi / 180.0
SCALE_CM_TO_M = 0.01
M_UE_TO_GLTF = ((1.0, 0.0, 0.0), (0.0, 0.0, -1.0), (0.0, 1.0, 0.0))  # rows; g = M * u


def ue_rot_to_gltf_quat(pitch_d, yaw_d, roll_d):
    """UE FRotator (degrees, half-angle form identical to UE) -> glTF-space quaternion (x,y,z,w)."""
    p, y, r = pitch_d * DEG2RAD * 0.5, yaw_d * DEG2RAD * 0.5, roll_d * DEG2RAD * 0.5
    sp, cp = math.sin(p), math.cos(p)
    sy, cy = math.sin(y), math.cos(y)
    sr, cr = math.sin(r), math.cos(r)
    # UE FQuat(FRotator) composition
    qx = cr * sp * sy - sr * cp * cy
    qy = -cr * sp * cy - sr * cp * sy
    qz = cr * cp * sy - sr * sp * cy
    qw = cr * cp * cy + sr * sp * sy
    # basis change: R_g = M * R_u * M^T ; quat_g = quat(M) * quat_u * quat(M)^-1
    mx = (0.0, 0.7071067811865476, -0.7071067811865476, 0.0)  # quat of 90 deg about X: y->z, z->-y... adjusted below
    # quat for M (UE->glTF: (x,y,z)->(x,z,-y)) is a -90 deg rotation about X followed by...; derive directly:
    # M = Rz? simpler: quat(M) with M as above equals rotation of -90deg about X in a right-handed frame:
    mx = (-math.sqrt(0.5), 0.0, 0.0, math.sqrt(0.5))  # x=-0.7071, w=0.7071  -> -90 deg about X
    mi = (math.sqrt(0.5), 0.0, 0.0, math.sqrt(0.5))   # inverse
    return qx, qy, qz, qw, mx, mi


def quat_mul(a, b):
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (
        aw * bx + ax * bw + ay * bz - az * by,
        aw * by - ax * bz + ay * bw + az * bx,
        aw * bz + ax * by - ay * bx + az * bw,
        aw * bw - ax * bx - ay * by - az * bz,
    )


def vec_apply(m, v):
    return tuple(sum(m[r][c] * v[c] for c in range(3)) for r in range(3))


def transpose(m):
    return tuple(tuple(m[r][c] for r in range(3)) for c in range(3))


def rotvec_to_gltf_quat(pitch_d, yaw_d, roll_d):
    qx, qy, qz, qw, mx, mi = ue_rot_to_gltf_quat(pitch_d, yaw_d, roll_d)
    q = quat_mul(mx, quat_mul((qx, qy, qz, qw), mi))
    n = math.sqrt(sum(c * c for c in q)) or 1.0
    return tuple(c / n for c in q)


def unit_box():
    """24-vertex box (1 m, centered), normals, 36 indices. Returns verts, normals, indices."""
    faces = (
        ((0, 0, 1), ((-0.5, -0.5, 0.5), (0.5, -0.5, 0.5), (0.5, 0.5, 0.5), (-0.5, 0.5, 0.5))),
        ((0, 0, -1), ((0.5, -0.5, -0.5), (-0.5, -0.5, -0.5), (-0.5, 0.5, -0.5), (0.5, 0.5, -0.5))),
        ((1, 0, 0), ((0.5, -0.5, 0.5), (0.5, -0.5, -0.5), (0.5, 0.5, -0.5), (0.5, 0.5, 0.5))),
        ((-1, 0, 0), ((-0.5, -0.5, -0.5), (-0.5, -0.5, 0.5), (-0.5, 0.5, 0.5), (-0.5, 0.5, -0.5))),
        ((0, 1, 0), ((-0.5, 0.5, 0.5), (0.5, 0.5, 0.5), (0.5, 0.5, -0.5), (-0.5, 0.5, -0.5))),
        ((0, -1, 0), ((-0.5, -0.5, -0.5), (0.5, -0.5, -0.5), (0.5, -0.5, 0.5), (-0.5, -0.5, 0.5))),
    )
    verts, normals, idx = [], [], []
    for n, quad in faces:
        base = len(verts)
        for v in quad:
            verts.extend(v)
            normals.extend(n)
        idx.extend((base, base + 1, base + 2, base, base + 2, base + 3))
    return verts, normals, idx


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("export_json")
    ap.add_argument("--out", default="scenegltf_out")
    ap.add_argument("--name", default="")
    ap.add_argument("--only-source", default="", help="filter items by source field (e.g. ism)")
    args = ap.parse_args()

    data = json.load(open(args.export_json, encoding="utf-8"))
    map_name = args.name or os.path.basename(args.export_json).rsplit(".", 1)[0]
    items = [it for it in data.get("items", []) if it.get("kind") == "static_mesh"]
    if args.only_source:
        items = [it for it in items if it.get("source") == args.only_source]
    if not items:
        raise SystemExit("no static_mesh items to convert")

    groups = {}
    for it in items:
        key = "M:" + it["mesh"] if it.get("mesh") else "U:" + str(it.get("actor_cls", "Unknown"))
        groups.setdefault(key, []).append(it)

    verts, normals, indices = unit_box()
    os.makedirs(args.out, exist_ok=True)
    bin_name = map_name + ".bin"
    buffers = bytearray()

    def add_accessor(component_type, count, payload, minmax=None):
        off = len(buffers)
        buffers.extend(payload)
        acc = {"buffer": 0, "byteOffset": off, "componentType": component_type, "count": count, "type": None}
        return acc

    # accessors: 0 box POSITION, 1 box NORMAL, 2 box indices; per-group: TRS
    accs = []
    pos_payload = b"".join(struct.pack("<fff", *verts[k:k + 3]) for k in range(0, len(verts), 3))
    pos_min = [min(verts[k::3]) for k in range(3)]
    pos_max = [max(verts[k::3]) for k in range(3)]
    accs.append({"buffer": 0, "byteOffset": 0, "componentType": 5126, "count": len(verts) // 3,
                 "type": "VEC3", "min": pos_min, "max": pos_max})
    buffers.extend(pos_payload)
    off_n = len(buffers)
    buffers.extend(b"".join(struct.pack("<fff", *normals[k:k + 3]) for k in range(0, len(normals), 3)))
    accs.append({"buffer": 0, "byteOffset": off_n, "componentType": 5126, "count": len(normals) // 3, "type": "VEC3"})
    off_i = len(buffers)
    buffers.extend(b"".join(struct.pack("<H", v) for v in indices))
    accs.append({"buffer": 0, "byteOffset": off_i, "componentType": 5123, "count": len(indices), "type": "SCALAR"})

    meshes, nodes, group_report = [], [], []
    for gi, (key, group) in enumerate(sorted(groups.items())):
        trans, rots, scales = [], [], []
        for it in group:
            x, y, z = it.get("loc", (0, 0, 0))
            p, yw, r = it.get("rot", (0, 0, 0))
            s = it.get("scale", (1, 1, 1))
            tx, ty, tz = vec_apply(M_UE_TO_GLTF, (x * SCALE_CM_TO_M, y * SCALE_CM_TO_M, z * SCALE_CM_TO_M))
            trans.extend((tx, ty, tz))
            rots.extend(rotvec_to_gltf_quat(p, yw, r))
            sx, sy2, sz = s
            sx2, sz2, sy2g = vec_apply(M_UE_TO_GLTF, (sx, sy2, sz))
            scales.extend((sx2, sy2g, sz2))
        base = len(accs)
        accs.append({"buffer": 0, "byteOffset": len(buffers), "componentType": 5126, "count": len(group), "type": "VEC3"})
        buffers.extend(b"".join(struct.pack("<fff", *trans[k:k + 3]) for k in range(0, len(trans), 3)))
        accs.append({"buffer": 0, "byteOffset": len(buffers), "componentType": 5126, "count": len(group), "type": "VEC4"})
        buffers.extend(b"".join(struct.pack("<ffff", *rots[k:k + 4]) for k in range(0, len(rots), 4)))
        accs.append({"buffer": 0, "byteOffset": len(buffers), "componentType": 5126, "count": len(group), "type": "VEC3"})
        buffers.extend(b"".join(struct.pack("<fff", *scales[k:k + 3]) for k in range(0, len(scales), 3)))
        meshes.append({
            "name": key.split(":", 1)[1][:80],
            "primitives": [{"attributes": {"POSITION": 0, "NORMAL": 1}, "indices": 2, "mode": 4}],
        })
        # EXT_mesh_gpu_instancing lives on the NODE (spec), pointing at TRS accessors
        nodes.append({"mesh": gi, "name": ("grp%02d " % gi) + key.split(":", 1)[1][:70],
                      "extensions": {"EXT_mesh_gpu_instancing": {"attributes": {
                          "TRANSLATION": base, "ROTATION": base + 1, "SCALE": base + 2}}}})
        kind = "resolved" if key.startswith("M:") else "bp-template"
        group_report.append({"group": key, "kind": kind, "instances": len(group)})

    gltf = {
        "asset": {"version": "2.0", "generator": "levels ism_to_scenegltf (BP ISM offline inspection)"},
        "scene": 0,
        "scenes": [{"nodes": list(range(len(nodes)))}],
        "nodes": nodes,
        "meshes": meshes,
        "accessors": accs,
        "buffers": [{"byteLength": len(buffers), "uri": bin_name}],
        "bufferViews": [
            {"buffer": 0, "byteOffset": 0, "byteLength": len(buffers)},
        ],
        "extensionsUsed": ["EXT_mesh_gpu_instancing"],
    }
    # bufferViews: point accessors at their offsets via one big bufferView is invalid; use per-accessor views
    views = []
    for acc in gltf["accessors"]:
        if acc["buffer"] == 0 and "byteOffset" in acc and acc.get("type"):
            pass
    # rebuild bufferViews properly: first three for box (pos/nrm/idx), then one per group accessor
    gltf["bufferViews"] = [
        {"buffer": 0, "byteOffset": 0, "byteLength": len(pos_payload)},
        {"buffer": 0, "byteOffset": off_n, "byteLength": len(normals) * 12},
        {"buffer": 0, "byteOffset": off_i, "byteLength": len(indices) * 2},
    ]
    for acc in accs[3:]:
        elem = {"VEC3": 12, "VEC4": 16}[acc["type"]]
        gltf["bufferViews"].append({"buffer": 0, "byteOffset": acc["byteOffset"],
                                    "byteLength": elem * acc["count"]})
    # fix accessor bufferView indices
    gltf["accessors"][0]["bufferView"] = 0
    gltf["accessors"][1]["bufferView"] = 1
    gltf["accessors"][2]["bufferView"] = 2
    for k, acc in enumerate(accs[3:]):
        gltf["accessors"][3 + k]["bufferView"] = 3 + k
        del gltf["accessors"][3 + k]["byteOffset"]

    base_out = os.path.join(args.out, map_name)
    with open(base_out + ".bin", "wb") as f:
        f.write(buffers)
    with open(base_out + ".gltf", "w", encoding="utf-8") as f:
        json.dump(gltf, f, ensure_ascii=False, indent=1)
    # SceneBatch sidecar: empty config is valid (instances still expand; nav shows 未配置)
    with open(base_out + ".scene.json", "w", encoding="utf-8") as f:
        json.dump({}, f, ensure_ascii=False, indent=1)
    with open(base_out + ".groups.json", "w", encoding="utf-8") as f:
        json.dump({"map": data.get("map", map_name), "groups": group_report,
                   "total_instances": len(items)}, f, ensure_ascii=False, indent=1)

    print("groups=%d instances=%d -> %s.gltf/%s.bin" % (len(groups), len(items), base_out, base_out))
    for g in group_report:
        print("  %-90s %6d  [%s]" % (g["group"][:90], g["instances"], g["kind"]))


if __name__ == "__main__":
    main()
