"""Regression coverage for navigation bounds, without a UE installation or game data."""
import json
import math
import os
from pathlib import Path
import runpy
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

from nav_bounds import MAX_EXTENT, check_rebuild, plan_bounds, safe_extent


HERE = Path(__file__).resolve().parent


def mesh(x, y=0, z=0):
    return dict(kind="static_mesh", mesh="/Engine/BasicShapes/Cube",
                loc=[x, y, z], rot=[0, 0, 0])


class Geometry(unittest.TestCase):
    def test_ordinary_bounds_unchanged(self):
        result = plan_bounds([(-2000, 20, -30), (4000, 120, 70)])
        self.assertEqual(result["nav_center"], [1000, 70, 20])
        self.assertEqual(result["nav_target_extent"], [4200, 1250, 1250])
        self.assertEqual(result["nav_outliers"], 0)

    def test_oversize_with_sky_and_distant_backdrop(self):
        local = [(x, 3000, 1000) for x in (-400, 400, 800)]
        far = [(0, 0, 500000), (900000, -800000, 0)]
        result = plan_bounds(far + local)
        self.assertEqual(result["nav_target_extent"], [1800, 1200, 1200])
        self.assertEqual(result["nav_outliers"], 2)
        self.assertEqual(result, plan_bounds(reversed(local + far)))

    def test_starts_prefer_playable_area_even_when_distant_scenery_dominates(self):
        positions = [(700000, 800000, 10)] * 12 + [(50, -50, 0), (500, 100, 0)]
        result = plan_bounds(positions, [(-100, 0, 0)])
        self.assertEqual(result["nav_source"], "starts")
        self.assertEqual(result["nav_center"], [200, 25, 0])
        self.assertEqual(result["nav_outliers"], 12)

    def test_ambiguous_and_invalid_geometry(self):
        for points in ([], [None, [1], [math.nan, 0, 0], [0, math.inf, 0]],
                       [(-700000, 0, 0), (700000, 0, 0)], [(1048000, 0, 0)]):
            with self.subTest(points=points):
                self.assertIn("nav_skip", plan_bounds(points))

    def test_exact_limit_and_disjoint_vertical_levels(self):
        corner = [limit - 1200 for limit in MAX_EXTENT]
        self.assertEqual(plan_bounds([corner, [-x for x in corner]])["nav_target_extent"],
                         list(MAX_EXTENT))
        self.assertIn("nav_skip", plan_bounds([[0, 0, 0], [0, 0, 50000]]))

    def test_bad_legacy_records(self):
        job = dict(map="Test", asset="/Game/Test")
        record = dict(job, ok=True, saved=True, nav_bounds_spawned=1, nav_target_extent=[2000] * 3)
        self.assertIsNone(check_rebuild(record, job, True))
        for changes in (dict(asset="/Game/Other"), dict(nav_target_extent=[math.nan] * 3),
                        dict(nav_actual_extent=[1, 2, 50000]), dict(saved=False),
                        dict(nav_bounds_spawned=2), dict(nav_spawn_fail=1)):
            with self.subTest(changes=changes):
                self.assertTrue(check_rebuild(dict(record, **changes), job, True))


class EditorPasses(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="Nav bounds ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.api = Mock()
        self.level = self.api.EditorLevelLibrary
        self.system = self.api.SystemLibrary
        self.level.get_editor_world.return_value.get_path_name.return_value = "/Game/Test"
        self.level.get_all_level_actors.return_value = []
        self.api.Vector.side_effect = SimpleNamespace
        self.api.Rotator.side_effect = SimpleNamespace
        self.volume = Mock()
        self.volume.get_actor_bounds.return_value = (None, SimpleNamespace(x=100, y=100, z=100))
        self.level.spawn_actor_from_class.side_effect = self.spawn
        self.old = self.export("Test/Huge", [mesh(0), mesh(100), mesh(900000, 800000)])
        self.normal = self.export("Test/Small", [mesh(0), mesh(100)])

    def spawn(self, cls, *args):
        return self.volume if cls is self.api.NavMeshBoundsVolume else Mock()

    def export(self, name, items):
        path = self.root / (name.replace("/", "__") + ".json")
        path.write_text(json.dumps(dict(map=name, items=items)), encoding="utf-8")
        return dict(map=name, asset="/Game/" + name, json=str(path))

    def execute(self, script, jobs, **settings):
        result_dir = self.root / script
        cfg = dict(jobs=jobs, results_dir=str(result_dir), wait_seconds=0, **settings)
        config = self.root / "config.json"
        config.write_text(json.dumps(cfg), encoding="utf-8")
        variables = {"DSH_LEVELS_REBUILD_CONFIG": str(config),
                     "DSH_LEVELS_NAV_CONFIG": "", "DSH_LEVELS_ENT_CONFIG": ""}
        with patch.dict(sys.modules, unreal=self.api), patch.dict(os.environ, variables), patch.object(sys, "path", sys.path[:]):
            namespace = runpy.run_path(str(HERE / (script + ".py")))
            if script == "build_nav_in_ue":
                for _ in range(3 * len(jobs) + 2):
                    if namespace["state"]["phase"] == "done":
                        break
                    namespace["tick"]()
                self.assertEqual(namespace["state"]["phase"], "done")
        paths = [result_dir / (j["map"].replace("/", "__") + ".json") for j in jobs]
        return [json.loads(p.read_text(encoding="utf-8")) for p in paths]

    def test_legacy_load_skips_before_auto_build_and_advances(self):
        for script in ("build_nav_in_ue", "add_entities_in_ue"):
            with self.subTest(script=script):
                self.level.reset_mock()
                blocked, good = self.execute(script, [self.old, self.normal])
                self.assertIn("oversized", blocked["nav_skip"])
                self.assertFalse(blocked["saved"])
                self.level.load_level.assert_called_once_with(self.normal["asset"])
                self.assertTrue(good["saved"])
                self.level.save_current_level.assert_called_once()

    def test_safe_rebuild_supersedes_unsafe_legacy_export(self):
        stats, = self.execute("rebuild_in_ue", [self.old])
        self.assertTrue(stats["ok"], stats)
        self.assertEqual(stats["nav_outliers"], 1)
        self.assertEqual(stats["nav_target_extent"], [1250, 1200, 1200])
        scale = self.volume.set_actor_scale3d.call_args[0][0]
        self.assertEqual((scale.x, scale.y, scale.z), (12.5, 12, 12))
        self.assertTrue(safe_extent(stats["nav_actual_extent"]))
        short_job = {k: self.old[k] for k in ("map", "asset")}
        result, = self.execute("build_nav_in_ue", [short_job],
                               rebuild_results_dir=str(self.root / "rebuild_in_ue"))
        self.assertTrue(result["load_ok"], result)
        self.assertTrue(result["cmd_ok"])
        self.level.load_level.assert_called_once_with(self.old["asset"])

    def test_ambiguous_map_saved_without_requesting_navigation(self):
        job = self.export("Sky", [mesh(-800000), mesh(800000)])
        stats, = self.execute("rebuild_in_ue", [job])
        self.assertTrue(stats["saved"])
        self.assertIn("nav_skip", stats)
        self.assertEqual(stats["nav_bounds_spawned"], 0)
        self.system.execute_console_command.assert_not_called()
        blocked, = self.execute("build_nav_in_ue", [job], rebuild_results_dir=str(self.root / "rebuild_in_ue"))
        self.assertIn("no navigation volume", blocked["nav_skip"])
        self.level.load_level.assert_not_called()

    def test_generated_extent_must_pass_before_console_command(self):
        self.volume.get_actor_bounds.side_effect = [
            (None, SimpleNamespace(x=100, y=100, z=100)),
            (None, SimpleNamespace(x=900000, y=100, z=100)),
        ]
        self.level.destroy_actor.return_value = False
        stats, = self.execute("rebuild_in_ue", [self.normal])
        self.assertFalse(stats["ok"])
        self.assertEqual(stats["nav_spawn_fail"], 1)
        self.level.destroy_actor.assert_called_once_with(self.volume)
        self.system.execute_console_command.assert_not_called()
        self.level.save_current_level.assert_not_called()

    def test_mesh_budget_ignores_unspawned_positions(self):
        job = self.export("Budget", [mesh(10), mesh(900000)])
        stats, = self.execute("rebuild_in_ue", [job], max_items=1)
        self.assertEqual(stats["nav_center"], [10, 0, 0])
        self.assertEqual(stats["sm_skipped_budget"], 1)

    def test_missing_input_does_not_load_or_wait(self):
        result, = self.execute("build_nav_in_ue", [dict(map="Unknown", asset="/Game/Unknown")])
        self.assertIn("rebuild_results_dir", result["nav_skip"])
        self.level.load_level.assert_not_called()
        self.system.quit_editor.assert_called_once()

    def test_reused_rebuild_config_keeps_the_original_results(self):
        jobs = [self.old, self.normal]
        first, second = self.execute("rebuild_in_ue", jobs, nav=True, max_items=0)
        self.assertTrue(first["ok"] and second["ok"])
        directory = self.root / "rebuild_in_ue"
        before = {p.name: p.read_bytes() for p in directory.glob("*.json")}
        self.assertEqual(len(before), 2)
        for script, subdir in (("build_nav_in_ue", "nav"), ("add_entities_in_ue", "entities")):
            self.level.reset_mock()
            with patch.dict(sys.modules, unreal=self.api), patch.dict(os.environ, {
                "DSH_LEVELS_REBUILD_CONFIG": str(self.root / "config.json"),
                "DSH_LEVELS_NAV_CONFIG": "", "DSH_LEVELS_ENT_CONFIG": "",
            }), patch.object(sys, "path", sys.path[:]):
                namespace = runpy.run_path(str(HERE / (script + ".py")))
                if script == "build_nav_in_ue":
                    for _ in range(6):
                        namespace["tick"]()
            self.assertEqual(self.level.load_level.call_count, 2)
            self.assertEqual(len(list((directory / subdir).glob("*.json"))), 2)
            self.assertEqual(before, {p.name: p.read_bytes() for p in directory.glob("*.json")})

    def test_old_ok_does_not_authorize_oversized_bounds(self):
        directory = self.root / "rebuild_in_ue"
        directory.mkdir()
        record = dict(self.old, ok=True, saved=True, nav_bounds_spawned=1, nav_target_extent=[900000] * 3)
        output = directory / "Test__Huge.json"
        output.write_text(json.dumps(record), encoding="utf-8")
        self.execute("rebuild_in_ue", [self.old])
        self.level.new_level.assert_not_called()
        self.assertIn("unsafe existing map", (directory / "rebuild.log").read_text(encoding="utf-8"))
        for script in ("build_nav_in_ue", "add_entities_in_ue"):
            blocked, = self.execute(script, [self.old], rebuild_results_dir=str(directory))
            self.assertIn("oversized", blocked["nav_skip"])
            self.assertFalse(blocked["saved"])
        self.level.load_level.assert_not_called()
        self.assertEqual(json.loads(output.read_text(encoding="utf-8")), record)

    def test_load_failure_does_not_save_previous_world(self):
        self.level.load_level.side_effect = [False, True]
        failed, good = self.execute("build_nav_in_ue", [self.old, self.normal],
                                    rebuild_results_dir=self._records_for_two_maps())
        self.assertFalse(failed["saved"])
        self.assertFalse(failed["recast_found"])
        self.assertTrue(good["saved"])
        self.level.save_current_level.assert_called_once()

    def _records_for_two_maps(self):
        self.execute("rebuild_in_ue", [self.old, self.normal])
        self.level.reset_mock()
        return str(self.root / "rebuild_in_ue")

    def test_zero_size_brush_is_not_scaled(self):
        self.volume.get_actor_bounds.return_value = (None, SimpleNamespace(x=0, y=100, z=100))
        result, = self.execute("rebuild_in_ue", [self.normal])
        self.assertFalse(result["ok"])
        self.assertEqual(result["nav_spawn_fail"], 1)
        self.volume.set_actor_scale3d.assert_not_called()
        self.level.destroy_actor.assert_called_once_with(self.volume)
        self.system.execute_console_command.assert_not_called()


if __name__ == "__main__":
    unittest.main()
