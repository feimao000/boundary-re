"""SceneBatch: local glTF 2.0 workbench for editable authoring projects."""
import argparse
import base64
from collections import defaultdict
from copy import deepcopy
import csv
import heapq
import json
import math
import os
from pathlib import Path
import re
import shutil
import struct
import sys
import tempfile
import time
from urllib.parse import unquote, urlsplit

EXT = "EXT_mesh_gpu_instancing"
MAX_INSTANCES = 500_000
PNG = b"\x89PNG\r\n\x1a\n"


def check(ok, message):
    if not ok:
        raise ValueError(message)


def ref(seq, index, what):
    check(type(index) is int and 0 <= index < len(seq), f"{what} 索引无效 {index}")
    return seq[index]


def json_text(obj, pretty=False):
    return json.dumps(obj, ensure_ascii=False, allow_nan=False, indent=2 if pretty else None,
                      separators=None if pretty else (",", ":"))


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def local_path(root, uri):
    parts = urlsplit(uri)
    check(not parts.scheme and not parts.netloc and not parts.query and not parts.fragment,
          "仅接受本地相对路径")
    name = unquote(parts.path, errors="strict")
    check(name and not name.startswith(("/", "\\")) and ":" not in name, "无效的资源路径")
    target = (root / name).resolve()
    check(target.is_relative_to(root) and target.is_file(), f"项目内缺少文件 {uri}")
    return target


def resource(root, uri):
    if uri.startswith("data:"):
        head, sep, data = uri.partition(",")
        check(sep and head.endswith(";base64"), "仅支持 base64 数据 URI")
        return base64.b64decode(data, validate=True)
    return local_path(root, uri).read_bytes()


def picture_type(raw):
    if raw.startswith(PNG):
        check(len(raw) >= 33 and raw[12:16] == b"IHDR" and b"IEND" in raw[-16:], "PNG 图片不完整")
        return "image/png"
    if raw.startswith(b"\xff\xd8") and raw.endswith(b"\xff\xd9"):
        return "image/jpeg"
    raise ValueError("请使用 PNG 或 JPEG 贴图")


def unpack(path):
    check(path.suffix.lower() in (".gltf", ".glb"), "请选择 glTF 2.0 的 .gltf 或 .glb 文件")
    if path.suffix.lower() == ".gltf":
        return read_json(path), None
    with path.open("rb") as f:
        magic, version, length = struct.unpack("<4sII", f.read(12))
        check(magic == b"glTF" and version == 2 and length == path.stat().st_size, "GLB 文件头无效")
        size, kind = struct.unpack("<I4s", f.read(8))
        check(kind == b"JSON" and size <= length - 20 and size % 4 == 0, "GLB JSON 块无效")
        doc = json.loads(f.read(size))
        binary = None
        if f.tell() < length:
            size, kind = struct.unpack("<I4s", f.read(8))
            check(kind == b"BIN\0" and size == length - f.tell() and size % 4 == 0, "GLB 二进制块无效")
            binary = f.read(size)
    return doc, binary


class Scene:
    def __init__(self, path):
        self.path = path.resolve()
        self.root = self.path.parent
        self.doc, embedded = unpack(self.path)
        d = self.doc
        check(d.get("asset", {}).get("version") == "2.0", "需要 glTF 2.0")
        unsupported = set(d.get("extensionsUsed", [])) & {
            "KHR_draco_mesh_compression", "EXT_meshopt_compression", "KHR_texture_basisu",
            "EXT_texture_webp", "MSFT_texture_dds", "EXT_structural_metadata",
        }
        check(not unsupported, "请先在创作工具中导出标准 glTF 数据，遇到 " + ", ".join(sorted(unsupported)))
        self.bin = bytearray()
        self.views = d.setdefault("bufferViews", [])
        offsets, lengths = [], []
        for i, buf in enumerate(d.get("buffers", [])):
            data = resource(self.root, buf["uri"]) if "uri" in buf else (embedded if i == 0 else None)
            length = buf["byteLength"]
            check(data is not None and 0 < length <= len(data), f"缓冲区 {i} 缺少数据")
            self.align()
            offsets.append(len(self.bin))
            lengths.append(length)
            self.bin.extend(memoryview(data)[:length])
        for v in self.views:
            i, start, size = v["buffer"], v.get("byteOffset", 0), v["byteLength"]
            end = ref(lengths, i, "缓冲区")
            check(0 <= start and size > 0 and start + size <= end, "bufferView 超出数据范围")
            v.update(buffer=0, byteOffset=start + offsets[i])
        self.images = d.setdefault("images", [])
        self.textures = d.setdefault("textures", [])
        self.materials = d.setdefault("materials", [])
        self.nodes = d.setdefault("nodes", [])
        self.meshes = d.get("meshes", [])
        self.repairs = []
        self.instance_counts = []
        self.links = []
        self.config = self.path.with_suffix(".scene.json")
        self.rules = read_json(self.config) if self.config.is_file() else {}
        check(isinstance(self.rules, dict), "场景配置需要 JSON 对象")
        unknown = set(self.rules) - {"images", "materials", "bindings", "navigation"}
        check(not unknown, "不支持的场景配置项 " + ", ".join(sorted(unknown)))
        self.image_cache = {}

    def align(self):
        self.bin.extend(b"\0" * (-len(self.bin) % 4))

    def append_data(self, data):
        self.align()
        self.views.append({"buffer": 0, "byteOffset": len(self.bin), "byteLength": len(data)})
        self.bin.extend(data)
        return len(self.views) - 1

    def embed(self, img, raw):
        img["mimeType"] = picture_type(raw)
        img["bufferView"] = self.append_data(raw)
        img.pop("uri", None)

    def texture(self, filename):
        path = local_path(self.root, filename)
        if path not in self.image_cache:
            img = {"name": path.stem}
            self.embed(img, path.read_bytes())
            self.images.append(img)
            self.textures.append({"source": len(self.images) - 1})
            self.image_cache[path] = len(self.textures) - 1
        return self.image_cache[path]

    def bind(self):
        pool = defaultdict(list)
        texdir = self.root / "textures"
        if texdir.is_dir():
            for path in texdir.rglob("*"):
                if path.is_file() and path.suffix.lower() in (".png", ".jpg", ".jpeg"):
                    pool[path.name.casefold()].append(path.relative_to(self.root).as_posix())
        overrides = self.rules.get("images", {})
        matched = set()
        for i, img in enumerate(self.images):
            uri = img.get("uri", "")
            if uri and uri in overrides:
                matched.add(uri)
                self.embed(img, resource(self.root, overrides[uri]))
                self.repairs.append([i, uri, overrides[uri]])
            elif uri:
                try:
                    raw = resource(self.root, uri)
                except ValueError:
                    choices = pool.get(Path(unquote(urlsplit(uri).path)).name.casefold(), [])
                    check(len(choices) == 1, f"贴图 {uri} 找到 {len(choices)} 个候选，请在 images 指定")
                    raw = resource(self.root, choices[0])
                    self.repairs.append([i, uri, choices[0]])
                self.embed(img, raw)
            else:
                view = ref(self.views, img["bufferView"], "内嵌图片")
                start = view["byteOffset"]
                mime = picture_type(bytes(self.bin[start:start + view["byteLength"]]))
                check(img.get("mimeType") == mime, "内嵌图片类型不一致")
        check(set(overrides) == matched, "images 中有未匹配的原始贴图路径")
        slots = {
            "baseColor": ("pbrMetallicRoughness", "baseColorTexture"),
            "metallicRoughness": ("pbrMetallicRoughness", "metallicRoughnessTexture"),
            "normal": (None, "normalTexture"), "occlusion": (None, "occlusionTexture"),
            "emissive": (None, "emissiveTexture"),
        }
        mat_ids = defaultdict(list)
        for i, m in enumerate(self.materials):
            mat_ids[m.get("name", "")].append(i)
        rules = self.rules.get("materials", {})
        for name in rules:
            if name not in mat_ids:
                mat_ids[name].append(len(self.materials))
                self.materials.append({"name": name})
            check(len(mat_ids[name]) == 1, "材质重名 " + name)
        for binding in self.rules.get("bindings", []):
            idx, p, name = binding["mesh"], binding["primitive"], binding["material"]
            mesh = ref(self.meshes, idx, "网格")
            prim = ref(mesh["primitives"], p, "材质槽")
            check(len(mat_ids[name]) == 1, "材质不存在或重名 " + name)
            prim["material"] = mat_ids[name][0]
        for i, mat in enumerate(self.materials):
            name = mat.get("name", "")
            assignments = rules.get(name, {})
            check(set(assignments) <= set(slots), f"{name} 的贴图通道无效")
            for channel, (parent, key) in slots.items():
                owner = mat.get(parent, {}) if parent else mat
                filename = assignments.get(channel)
                if name and key not in owner and filename is None:
                    candidates = [f for ext in (".png", ".jpg", ".jpeg")
                                  for f in pool.get((name + "_" + channel + ext).casefold(), [])]
                    check(len(candidates) <= 1, f"{name} 的 {channel} 贴图有多个候选")
                    if candidates:
                        check(len(mat_ids[name]) == 1, "自动绑定时发现重名材质 " + name)
                        filename = candidates[0]
                if filename is not None:
                    if parent:
                        owner = mat.setdefault(parent, {})
                    owner[key] = dict(owner.get(key, {}), index=self.texture(filename))
                    if channel == "emissive":
                        mat.setdefault("emissiveFactor", [1, 1, 1])
                    self.links.append([i, name, channel, filename])
        for tx in self.textures:
            ref(self.images, tx["source"], "贴图图片")
        for mesh in self.meshes:
            for prim in mesh["primitives"]:
                if "material" not in prim:
                    continue
                mat = ref(self.materials, prim["material"], "材质")
                for parent, key in slots.values():
                    entry = (mat.get(parent, {}) if parent else mat).get(key)
                    if entry is None:
                        continue
                    ref(self.textures, entry["index"], "材质贴图")
                    uv = entry.get("extensions", {}).get("KHR_texture_transform", {}).get("texCoord", entry.get("texCoord", 0))
                    check(f"TEXCOORD_{uv}" in prim["attributes"], f"网格缺少贴图坐标 TEXCOORD_{uv}")

    def values(self, index, shape, types):
        a = ref(self.doc["accessors"], index, "accessor")
        fmt = {5120: "b", 5121: "B", 5122: "h", 5123: "H", 5125: "I", 5126: "f"}
        count, typ = a["count"], a["componentType"]
        check(a["type"] == shape and typ in types, f"accessor {index} 格式不匹配")
        check("sparse" not in a, "请在导出时关闭 sparse accessor")
        check(type(count) is int and count > 0, "无效的 accessor 数量")
        v = ref(self.views, a["bufferView"], "bufferView")
        width = {"SCALAR": 1, "VEC3": 3, "VEC4": 4}[shape]
        block = struct.Struct("<" + fmt[typ] * width)
        step = v.get("byteStride", block.size)
        off = a.get("byteOffset", 0)
        check(off >= 0 and step >= block.size and off + step * (count - 1) + block.size <= v["byteLength"],
              f"accessor {index} 超出缓冲区")
        factor = {5120: 127, 5122: 32767}.get(typ)
        check(bool(a.get("normalized")) == bool(factor), f"accessor {index} 归一化标志不正确")
        def rows():
            for n in range(count):
                row = block.unpack_from(self.bin, v["byteOffset"] + off + n * step)
                if factor:
                    row = tuple(max(-1., x / factor) for x in row)
                check(all(map(math.isfinite, row)), "坐标出现非有限数")
                yield row
        return count, rows()

    def expand(self):
        fields = {"TRANSLATION": ("translation", "VEC3", (5126,)),
                  "ROTATION": ("rotation", "VEC4", (5126, 5120, 5122)),
                  "SCALE": ("scale", "VEC3", (5126,))}
        total = 0
        for i in range(len(self.nodes)):
            node = self.nodes[i]
            exts = node.get("extensions", {})
            if EXT not in exts:
                continue
            attrs = exts[EXT]["attributes"]
            check(attrs and set(attrs) <= set(fields), "发现自定义实例属性，已停止以避免丢失数据")
            check("skin" not in node and "weights" not in node, "暂不展开骨骼或变形实例")
            mesh = node["mesh"]
            ref(self.meshes, mesh, "实例网格")
            streams = {}
            count = None
            for key, accessor in attrs.items():
                field, shape, types = fields[key]
                n, it = self.values(accessor, shape, types)
                check(count in (None, n), "同组实例的属性数量不同")
                count, streams[field] = n, it
            total += count
            check(total <= MAX_INSTANCES, "实例总量超过 500,000，请按场景分批")
            children = node.setdefault("children", [])
            first = len(self.nodes)
            for n in range(count):
                child = {"mesh": mesh, "name": f"instance_{i}_{n}"}
                for field, stream in streams.items():
                    row = next(stream)
                    if field == "rotation":
                        norm = math.sqrt(sum(x*x for x in row))
                        check(norm > 1e-8, "实例四元数长度为零")
                        row = tuple(x/norm for x in row)
                    child[field] = list(row)
                children.append(len(self.nodes))
                self.nodes.append(child)
            self.instance_counts.append({"group": i, "first": first, "count": count, "mesh": mesh})
            del node["mesh"], exts[EXT]
            if not exts:
                node.pop("extensions")
        for key in ("extensionsUsed", "extensionsRequired"):
            if EXT in self.doc.get(key, []):
                self.doc[key].remove(EXT)
                if not self.doc[key]:
                    del self.doc[key]
        return total

    def write_glb(self, path):
        d = self.doc
        if self.bin:
            d["buffers"] = [{"byteLength": len(self.bin)}]
        for key in ("textures", "materials", "images", "bufferViews", "buffers", "nodes"):
            if not d.get(key):
                d.pop(key, None)
        payload = json_text(d).encode("utf-8")
        payload += b" " * (-len(payload) % 4)
        self.align()
        total = len(payload) + 20 + (8 + len(self.bin) if self.bin else 0)
        with path.open("wb") as f:
            f.write(struct.pack("<4sIIII", b"glTF", 2, total, len(payload), 0x4e4f534a))
            f.write(payload)
            if self.bin:
                f.write(struct.pack("<I4s", len(self.bin), b"BIN\0"))
                f.write(self.bin)


def matrix(node):
    if "matrix" in node:
        m = node["matrix"]
        check(len(m) == 16 and all(map(math.isfinite, m)), "节点矩阵无效")
        return tuple(m)
    x, y, z, w = node.get("rotation", [0, 0, 0, 1])
    a, b, c = node.get("scale", [1, 1, 1])
    tx, ty, tz = node.get("translation", [0, 0, 0])
    return ((1-2*(y*y+z*z))*a, 2*(x*y+w*z)*a, 2*(x*z-w*y)*a, 0,
            2*(x*y-w*z)*b, (1-2*(x*x+z*z))*b, 2*(y*z+w*x)*b, 0,
            2*(x*z+w*y)*c, 2*(y*z-w*x)*c, (1-2*(x*x+y*y))*c, 0,
            tx, ty, tz, 1)


def product(a, b):
    return tuple(sum(a[4*k+r] * b[4*c+k] for k in range(4))
                 for c in range(4) for r in range(4))


def world_matrix(nodes, idx):
    parents = {}
    for i, node in enumerate(nodes):
        for child in node.get("children", []):
            ref(nodes, child, "子节点")
            check(child not in parents, f"节点 {child} 挂在多个父节点上")
            parents[child] = i
    m = matrix(ref(nodes, idx, "导航节点"))
    visited = {idx}
    while idx in parents:
        idx = parents[idx]
        check(idx not in visited, "节点存在循环引用")
        visited.add(idx)
        m = product(matrix(nodes[idx]), m)
    return m


def transform(m, xyz):
    x, y, z = xyz
    row = tuple(round(m[i]*x+m[i+4]*y+m[i+8]*z+m[i+12], 6) for i in range(3))
    check(all(map(math.isfinite, row)), "导航顶点坐标无效")
    return row


def midpoint(a, b):
    return tuple((x+y)/2 for x, y in zip(a, b))


def search(adj, centers, start, end):
    dist, prev = {start: 0.}, {}
    queue = [(0., start)]
    while queue:
        cost, i = heapq.heappop(queue)
        if cost > dist[i]:
            continue
        if i == end:
            route = [end]
            while route[-1] != start:
                route.append(prev[route[-1]])
            return route, cost
        for j, portal in adj[i].items():
            new = cost + math.dist(centers[i], portal) + math.dist(portal, centers[j])
            if new < dist.get(j, math.inf):
                dist[j], prev[j] = new, i
                heapq.heappush(queue, (new, j))
    return [], None


def navigation(scene):
    nav = scene.rules.get("navigation")
    if nav is None:
        return {"status": "not_configured"}
    idx = nav["node"]
    node = ref(scene.nodes, idx, "导航节点")
    check(EXT not in node.get("extensions", {}) and "skin" not in node, "请使用独立的静态导航网格")
    m = world_matrix(scene.nodes, idx)
    mesh = ref(scene.meshes, node["mesh"], "导航网格")
    width = float(nav.get("minWidth", 0.55))
    slope = float(nav.get("maxSlope", 45.0))
    check(0 <= width < 1e6 and 0 <= slope < 90, "minWidth 或 maxSlope 数值无效")
    triangles, centers, owners = [], [], defaultdict(list)
    omitted = 0
    for prim in mesh["primitives"]:
        check(prim.get("mode", 4) == 4, "导航表面需要 TRIANGLES")
        n, pos = scene.values(prim["attributes"]["POSITION"], "VEC3", (5126,))
        check(n <= 750000, "单个导航网格顶点过多")
        vertices = [transform(m, v) for v in pos]
        if "indices" in prim:
            size, rows = scene.values(prim["indices"], "SCALAR", (5121, 5123, 5125))
            ids = (row[0] for row in rows)
        else:
            size, ids = n, iter(range(n))
        check(size % 3 == 0 and size // 3 + len(triangles) + omitted <= 200000, "导航三角形数量无效或过多")
        for _ in range(0, size, 3):
            tri = tuple(ref(vertices, next(ids), "顶点") for _ in range(3))
            a, b, c = tri
            u = [b[j]-a[j] for j in range(3)]
            v = [c[j]-a[j] for j in range(3)]
            nx, ny, nz = u[1]*v[2]-u[2]*v[1], u[2]*v[0]-u[0]*v[2], u[0]*v[1]-u[1]*v[0]
            if abs(ny) < 1e-9 or math.degrees(math.atan2(math.hypot(nx, nz), abs(ny))) > slope:
                omitted += 1
                continue
            t = len(triangles)
            triangles.append(tri)
            centers.append(tuple((a[j]+b[j]+c[j])/3 for j in range(3)))
            for p, q in ((a, b), (b, c), (c, a)):
                owners[tuple(sorted((p, q)))].append(t)
    check(triangles, "没有满足坡度要求的可行走面")
    links = [{} for _ in triangles]
    narrow = ambiguous = 0
    for (p, q), faces in owners.items():
        if len(faces) > 2:
            ambiguous += 1
        if len(faces) != 2:
            continue
        if math.hypot(p[0]-q[0], p[2]-q[2]) < width:
            narrow += 1
            continue
        i, j = faces
        links[i][j] = links[j][i] = midpoint(p, q)
    markers = nav["checkpoints"]
    check(2 <= len(markers) <= 128, "请提供 2 至 128 个按顺序到达的检查点")
    goals = []
    for data in markers:
        p = data["xyz"]
        check(len(p) == 3 and all(map(math.isfinite, p)), "检查点坐标无效")
        x, y, z = p
        best = []
        for i, (a, b, c) in enumerate(triangles):
            denominator = (b[2]-c[2])*(a[0]-c[0]) + (c[0]-b[0])*(a[2]-c[2])
            u = ((b[2]-c[2])*(x-c[0])+(c[0]-b[0])*(z-c[2]))/denominator
            v = ((c[2]-a[2])*(x-c[0])+(a[0]-c[0])*(z-c[2]))/denominator
            if min(u, v, 1-u-v) >= -1e-7:
                height = u*a[1] + v*b[1] + (1-u-v)*c[1]
                if abs(height-y) <= 0.25:
                    best.append((abs(height-y), i))
        goals.append({"name": str(data["name"]), "xyz": p, "face": min(best)[1] if best else None})
    segments = []
    for a, b in zip(goals, goals[1:]):
        route, length = [], None
        if a["face"] is not None and b["face"] is not None:
            route, length = search(links, centers, a["face"], b["face"])
        segments.append({"start": a["name"], "end": b["name"], "reachable": bool(route),
                         "viaCentersMeters": round(length, 4) if route else None, "faces": route})
    return {"status": "connected" if all(r["reachable"] for r in segments) else "blocked",
            "walkable": len(centers), "excluded": omitted, "narrowEdges": narrow,
            "nonManifoldEdges": ambiguous, "checkpoints": goals, "segments": segments,
            "triangles": triangles, "neighbors": [sorted(row) for row in links]}


def new_output(path):
    if not path.exists():
        return path
    for i in range(2, 10001):
        name = path.with_name(path.name + "-" + str(i))
        if not name.exists():
            return name
    raise ValueError("结果目录重名过多，请换一个输出目录")


def process(path, parent, progress=lambda msg: None):
    start = time.monotonic()
    path, parent = Path(path).resolve(), Path(parent).resolve()
    progress("读取场景和缓冲区")
    scene = Scene(path)
    progress("重连贴图与材质槽")
    scene.bind()
    progress("检查导航面和关卡路线")
    nav = navigation(scene)
    progress("展开实例并保留父节点变换")
    count = scene.expand()
    out = new_output(parent / (path.stem + ".result"))
    parent.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix=".building-", dir=parent))
    try:
        progress("写入独立 GLB 和检查报告")
        scene.write_glb(work / "scene.glb")
        report = {"input": path.name, "expanded": count, "groups": scene.instance_counts,
                  "nodes": len(scene.nodes), "materials": len(scene.materials), "images": len(scene.images),
                  "repairedImages": scene.repairs, "assignedChannels": scene.links,
                  "unassignedPrimitives": [[i,j] for i,mesh in enumerate(scene.meshes)
                                            for j,p in enumerate(mesh["primitives"]) if "material" not in p],
                  "navigation": {k:v for k,v in nav.items() if k not in ("triangles", "neighbors")},
                  "elapsedSeconds": round(time.monotonic()-start, 3)}
        (work / "report.json").write_text(json_text(report, True), encoding="utf-8")
        if nav["status"] != "not_configured":
            (work / "route.json").write_text(json_text(nav), encoding="utf-8")
        check(not out.exists(), "目标目录刚被占用，请重试")
        work.rename(out)
    finally:
        if work.exists():
            shutil.rmtree(work)
    return out, report


def write_demo(parent, count=96991):
    """A synthetic platform course and a separate instanced marker field."""
    import zlib
    check(1 <= count <= MAX_INSTANCES, "示例实例数应介于 1 和 500,000 之间")
    directory = new_output(Path(parent) / "Lighthouse")
    texture_dir = directory / "textures"
    texture_dir.mkdir(parents=True)
    def png_chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind+data))
    def png(name, colors):
        pixels = b"".join(b"\x00" + b"".join(bytes(colors[(x//8 + y//8) % 2])
                                              for x in range(32)) for y in range(32))
        data = PNG + png_chunk(b"IHDR", struct.pack(">2I5B", 32, 32, 8, 2, 0, 0, 0))
        (texture_dir / name).write_bytes(data + png_chunk(b"IDAT", zlib.compress(pixels)) + png_chunk(b"IEND", b""))
    png("Tile_baseColor.png", [(23, 106, 120), (31, 132, 142)])
    png("Lamp_baseColor.png", [(246, 191, 84), (255, 216, 126)])
    views, accessors, binary = [], [], bytearray()
    def acc(rows, shape, typeid=5126, target=34962):
        rows = list(rows)
        binary.extend(b"\0" * (-len(binary) % 4))
        offset = len(binary)
        fmt = struct.Struct("<" + ("H" if typeid == 5123 else "f") * len(rows[0]))
        for row in rows:
            binary.extend(fmt.pack(*row))
        v = dict(buffer=0, byteOffset=offset, byteLength=len(binary)-offset)
        if target:
            v["target"] = target
        accessors.append(dict(bufferView=len(views), type=shape, componentType=typeid, count=len(rows),
                              min=[min(p[k] for p in rows) for k in range(len(rows[0]))],
                              max=[max(p[k] for p in rows) for k in range(len(rows[0]))]))
        views.append(v)
        return len(accessors)-1
    cells = ("...##.....", ".#....###.", ".###..#...", "...##.###.", "#.....#.#.", "..###.....")
    vertices, uvs, indices = [], [], []
    for z, line in enumerate(cells):
        for x, token in enumerate(line):
            if token != ".":
                continue
            first = len(vertices)
            for dx, dz in ((0, 0), (1, 0), (1, 1), (0, 1)):
                vertices.append((x+dx, 0, z+dz))
                uvs.append((dx, dz))
            indices.extend((first+i,) for i in (0, 2, 1, 0, 3, 2))
    platform = dict(attributes={"POSITION": acc(vertices, "VEC3"), "TEXCOORD_0": acc(uvs, "VEC2")},
                    indices=acc(indices, "SCALAR", 5123, 34963), material=0)
    lamp = dict(attributes={"POSITION": acc([(-.015, 0, 0), (.015, 0, 0), (0, .04, 0)], "VEC3"),
                            "TEXCOORD_0": acc([(0,0), (1,0), (.5,1)], "VEC2")})
    positions = acc(((float(i % 313)/32, 0., float(i//313)/32) for i in range(count)), "VEC3", target=0)
    nodes = [{"name": "Walkable", "mesh": 0}, {"name": "Markers", "mesh": 1, "translation": [0, -1, 0],
             "extensions": {EXT: {"attributes": {"TRANSLATION": positions}}}}]
    data = dict(asset=dict(version="2.0", generator="SceneBatch / Lighthouse"), scene=0,
                scenes=[dict(nodes=[0, 1])], nodes=nodes, extensionsUsed=[EXT], extensionsRequired=[EXT],
                meshes=[dict(name="Deck", primitives=[platform]), dict(name="Lamp", primitives=[lamp])],
                materials=[dict(name="Tile", pbrMetallicRoughness={"baseColorTexture": {"index": 0}})],
                images=[dict(uri="old/Tile_baseColor.png")], textures=[dict(source=0)],
                buffers=[dict(uri="geometry.bin", byteLength=len(binary))], bufferViews=views, accessors=accessors)
    config = dict(materials={"Lamp": {}}, bindings=[dict(mesh=1, primitive=0, material="Lamp")],
                  navigation=dict(node=0, minWidth=.6, maxSlope=35, checkpoints=[
                      dict(name="起点", xyz=[.25, 0, .65]), dict(name="中继站", xyz=[4.35, 0, 2.8]),
                      dict(name="信标", xyz=[8.4, 0, 5.65]), dict(name="灯塔", xyz=[9.6, 0, .3])]))
    (directory / "geometry.bin").write_bytes(binary)
    (directory / "Lighthouse.scene.json").write_text(json_text(config, True), encoding="utf-8")
    path = directory / "Lighthouse.gltf"
    path.write_text(json_text(data, True), encoding="utf-8")
    return path


class Patrol:
    def __init__(self, data):
        check(data.get("status") == "connected", "路线尚未连通，请先查看报告")
        self.nav = data
        self.goals = data["checkpoints"]
        self.links = data["neighbors"]
        self.steps = 0
        self.index = 0
        self.face = self.goals[0]["face"]
        self.best = sum(len(s["faces"])-1 for s in data["segments"])
        self.centers = [tuple(sum(v[i] for v in t) / 3 for i in range(3)) for t in data["triangles"]]
        self.advance()

    def advance(self):
        while self.index < len(self.goals) and self.face == self.goals[self.index]["face"]:
            self.index += 1

    @property
    def won(self):
        return self.index == len(self.goals)

    def move(self, target):
        if self.won or target not in self.links[self.face]:
            return False
        self.steps += 1
        self.face = target
        self.advance()
        return True

    def hint(self):
        if self.won:
            return None
        end = self.goals[self.index]["face"]
        seen = {self.face}
        queue = [(i, i) for i in self.links[self.face]]
        for i, first in queue:
            if i in seen:
                continue
            seen.add(i)
            if i == end:
                return first
            queue.extend((j, first) for j in self.links[i] if j not in seen)
        return None


def play(data, parent=None):
    import tkinter as tk
    state = Patrol(data)
    check(len(state.links) <= 16000, "导航面超过 16,000 个。请查看报告或拆成较小的试玩关卡。")
    window = tk.Toplevel(parent) if parent is not None else tk.Tk()
    window.title("SceneBatch   /   信标巡检")
    window.configure(bg="#081828")
    window.geometry("870x660")
    window.minsize(650, 510)
    font = "Microsoft YaHei UI"
    top = tk.Frame(window, bg="#081828")
    top.pack(fill="x", padx=24, pady=(20, 0))
    tk.Label(top, text="信标巡检", bg="#081828", fg="#ecf5fc", font=(font, 18, "bold")).pack(side="left")
    status = tk.Label(top, bg="#081828", fg="#73e8cd", font=(font, 11))
    status.pack(side="right")
    canvas = tk.Canvas(window, bg="#081828", highlightthickness=0)
    canvas.pack(fill="both", expand=True, padx=14)
    foot = tk.Frame(window, bg="#081828")
    foot.pack(fill="x", padx=24, pady=(4, 20))
    tk.Label(foot, text="点击相邻的浅色三角面，按顺序抵达金色信标。", bg="#081828",
             fg="#b6c9db", font=(font, 10)).pack(side="left")
    hot = None
    def restart():
        nonlocal state, hot
        state = Patrol(data)
        hot = None
        draw()
    def hint():
        nonlocal hot
        hot = state.hint()
        draw()
    for label, fn in (("重新开始", restart), ("提示下一步", hint)):
        tk.Button(foot, text=label, command=fn, relief="flat", bg="#173852", fg="white",
                  activebackground="#235370", activeforeground="white", padx=12, pady=6,
                  font=(font, 10), cursor="hand2").pack(side="right", padx=(8,0))
    tri = data["triangles"]
    xmin, xmax = min(v[0] for t in tri for v in t), max(v[0] for t in tri for v in t)
    zmin, zmax = min(v[2] for t in tri for v in t), max(v[2] for t in tri for v in t)
    def draw(event=None):
        canvas.delete("all")
        width, height = canvas.winfo_width(), canvas.winfo_height()
        factor = min((width-70)/max(1e-8, xmax-xmin), (height-70)/max(1e-8, zmax-zmin))
        if factor <= 0:
            return
        def project(v):
            return (width/2+(v[0]-(xmin+xmax)/2)*factor, height/2+(v[2]-(zmin+zmax)/2)*factor)
        near = set(state.links[state.face])
        for i, t in enumerate(tri):
            fill = "#1d4057" if i not in near else "#237e87"
            if i == state.face:
                fill = "#208871"
            if i == hot:
                fill = "#d69e45"
            canvas.create_polygon([p for v in t for p in project(v)], fill=fill, outline="#0d2638",
                                  width=1.5, tags=("tile", "t"+str(i)))
        for n, goal in enumerate(state.goals):
            x, y = project(goal["xyz"])
            color = "#ffd677" if n == state.index else ("#4fcbb7" if n < state.index else "#90a7be")
            canvas.create_oval(x-11, y-11, x+11, y+11, outline=color, fill="#0c2032", width=2, state="disabled")
            canvas.create_text(x, y, text=str(n), fill=color, font=(font, 9, "bold"), state="disabled")
        x, y = project(state.centers[state.face])
        canvas.create_oval(x-8, y-8, x+8, y+8, fill="#f7fffe", outline="#53f4c3", width=3, state="disabled")
        if state.won:
            status.config(text=f"巡检完成   ·   共 {state.steps} 步   ·   参考路线 {state.best} 步")
        else:
            status.config(text=f"目标 {state.index}    {state.goals[state.index]['name']}     /     {state.steps} 步")
    def click(event):
        nonlocal hot
        for shape in reversed(canvas.find_overlapping(event.x, event.y, event.x, event.y)):
            tags = canvas.gettags(shape)
            if "tile" in tags and state.move(int(tags[1][1:])):
                hot = None
                draw()
                break
    canvas.bind("<Configure>", draw)
    canvas.bind("<Button-1>", click)
    window.bind("<Escape>", lambda _e: window.destroy())
    if parent is None:
        window.mainloop()
    return window


def collect(inputs):
    found = {}
    for given in inputs:
        path = Path(given).resolve()
        if path.is_dir():
            for p in sorted(path.iterdir()):
                if p.is_file() and p.suffix.lower() in (".glb", ".gltf"):
                    found[p.resolve()] = None
        else:
            found[path] = None
    check(found, "所选目录没有 .glb 或 .gltf 文件。")
    return list(found)


def batch(inputs, parent, progress=lambda msg: None):
    paths = collect(inputs)
    rows = []
    for i, path in enumerate(paths, 1):
        def log(msg):
            progress(f"[{i}/{len(paths)}]  {path.name}   {msg}")
        try:
            folder, rep = process(path, parent, log)
            nav = rep["navigation"]["status"]
            rows.append(dict(source=str(path), output=str(folder),
                             instances=rep["expanded"], repairs=len(rep["repairedImages"]),
                             bindings=len(rep["assignedChannels"]), navigation=nav,
                             missing=len(rep["unassignedPrimitives"]), error=""))
            log(f"已展开 {rep['expanded']:,} 个实例")
        except Exception as exc:
            rows.append(dict(source=str(path), output="", instances=0, repairs=0, bindings=0,
                             navigation="failed", missing=0, error=str(exc) or type(exc).__name__))
            log("失败  " + rows[-1]["error"])
    parent = Path(parent).resolve()
    parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8-sig", newline="", delete=False,
                                     prefix="summary-", suffix=".csv", dir=parent) as f:
        table = csv.DictWriter(f, fieldnames=list(rows[0]))
        table.writeheader()
        for row in rows:
            table.writerow({k: "'" + v if isinstance(v, str) and v.lstrip().startswith(("=", "+", "-", "@"))
                            else v for k, v in row.items()})
        summary = Path(f.name)
    return rows, summary


def status_code(rows):
    if any(row["error"] for row in rows):
        return 1
    return 2 if any(row["navigation"] == "blocked" for row in rows) else 0


def gui():
    import queue
    import threading
    import tkinter as tk
    from tkinter import filedialog, messagebox, ttk

    root = tk.Tk()
    root.title("SceneBatch   ·   场景批处理")
    root.geometry("930x650")
    root.minsize(800, 570)
    root.configure(bg="#0c1928")
    font = "Microsoft YaHei UI"
    style = ttk.Style(root)
    style.theme_use("clam")
    style.configure("Batch.Treeview", background="#122539", fieldbackground="#122539", foreground="#d8e5ed",
                    rowheight=34, font=(font, 10), borderwidth=0, lightcolor="#122539", darkcolor="#122539")
    style.configure("Batch.Treeview.Heading", background="#193249", foreground="#bcd7e6",
                    font=(font, 10, "bold"), relief="flat", padding=7)
    style.map("Batch.Treeview", background=[("selected", "#1b5961")], foreground=[("selected", "#ffffff")])
    style.map("Batch.Treeview.Heading", background=[("active", "#29475e")])
    style.configure("Run.Horizontal.TProgressbar", troughcolor="#193249", background="#59debd",
                    borderwidth=0, lightcolor="#59debd", darkcolor="#59debd")
    body = tk.Frame(root, bg="#0c1928")
    body.pack(fill="both", expand=True, padx=28, pady=23)
    def bar(parent=body):
        f = tk.Frame(parent, bg="#0c1928")
        f.pack(fill="x")
        return f
    def label(where, value, size=10, color="#adc5da", bold=False):
        return tk.Label(where, text=value, fg=color, bg="#0c1928",
                        font=(font, size, "bold" if bold else "normal"), anchor="w")
    def button(where, title, run, strong=False):
        return tk.Button(where, text=title, command=run, font=(font, 10, "bold"), cursor="hand2",
                         relief="flat", bd=0, padx=14, pady=8, fg="#08271e" if strong else "#d7e7f5",
                         bg="#65e3be" if strong else "#1a354e", activebackground="#4fcda9" if strong else "#28506a",
                         activeforeground="#0c1928" if strong else "white", disabledforeground="#7291a2")
    head = bar()
    label(head, "SceneBatch", 22, "#f0f7fb", True).pack(side="left")
    label(head, "glTF   /   GLB      •      离线处理", 10, "#65e3be").pack(side="right", pady=8)
    label(body, "修复贴图引用、绑定材质、展开 GPU 实例，按场景配置检查导航路线。", 11).pack(fill="x", pady=(2, 19))
    selected, finished = [], {}
    active = False
    messages = queue.Queue()
    destination = tk.StringVar(value=str(Path.home() / "SceneBatch-Results"))
    menu = bar()
    def refresh():
        listing.delete(*listing.get_children())
        finished.clear()
        for i, path in enumerate(selected):
            listing.insert("", "end", iid=str(i), values=(path.name, "等待", "—", "—", "—", "—"))
        note.config(text=f"已选择 {len(selected)} 个场景。双击处理结果可查看详情。" if selected else "选择场景，或运行内置的 96,991 实例示例。")
        route_btn.config(state="disabled")
        go.config(state="normal" if selected else "disabled")
    def choose(directory=False):
        if directory:
            folder = filedialog.askdirectory(title="选择场景文件夹")
            choice = [folder] if folder else []
        else:
            choice = filedialog.askopenfilenames(title="选择明文场景", filetypes=[("glTF 2.0", "*.gltf *.glb")])
        if choice:
            try:
                paths = collect(choice)
                selected[:] = paths
                refresh()
            except Exception as exc:
                messagebox.showerror("无法选择场景", str(exc), parent=root)
    def change_out():
        choice = filedialog.askdirectory(title="选择输出文件夹")
        if choice:
            destination.set(choice)
    pick = button(menu, "选择文件", lambda: choose())
    pick.pack(side="left", padx=(0,8))
    pickdir = button(menu, "选择文件夹", lambda: choose(True))
    pickdir.pack(side="left", padx=(0,8))
    demo_button = button(menu, "运行 96,991 实例示例", lambda: start(True))
    demo_button.pack(side="right")
    table = tk.Frame(body, bg="#122539")
    table.pack(fill="both", expand=True, pady=(14, 12))
    cols = ("name", "state", "count", "repair", "bind", "nav")
    listing = ttk.Treeview(table, columns=cols, show="headings", style="Batch.Treeview", selectmode="browse")
    for col, title, width in zip(cols, ("场景", "处理结果", "展开实例", "图片修复", "通道绑定", "路线"), (220, 95, 105, 85, 85, 110)):
        listing.heading(col, text=title)
        listing.column(col, width=width, minwidth=65, stretch=(col == "name"), anchor="w" if col == "name" else "center")
    scroll = ttk.Scrollbar(table, command=listing.yview)
    listing.configure(yscrollcommand=scroll.set)
    scroll.pack(side="right", fill="y")
    listing.pack(fill="both", expand=True)
    listing.tag_configure("bad", foreground="#ffbe97")
    listing.tag_configure("ok", foreground="#78e6c8")
    line = bar()
    label(line, "输出到").pack(side="left", padx=(0, 12))
    change = button(line, "更改目录", change_out)
    change.pack(side="right", padx=(8, 0))
    field = tk.Entry(line, textvariable=destination, font=(font, 10), bg="#162b3e", fg="white",
                     insertbackground="white", relief="flat", highlightthickness=0)
    field.pack(side="left", fill="x", expand=True, ipady=8)
    progress = ttk.Progressbar(body, mode="indeterminate", style="Run.Horizontal.TProgressbar")
    progress.pack(fill="x", pady=(14, 8))
    note = label(body, "")
    note.pack(fill="x", pady=(0, 12))
    buttons = bar()
    def open_results():
        path = Path(destination.get()).expanduser()
        if path.is_dir():
            os.startfile(str(path.resolve()))
        else:
            messagebox.showinfo("结果目录", "完成处理后会自动创建目录。", parent=root)
    def show_details(_=None):
        row = finished.get(listing.focus())
        if row:
            if row["error"]:
                messagebox.showerror("场景处理失败", row["error"], parent=root)
            else:
                os.startfile(row["output"])
    def selected_route(_=None):
        row = finished.get(listing.focus(), {})
        ready = not active and row.get("navigation") == "connected"
        route_btn.config(state="normal" if ready else "disabled")
    def start_game():
        row = finished.get(listing.focus())
        if row and row.get("navigation") == "connected":
            try:
                play(read_json(Path(row["output"]) / "route.json"), root)
            except Exception as exc:
                messagebox.showerror("无法试玩", str(exc), parent=root)
    button(buttons, "打开输出目录", open_results).pack(side="left")
    route_btn = button(buttons, "试玩巡检路线", start_game)
    route_btn.pack(side="left", padx=9)
    go = button(buttons, "开始批处理", lambda: start(False), True)
    go.pack(side="right")
    def set_working(flag):
        nonlocal active
        active = flag
        for control in (go, pick, pickdir, demo_button, field, change):
            control.configure(state="disabled" if flag else "normal")
        go.config(state="normal" if selected and not flag else "disabled")
        if flag:
            progress.start(13)
        else:
            progress.stop()
        selected_route()
    def start(demo):
        if active:
            return
        if not destination.get().strip():
            messagebox.showinfo("输出目录", "请选择输出目录。", parent=root)
            return
        target = Path(destination.get()).expanduser().resolve()
        inputs = list(selected)
        if demo:
            selected.clear()
        refresh()
        set_working(True)
        def work():
            try:
                if demo:
                    inputs[:] = [write_demo(target)]
                rows, summary = batch(inputs, target, lambda msg: messages.put(("step", msg)))
                messages.put(("done", (inputs, rows, summary)))
            except Exception as exc:
                messages.put(("error", str(exc)))
        threading.Thread(target=work, daemon=True).start()
    def poll():
        while not messages.empty():
            event, value = messages.get()
            if event == "step":
                note.config(text=value)
            elif event == "error":
                set_working(False)
                note.config(text="处理未完成，原文件已保留。")
                messagebox.showerror("处理失败", value, parent=root)
            else:
                inputs, rows, summary = value
                selected[:] = inputs
                listing.delete(*listing.get_children())
                finished.clear()
                mapping = {"connected": "已连通", "blocked": "有断路", "not_configured": "未配置", "failed": "—"}
                for i, row in enumerate(rows):
                    key = str(i)
                    finished[key] = row
                    flag = row["error"] or row["navigation"] == "blocked" or row["missing"]
                    title = "失败" if row["error"] else ("需核对" if flag else "已完成")
                    listing.insert("", "end", iid=key, tags=("bad" if flag else "ok",),
                                   values=(Path(row["source"]).name, title, f"{row['instances']:,}",
                                           row["repairs"], row["bindings"], mapping[row["navigation"]]))
                current = next((k for k,r in finished.items() if r["navigation"] == "connected"), "0")
                listing.focus(current)
                listing.selection_set(current)
                set_working(False)
                note.config(text=f"成功 {sum(not r['error'] for r in rows)}/{len(rows)}   ·   汇总 {summary.name}   ·   双击一行查看详情")
        root.after(100, poll)
    def close():
        if active:
            messagebox.showinfo("正在处理", "请等当前任务写完结果后再关闭。", parent=root)
        else:
            root.destroy()
    root.protocol("WM_DELETE_WINDOW", close)
    listing.bind("<Double-Button-1>", show_details)
    listing.bind("<<TreeviewSelect>>", selected_route)
    refresh()
    poll()
    root.mainloop()


def main(argv=None):
    args = list(sys.argv[1:] if argv is None else argv)
    if not args:
        gui()
        return 0
    parser = argparse.ArgumentParser(description="SceneBatch  /  glTF 2.0 场景批处理")
    parser.add_argument("inputs", nargs="*", type=Path, help="场景或文件夹，可指定多个")
    parser.add_argument("-o", "--out", type=Path, default=Path.cwd() / "SceneBatch-Results")
    parser.add_argument("--demo", action="store_true", help="生成并处理原创巡检场景")
    parser.add_argument("--count", type=int, default=96991, help="示例实例数")
    parser.add_argument("--play", type=Path, help="打开已生成的 route.json")
    args = parser.parse_args(args)
    if args.play:
        play(read_json(args.play))
        return 0
    if args.demo:
        args.inputs.append(write_demo(args.out, args.count))
    check(args.inputs, "请选择文件或使用 --demo")
    log = (lambda msg: print(msg, flush=True)) if sys.stdout is not None else (lambda msg: None)
    rows, summary = batch(args.inputs, args.out, log)
    log(str(summary))
    return status_code(rows)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as problem:
        if sys.stderr is not None:
            print("SceneBatch:", problem, file=sys.stderr)
        else:
            from tkinter import messagebox
            messagebox.showerror("SceneBatch", str(problem))
        sys.exit(1)
