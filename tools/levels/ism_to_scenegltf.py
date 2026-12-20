"""Convert levels export JSON (umap-parsed) to a glTF 2.0 scene for SceneBatch. v4 (clean).

Pipeline: levels export JSON -> this script -> EXT_mesh_gpu_instancing glTF scene
        -> tools/scene_batch/scene_batch.py -> GLB + reports (offline BP ISM inspection).

BP-template ISM meshes are resolved via bp_ism_mesh_resolve.py's table and embedded with
real geometry from assets' per-mesh glTF exports (POSITION/NORMAL/TEXCOORD_0 + indices).
"""
import argparse
import json
import math
import os
import struct

DEG2RAD = math.pi / 180.0
SCALE_CM_TO_M = 0.01
M_UE_TO_GLTF = ((1.0, 0.0, 0.0), (0.0, 0.0, -1.0), (0.0, 1.0, 0.0))
CBYTES = {5126: 4, 5125: 4, 5123: 2, 5122: 2, 5121: 1}
NCOMP = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}


class BufferBuilder:
    """Accumulates one output buffer; every accessor gets a consistent bufferView."""

    def __init__(self):
        self.buf = bytearray()
        self.views = []

    def add_accessor(self, payload, count, ctype, acc_type, minmax=None):
        assert len(payload) == CBYTES[ctype] * NCOMP[acc_type] * count, \
            "payload %d != %d" % (len(payload), CBYTES[ctype] * NCOMP[acc_type] * count)
        off = self.add(payload)
        # dedicated bufferView per accessor: SceneBatch does not honour accessor.byteOffset
        view = {"buffer": 0, "byteOffset": off, "byteLength": len(payload)}
        self.views.append(view)
        acc = {"buffer": 0, "bufferView": len(self.views) - 1,
               "componentType": ctype, "count": count, "type": acc_type}
        if minmax:
            acc["min"], acc["max"] = minmax
        return acc, len(self.views) - 1

    def add(self, payload):
        while len(self.buf) % 4:
            self.buf.append(0)  # 4-byte alignment covers every glTF component type
        off = len(self.buf)
        self.buf.extend(payload)
        return off


def pack_vec(comps, floats):
    return b"".join(struct.pack("<" + "f" * comps, *floats[k:k + comps])
                    for k in range(0, len(floats), comps))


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


def rot_to_gltf_quat(pitch_d, yaw_d, roll_d):
    p, y, r = pitch_d * DEG2RAD * 0.5, yaw_d * DEG2RAD * 0.5, roll_d * DEG2RAD * 0.5
    sp, cp = math.sin(p), math.cos(p)
    sy, cy = math.sin(y), math.cos(y)
    sr, cr = math.sin(r), math.cos(r)
    q = (
        cr * sp * sy - sr * cp * cy,
        -cr * sp * cy - sr * cp * sy,
        cr * cp * sy - sr * sp * cy,
        cr * cp * cy + sr * sp * sy,
    )
    mx = (-math.sqrt(0.5), 0.0, 0.0, math.sqrt(0.5))  # -90 deg about X: UE(Z-up) -> glTF(Y-up)
    mi = (math.sqrt(0.5), 0.0, 0.0, math.sqrt(0.5))
    q = quat_mul(mx, quat_mul(q, mi))
    n = math.sqrt(sum(c * c for c in q)) or 1.0
    return tuple(c / n for c in q)


def ue_loc_to_gltf(loc):
    x, y, z = loc
    return vec_apply(M_UE_TO_GLTF, (x * SCALE_CM_TO_M, y * SCALE_CM_TO_M, z * SCALE_CM_TO_M))


def ue_scale_to_gltf(scale):
    return vec_apply(M_UE_TO_GLTF, tuple(scale))


def read_accessor(mesh_dir, gltf, acc_idx):
    acc = gltf["accessors"][acc_idx]
    bv = gltf["bufferViews"][acc["bufferView"]]
    uri = gltf["buffers"][bv["buffer"]]["uri"]
    data = open(os.path.join(mesh_dir, uri), "rb").read()
    off = bv.get("byteOffset", 0) + acc.get("byteOffset", 0)
    n = CBYTES[acc["componentType"]] * NCOMP[acc["type"]] * acc["count"]
    payload = data[off:off + n]
    if len(payload) < n:
        raise ValueError("source buffer too small for accessor %d" % acc_idx)
    return payload, acc["count"], acc["componentType"], acc["type"], acc.get("min"), acc.get("max")


def load_mesh_geometry(mesh_gltf_path):
    gltf = json.load(open(mesh_gltf_path, encoding="utf-8"))
    mesh_dir = os.path.dirname(mesh_gltf_path)
    prims = []
    for mesh in gltf.get("meshes", []):
        for prim in mesh.get("primitives", []):
            attrs = prim.get("attributes", {})
            entry = {"pos": read_accessor(mesh_dir, gltf, attrs["POSITION"])}
            if "NORMAL" in attrs:
                entry["nrm"] = read_accessor(mesh_dir, gltf, attrs["NORMAL"])
            if "TEXCOORD_0" in attrs:
                entry["uv"] = read_accessor(mesh_dir, gltf, attrs["TEXCOORD_0"])
            entry["idx"] = (read_accessor(mesh_dir, gltf, prim["indices"])
                            if "indices" in prim else None)
            prims.append(entry)
    return prims


def box_geometry(bb):
    faces = (
        ((0, 0, 1), ((-0.5, -0.5, 0.5), (0.5, -0.5, 0.5), (0.5, 0.5, 0.5), (-0.5, 0.5, 0.5))),
        ((0, 0, -1), ((0.5, -0.5, -0.5), (-0.5, -0.5, -0.5), (-0.5, 0.5, -0.5), (0.5, 0.5, -0.5))),
        ((1, 0, 0), ((0.5, -0.5, 0.5), (0.5, -0.5, -0.5), (0.5, 0.5, -0.5), (0.5, 0.5, 0.5))),
        ((-1, 0, 0), ((-0.5, -0.5, -0.5), (-0.5, -0.5, 0.5), (-0.5, 0.5, 0.5), (-0.5, 0.5, -0.5))),
        ((0, 1, 0), ((-0.5, 0.5, 0.5), (0.5, 0.5, 0.5), (0.5, 0.5, -0.5), (-0.5, 0.5, -0.5))),
        ((0, -1, 0), ((-0.5, -0.5, -0.5), (0.5, -0.5, -0.5), (0.5, -0.5, 0.5), (-0.5, -0.5, 0.5))),
    )
    verts, normals, indices = [], [], []
    for n, quad in faces:
        base = len(verts)
        for v in quad:
            verts.extend(v)
            normals.extend(n)
        indices.extend((base, base + 1, base + 2, base, base + 2, base + 3))
    pos = pack_vec(3, verts)
    nrm = pack_vec(3, normals)
    idx = b"".join(struct.pack("<H", v) for v in indices)
    pa, _ = bb.add_accessor(pos, len(verts) // 3, 5126, "VEC3",
                            ([min(verts[k::3]) for k in range(3)], [max(verts[k::3]) for k in range(3)]))
    na, _ = bb.add_accessor(nrm, len(normals) // 3, 5126, "VEC3")
    ia, _ = bb.add_accessor(idx, len(indices), 5123, "SCALAR")
    return [{"attributes": {"POSITION": pa, "NORMAL": na}, "indices": ia, "mode": 4}]


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("export_json")
    ap.add_argument("--out", default="scenegltf_out")
    ap.add_argument("--name", default="")
    ap.add_argument("--only-source", default="")
    ap.add_argument("--bp-mesh-table", default="")
    ap.add_argument("--mesh-manifest", default="")
    ap.add_argument("--mesh-gltf-root", default="")
    args = ap.parse_args()

    data = json.load(open(args.export_json, encoding="utf-8"))
    map_name = args.name or os.path.basename(args.export_json).rsplit(".", 1)[0]
    items = [it for it in data.get("items", []) if it.get("kind") == "static_mesh"]
    if args.only_source:
        items = [it for it in items if it.get("source") == args.only_source]
    if not items:
        raise SystemExit("no static_mesh items to convert")

    table = {}
    if args.bp_mesh_table and os.path.exists(args.bp_mesh_table):
        table = json.load(open(args.bp_mesh_table, encoding="utf-8"))
    manifest = {}
    if args.mesh_manifest and os.path.exists(args.mesh_manifest):
        for ln in open(args.mesh_manifest, encoding="utf-8"):
            c = ln.rstrip("\n").split("\t")
            if len(c) >= 4 and c[0].startswith("/Game/"):
                manifest[c[0]] = os.path.join(args.mesh_gltf_root, c[2].replace("/", os.sep))

    groups = {}
    for it in items:
        cls = str(it.get("actor_cls", "Unknown"))
        mesh = it.get("mesh")
        if not mesh:
            mesh = (table.get(cls) or {}).get("mesh")
        key = "M:" + mesh if mesh else "U:" + cls
        groups.setdefault(key, []).append(it)

    os.makedirs(args.out, exist_ok=True)
    bb = BufferBuilder()
    accs, meshes, nodes = [], [], []
    copied_bins = set()
    def emit_payload_prims(prims):
        primitives = []
        for p in prims:
            pay, cnt, ct, at, mn, mx = p["pos"]
            if mn is None or mx is None:
                fl = struct.unpack("<" + "f" * (len(pay) // 4), pay)
                mn = [min(fl[k::3]) for k in range(3)]
                mx = [max(fl[k::3]) for k in range(3)]
            pa, _ = bb.add_accessor(pay, cnt, ct, at, (mn, mx))
            accs.append(pa)
            attrs = {"POSITION": len(accs) - 1}
            if p.get("nrm"):
                pay2, cnt2, ct2, at2, _, _ = p["nrm"]
                na, _ = bb.add_accessor(pay2, cnt2, ct2, at2)
                accs.append(na)
                attrs["NORMAL"] = len(accs) - 1
            if p.get("uv"):
                pay3, cnt3, ct3, at3, _, _ = p["uv"]
                ua, _ = bb.add_accessor(pay3, cnt3, ct3, at3)
                accs.append(ua)
                attrs["TEXCOORD_0"] = len(accs) - 1
            if p["idx"]:
                ip, icnt, ict, iat, _, _ = p["idx"]
                ia, _ = bb.add_accessor(ip, icnt, ict, iat)
                accs.append(ia)
                primitives.append({"attributes": attrs, "indices": len(accs) - 1, "mode": 4})
            else:
                primitives.append({"attributes": attrs, "mode": 4})
        return primitives



    group_report = []
    for gi, (key, group) in enumerate(sorted(groups.items())):
        mesh_path = key.split(":", 1)[1] if key.startswith("M:") else ""
        kind = "resolved"
        if not key.startswith("M:"):
            cls = key.split(":", 1)[1]
            r = table.get(cls) or {}
            mesh_path = r.get("mesh") or ""
            kind = "bp-template-resolved" if mesh_path else "bp-template-placeholder"
        display = (mesh_path or key.split(":", 1)[1])[:80]

        prims = []
        if mesh_path:
            gpath = manifest.get(mesh_path) or manifest.get(mesh_path + ".0")
            if gpath and os.path.exists(gpath):
                try:
                    prims = load_mesh_geometry(gpath)
                    binuri = os.path.basename(gpath).rsplit(".", 1)[0] + ".bin"
                    src_bin = os.path.splitext(gpath)[0] + ".bin"
                    if binuri not in copied_bins and os.path.exists(src_bin):
                        open(os.path.join(args.out, binuri), "wb").write(open(src_bin, "rb").read())
                    copied_bins.add(binuri)
                except Exception as ex:
                    print("  geometry load failed for %s: %r" % (mesh_path, ex))
                    prims = []
        if prims:
            primitives = emit_payload_prims(prims)
        else:
            primitives = box_geometry(bb)

        trans, rots, scales = [], [], []
        for it in group:
            trans.extend(ue_loc_to_gltf(it.get("loc", (0, 0, 0))))
            rots.extend(rot_to_gltf_quat(*it.get("rot", (0, 0, 0))))
            scales.extend(ue_scale_to_gltf(it.get("scale", (1, 1, 1))))
        ta, _ = bb.add_accessor(pack_vec(3, trans), len(group), 5126, "VEC3")
        accs.append(ta)
        ra, _ = bb.add_accessor(pack_vec(4, rots), len(group), 5126, "VEC4")
        accs.append(ra)
        sa, _ = bb.add_accessor(pack_vec(3, scales), len(group), 5126, "VEC3")
        accs.append(sa)
        meshes.append({"name": display, "primitives": primitives})
        nodes.append({"mesh": len(meshes) - 1,
                      "name": ("grp%02d " % gi) + display[:70],
                      "extensions": {"EXT_mesh_gpu_instancing": {"attributes": {
                          "TRANSLATION": len(accs) - 3, "ROTATION": len(accs) - 2,
                          "SCALE": len(accs) - 1}}}})
        group_report.append({"group": key, "mesh": mesh_path, "kind": kind, "instances": len(group)})

    scene_bin = os.path.join(args.out, map_name + ".bin")
    open(scene_bin, "wb").write(bb.buf)
    gltf = {
        "asset": {"version": "2.0",
                  "generator": "levels ism_to_scenegltf v4 (BP ISM offline inspection, real geometry)"},
        "scene": 0,
        "scenes": [{"nodes": list(range(len(nodes)))}],
        "nodes": nodes,
        "meshes": meshes,
        "accessors": accs,
        "bufferViews": bb.views,
        "buffers": [{"byteLength": len(bb.buf), "uri": map_name + ".bin"}],
        "extensionsUsed": ["EXT_mesh_gpu_instancing"],
    }
    base_out = os.path.join(args.out, map_name)
    json.dump(gltf, open(base_out + ".gltf", "w", encoding="utf-8"), ensure_ascii=False)
    json.dump({}, open(base_out + ".scene.json", "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    json.dump({"map": data.get("map", map_name), "groups": group_report,
               "total_instances": len(items), "buffer_bytes": len(bb.buf)},
              open(base_out + ".groups.json", "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    real = sum(1 for g in group_report if g["kind"].endswith("resolved"))
    print("groups=%d instances=%d real-geometry-groups=%d buffer=%.1f MB -> %s.gltf"
          % (len(groups), len(items), real, len(bb.buf) / 1048576.0, base_out))
    for g in group_report:
        print("  %-70s %7d  [%s]" % (g["mesh"] or g["group"][:70], g["instances"], g["kind"]))


if __name__ == "__main__":
    main()
