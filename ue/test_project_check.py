"""Offline preflight and build sequencing tests. No UE installation or Content needed."""

from contextlib import redirect_stderr, redirect_stdout
from io import StringIO
import json
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import project_check as check


class ProjectCheckTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory(prefix="UE build test ")
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.project = self.root / "Project With Spaces" / "ProjectBoundary.uproject"
        self.engine = self.root / "UE 4.27" / "Engine"
        self.source = self.project.parent / "Source"
        self.descriptor = {
            "EngineAssociation": "4.27",
            "Modules": [{"Name": name} for name in check.MODULES],
            "Plugins": [{"Name": "Fake", "Enabled": True}, {"Name": "Disabled", "Enabled": False},
                        {"Name": "Optional", "Enabled": True, "Optional": True}],
        }
        self.write(self.project, json.dumps(self.descriptor))
        self.write(self.project.parent / "Config/DefaultEngine.ini")
        for name in check.MODULES:
            self.write(self.source / name / f"{name}.Build.cs")
            self.write(self.source / name / f"{name}.cpp")
        for name in ("ProjectBoundary.Target.cs", "ProjectBoundaryEditor.Target.cs",
                     "ProjectBoundary/PBGenerated.h", "ProjectBoundary/PBRecompSmokeCommandlet.cpp"):
            self.write(self.source / name)
        self.header = self.source / "ProjectBoundary/PBGenerated.h"
        self.version = self.engine / "Build/Build.version"
        self.write(self.version, '{"MajorVersion":4,"MinorVersion":27,"PatchVersion":2}')
        for name in ("Build/BatchFiles/Build.bat", "Binaries/Win64/UE4Editor.exe",
                     "Binaries/Win64/UE4Editor-Cmd.exe", "Content/Maps/Entry.umap"):
            self.write(self.engine / name)
        self.write(self.project.parent / "Plugins/Test/Fake.uplugin")

    @staticmethod
    def write(path, text="// fixture"):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8-sig")

    def invoke(self, *args):
        with redirect_stdout(StringIO()) as out, redirect_stderr(StringIO()) as err:
            code = check.main(["--project", str(self.project), "--engine", str(self.engine.parent), *args])
        return code, out.getvalue() + err.getvalue()

    def test_real_checkout_has_no_unresolved_project_headers(self):
        with redirect_stdout(StringIO()):
            self.assertEqual(check.main(["--source-only", "--project", str(check.CHECKOUT)]), 0)

    def test_missing_dependency_and_config(self):
        self.write(self.header, '#include "PBMissing.h"\n')
        (self.project.parent / "Config/DefaultEngine.ini").unlink()
        (self.source / "PBDataTable/PBDataTable.Build.cs").unlink()
        code, log = self.invoke("--source-only")
        self.assertEqual(code, 2)
        for msg in ("PBMissing.h", "DefaultEngine.ini", "PBDataTable.Build.cs"):
            self.assertIn(msg, log)

    def test_optional_header_does_not_mask_required_include(self):
        guard = '#if __has_include("PBOptional.h")\n#include "PBOptional.h"\n#endif\n'
        self.write(self.header, guard)
        self.assertEqual(self.invoke("--source-only")[0], 0)
        self.write(self.header, guard + '#include "PBOptional.h"\n')
        self.assertIn("missing local header: PBOptional.h", self.invoke("--source-only")[1])

    def test_generated_header_presence_name_and_order(self):
        for text, msg in [('UCLASS()\n', "missing PBGenerated.generated.h"),
                          ('#include "Bad.generated.h"\n', "unexpected generated header"),
                          ('#include "PBGenerated.generated.h"\n#include "CoreMinimal.h"\n', "include after")]:
            with self.subTest(text=text):
                self.write(self.header, text)
                code, log = self.invoke("--source-only")
                self.assertEqual(code, 2)
                self.assertIn(msg, log)

    def test_malformed_project_is_not_a_traceback(self):
        for text in ("{", "[]", '{"Modules":[null]}', '{"Plugins":"bad"}'):
            self.write(self.project, text)
            self.assertEqual(self.invoke("--source-only")[0], 2)

    def test_external_source_diff_is_read_only(self):
        baseline = self.root / "repo/ue"
        file = baseline / "Source/ProjectBoundary/PBGenerated.h"
        self.write(file, "current")
        before = self.header.read_bytes()
        with patch.object(check, "CHECKOUT", baseline):
            code, log = self.invoke("--source-only", "--compare-source")
            self.assertEqual(code, 2)
            self.assertIn("Source differs", log)
            self.assertEqual(self.header.read_bytes(), before)
            self.write(self.header, "current")
            self.assertEqual(self.invoke("--source-only", "--compare-source")[0], 0)

    def test_source_only_does_not_need_engine(self):
        self.version.unlink()
        self.assertEqual(self.invoke("--source-only")[0], 0)
        self.assertIn("Build.version", self.invoke()[1])

    def test_wrong_patch_level_and_missing_plugin_prevent_build(self):
        self.write(self.version, '{"MajorVersion":4,"MinorVersion":27,"PatchVersion":1}')
        (self.project.parent / "Plugins/Test/Fake.uplugin").unlink()
        with patch.object(check.subprocess, "run") as build:
            code, log = self.invoke("--build")
            build.assert_not_called()
        self.assertEqual(code, 2)
        self.assertIn("4.27.1", log)
        self.assertIn("Fake.uplugin", log)

    def test_build_and_smoke_share_project_and_engine_and_propagate_errors(self):
        with (patch.object(check.subprocess, "run") as build,
              patch.object(check.run_smoke, "run_smoke", return_value=1) as smoke):
            build.return_value.returncode = 17
            self.assertEqual(self.invoke("--build", "--smoke", "all")[0], 17)
            smoke.assert_not_called()
            build.assert_called_once_with([str(self.engine / "Build/BatchFiles/Build.bat"), "ProjectBoundaryEditor",
                                           "Win64", "Development", f"-Project={self.project}", "-WaitMutex"],
                                          cwd=self.project.parent, check=False)
            build.return_value.returncode = 0
            self.assertEqual(self.invoke("--build", "--smoke", "all")[0], 1)
            smoke.assert_called_once_with(self.engine / "Binaries/Win64/UE4Editor-Cmd.exe", self.project, "all")

    @unittest.skipUnless(os.name == "nt", "requires Windows batch files")
    def test_real_batch_receives_absolute_path_and_returns_error(self):
        bat = self.engine / "Build/BatchFiles/Build.bat"
        bat.write_text('@echo off\nif not "%~1"=="ProjectBoundaryEditor" exit /b 1\n'
                       'if not "%~4"=="-Project=%CD%\\ProjectBoundary.uproject" exit /b 2\n'
                       'if not "%~5"=="-WaitMutex" exit /b 3\nexit /b 19\n', encoding="ascii")
        self.assertEqual(self.invoke("--build")[0], 19)


if __name__ == "__main__":
    unittest.main()
