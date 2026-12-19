"""Bound UE4 editor navigation work before a volume is spawned or a map is loaded.

Pure Python so the planner and the legacy-map checks also run outside the editor.
All dimensions are in centimetres. Extents are half sizes.
"""
import json
import math
import os
from statistics import median


PADDING = 1200.0
MAX_EXTENT = (30000.0, 30000.0, 12000.0)
WORLD_LIMIT = 1048576.0  # UE4 HALF_WORLD_MAX
START_TYPES = ("PlayerStart", "PBTeamStart", "PBTeamStartZone")


def vector(value):
    if not isinstance(value, (tuple, list)) or len(value) != 3:
        return None
    try:
        xyz = tuple(float(x) for x in value)
    except (TypeError, ValueError, OverflowError):
        return None
    if not all(math.isfinite(x) and abs(x) <= 3.4e38 for x in xyz):
        return None
    return xyz


def safe_extent(value):
    extent = vector(value)
    return extent is not None and all(0 < x <= limit for x, limit in zip(extent, MAX_EXTENT))


def _box(points):
    low = [min(p[k] for p in points) for k in range(3)]
    high = [max(p[k] for p in points) for k in range(3)]
    center = [(a + b) * 0.5 for a, b in zip(low, high)]
    extent = [(b - a) * 0.5 + PADDING for a, b in zip(low, high)]
    return center, extent


def _inside_world(center, extent):
    return all(abs(c) + e < WORLD_LIMIT for c, e in zip(center, extent))


def _median(points):
    return tuple(median(p[k] for p in points) for k in range(3))


def _near(points, center):
    return [p for p in points if all(abs(x - c) <= limit - PADDING
                                     for x, c, limit in zip(p, center, MAX_EXTENT))]


def plan_bounds(meshes, starts=()):
    """Preserve ordinary maps. For oversized maps retain only a supported local cluster."""
    points = [p for p in map(vector, meshes) if p is not None and max(map(abs, p)) < WORLD_LIMIT]
    if not points:
        return {"nav_skip": "no valid mesh positions"}
    center, extent = _box(points)
    source = "all"
    kept = points
    if not safe_extent(extent) or not _inside_world(center, extent):
        anchors = [p for p in map(vector, starts) if p is not None and max(map(abs, p)) < WORLD_LIMIT]
        kept = []
        if anchors:
            origin = _median(anchors)
            kept = _near(points, origin)
            if kept:
                source = "starts"
                center, extent = _box(kept + _near(anchors, origin))
        if not kept:
            source = "median"
            kept = _near(points, _median(points))
            if len(kept) <= len(points) // 2:
                return {"nav_skip": "no dominant playable cluster"}
            center, extent = _box(kept)
    if not safe_extent(extent) or not _inside_world(center, extent):
        return {"nav_skip": "outside navigation limits"}
    return {"nav_center": center, "nav_target_extent": extent, "nav_source": source,
            "nav_points_used": len(kept), "nav_outliers": len(points) - len(kept)}


def result_path(directory, job):
    return os.path.join(directory, job["map"].replace("/", "__") + ".json")


def check_rebuild(record, job, need_nav):
    """Check the *persisted* bounds, never the bounds a new rebuild would choose."""
    if record.get("map") != job["map"] or record.get("asset") != job["asset"]:
        return "rebuild result is for a different map or asset"
    if not record.get("ok") or not record.get("saved") or record.get("nav_spawn_fail"):
        return "rebuild did not save a verified map"
    if record.get("nav_bounds_spawned") == 0:
        return "no navigation volume" if need_nav else None
    if record.get("nav_bounds_spawned") != 1 or not safe_extent(record.get("nav_target_extent")):
        return "missing or oversized saved navigation bounds"
    if "nav_actual_extent" in record and not safe_extent(record["nav_actual_extent"]):
        return "unsafe measured navigation bounds"
    if "nav_center" in record:
        center = vector(record["nav_center"])
        extent = vector(record.get("nav_actual_extent", record["nav_target_extent"]))
        if not center or not _inside_world(center, extent):
            return "navigation volume outside world limits"
    return None


def prepare_pass(cfg, name):
    """A reused rebuild config must not overwrite the evidence used by later loads."""
    if "rebuild_results_dir" not in cfg and "nav" in cfg and "max_items" in cfg:
        cfg["rebuild_results_dir"] = cfg["results_dir"]
    directory = cfg.get("rebuild_results_dir")
    if directory and os.path.normcase(os.path.realpath(directory)) == os.path.normcase(os.path.realpath(cfg["results_dir"])):
        cfg["results_dir"] = os.path.join(directory, name)
        cfg["log"] = os.path.join(cfg["results_dir"], name + ".log")


def load_block_reason(cfg, job, need_nav, export=None):
    """Loading alone can trigger a synchronous build. Reject unknown bounds before load_level."""
    directory = cfg.get("rebuild_results_dir")
    try:
        if export is not None and export.get("map") != job["map"]:
            return "export is for a different map"
        if directory:
            with open(result_path(directory, job), encoding="utf-8-sig") as f:
                return check_rebuild(json.load(f), job, need_nav)
        if export is None and not job.get("json"):
            return "supply rebuild_results_dir or the original job json to verify bounds"
        # Legacy rebuilds used every mesh position, even those skipped by max_items.
        if export is None:
            with open(job["json"], encoding="utf-8-sig") as f:
                export = json.load(f)
        if export.get("map") != job["map"]:
            return "export is for a different map"
        points = [vector(it.get("loc")) for it in export["items"]
                  if it.get("kind") == "static_mesh" and it.get("mesh")]
        if not points:
            return "no mesh positions" if need_nav else None
        if None in points:
            return "invalid legacy mesh position"
        center, extent = _box(points)
        if not safe_extent(extent) or not _inside_world(center, extent):
            return "oversized legacy bounds; rebuild and supply rebuild_results_dir"
    except (OSError, ValueError, KeyError, TypeError, AttributeError) as exc:
        return "cannot verify navigation bounds: %s" % exc
    return None
