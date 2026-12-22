"""Coverage and report regression tests with temporary records, no editor or game data."""
from contextlib import redirect_stdout
import csv
from io import StringIO
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

import make_coverage
import make_report_appendix


class CoverageTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="coverage test ")
        self.addCleanup(temp.cleanup)
        self.wd = Path(temp.name).resolve()
        self.proj = self.wd / "Demo Project"
        self.maps = self.proj / "Content/Maps/LevelsRebuilt"
        self.maps.mkdir(parents=True)
        (self.wd / "rebuild").mkdir()
        (self.wd / "export").mkdir()
        self.index = self.wd / "export_index.tsv"
        self.index.write_text("map\tcategory\tparse_ok\tlights\n", encoding="utf-8")
        self.report = self.wd / "report.md"
        self.report.write_text("## 6. summary\n## 7. notes\n## 附录 A\n", encoding="utf-8")
        self.enterContext(redirect_stdout(StringIO()))
        self.enterContext(patch.dict(os.environ, {"PB_UE_PROJECT": str(self.proj), "UE_PROJECT": ""}))

    def add_map(self, name, *, data=b"sample", exported=True, **fields):
        with self.index.open("a", encoding="utf-8") as f:
            f.write(f"{name}\tdemo\t1\t0\n")
        path = self.maps / (name + ".umap")
        if data is not None:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        key = name.replace("/", "__") + ".json"
        if exported:
            (self.wd / "export" / key).write_text(json.dumps({"map": name, "items": []}), encoding="utf-8")
        record = dict(map=name, ok=True, saved=True, sm_total_spawned=0, light_spawned=0, mat_set_fail=0)
        record.update(fields)
        (self.wd / "rebuild" / key).write_text(json.dumps(record), encoding="utf-8")

    def coverage(self, *flags):
        with patch.object(sys, "argv", ["coverage", "--work-dir", str(self.wd), *flags]):
            make_coverage.main()
        with (self.wd / "coverage.tsv").open(encoding="utf-8", newline="") as f:
            return {r["map"]: r for r in csv.DictReader(f, delimiter="\t")}

    def appendix(self):
        with patch.object(sys, "argv", ["appendix", "--work-dir", str(self.wd), "--report", str(self.report)]):
            make_report_appendix.main()
        return self.report.read_text(encoding="utf-8")

    def test_saved_and_matching_nonempty_file_required(self):
        self.add_map("one/map")
        self.add_map("two/map", data=None)
        self.add_map("empty", data=b"")
        self.add_map("unsaved", saved=False)
        self.add_map("bad", ok="false", saved="true")
        self.add_map("missing")
        (self.wd / "rebuild/missing.json").unlink()
        rows = self.coverage()
        self.assertEqual(rows["one/map"]["status"], "rebuilt")
        self.assertEqual(rows["missing"]["status"], "exported_only")
        for name, reason in (("two/map", "缺少对应 .umap"), ("empty", ".umap 为空"),
                             ("unsaved", "saved"), ("bad", "ok")):
            self.assertEqual(rows[name]["status"], "rebuild_failed")
            self.assertIn(reason, rows[name]["gaps"])

    def test_project_file_and_directory_precedence(self):
        self.add_map("demo")
        project = self.proj / "Demo.UPROJECT"
        project.touch()
        os.environ["PB_UE_PROJECT"] = str(project)
        self.assertEqual(self.coverage()["demo"]["status"], "rebuilt")
        os.environ["PB_UE_PROJECT"] = str(self.wd / "wrong")
        self.assertEqual(self.coverage("--ue-project", str(project))["demo"]["status"], "rebuilt")
        self.assertEqual(self.coverage("--rebuilt-dir", str(self.maps))["demo"]["status"], "rebuilt")
        os.environ["PB_UE_PROJECT"] = ""
        with patch.object(make_coverage, "HERE", str(self.wd / "repo/tools/levels")):
            self.assertEqual(make_coverage.project_dir(""), self.wd / "repo/ue")
            external = self.wd / "UEProjects/ProjectBoundary"
            external.mkdir(parents=True)
            self.assertEqual(make_coverage.project_dir(""), external)

    def test_counts_only_sum_confirmed_rows(self):
        self.add_map("good", mat_set_fail=2)
        self.add_map("other", mat_set_fail=3)
        self.add_map("unsaved", mat_set_fail=99, saved=False)
        rows = self.coverage()
        self.assertEqual(rows["good"]["mat_set_fail"], "2")
        report = self.appendix()
        self.assertIn("set_fail 5", report)
        self.assertIn("2 张 `rebuilt`", report)
        self.assertIn("3 张图", report)
        self.assertNotIn("Warehouse", report)
        self.assertNotIn("92 张图", report)
        self.assertEqual(report, self.appendix())

    def test_invalid_missing_and_mismatched_counts_are_not_passes(self):
        self.add_map("no-source", exported=False)
        self.add_map("bad", sm_total_spawned="bad", mat_set_fail=-1, light_spawned=2)
        self.add_map("missing", light_spawned=None)
        rows = self.coverage()
        self.assertEqual(rows["no-source"]["static_mesh_buildable"], "")
        report = self.appendix()
        self.assertIn("set_fail 未知", report)
        self.assertIn("缺少或无效", report)
        self.assertIn("源可建数 ≠ 重建数", report)
        self.assertNotIn("逐图一致", report)

    def test_no_confirmed_maps(self):
        self.add_map("missing", data=None)
        self.coverage()
        report = self.appendix()
        self.assertIn("无可核对", report)
        self.assertNotIn("逐图一致", report)

    def test_older_ledger_without_count_columns(self):
        self.add_map("legacy")
        self.coverage()
        ledger = self.wd / "coverage.tsv"
        text = ledger.read_text(encoding="utf-8")
        ledger.write_text(text.replace("mat_set_fail", "old_fail").replace("lights_src", "old_lights"), encoding="utf-8")
        report = self.appendix()
        self.assertIn("set_fail 未知", report)
        self.assertIn("缺少或无效", report)
        self.assertNotIn("逐图一致", report)


if __name__ == "__main__":
    unittest.main()
