"""Windows runner integration tests; Python stands in for UE4Editor in a temporary repo."""

import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


SHELL = shutil.which("powershell") or shutil.which("pwsh")
RUNNER = Path(__file__).with_name("run_ue_python.ps1")


@unittest.skipUnless(os.name == "nt" and SHELL, "requires Windows PowerShell or pwsh")
class EditorRunnerTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="UE runner ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve()
        self.repo = self.root / "repo"
        self.runner = self.repo / "tools" / "levels" / RUNNER.name
        self.runner.parent.mkdir(parents=True)
        shutil.copyfile(RUNNER, self.runner)
        self.script = self.root / "test script.py"
        self.config = self.root / "config file.json"
        self.script.touch()
        self.config.write_text("{}", encoding="utf-8")
        self.log = self.root / "output logs" / "editor.log"
        self.watch = self.root / "task.log"
        self.project = self.repo / "ue" / "ProjectBoundary.uproject"
        self.external = self.root / "UEProjects" / "ProjectBoundary" / self.project.name

    def fake(self, project, action=""):
        # 第一个编辑器参数是工程文件，Python 会把该临时文件当脚本运行。
        project.parent.mkdir(parents=True, exist_ok=True)
        project.write_text(
            "import json, os, sys, time\n"
            "from pathlib import Path\n"
            "print(json.dumps([sys.argv, os.getenv('DSH_LEVELS_REBUILD_CONFIG')]), flush=True)\n"
            f"watch = Path({str(self.watch)!r})\n" + action, encoding="utf-8")

    def launch(self, *args, env_project=None, timeout=10):
        env = os.environ.copy()
        env.pop("PB_UE_PROJECT", None)
        if env_project is not None:
            env["PB_UE_PROJECT"] = str(env_project)
        return subprocess.run(
            [SHELL, "-NoProfile", "-NonInteractive", "-ExecutionPolicy", "Bypass",
             "-File", self.runner, "-Script", self.script, "-Log", self.log,
             "-EditorExe", sys.executable, "-Config", self.config, "-TimeoutSec", str(timeout), *args],
            env=env, cwd=self.root, capture_output=True, timeout=timeout + 15)

    def test_spaces_and_exit_code(self):
        project = self.root / "My Project.uproject"
        self.fake(project, "sys.exit(17)")
        result = self.launch("-Project", project.name)
        self.assertEqual(result.returncode, 17, result)
        args, config = json.loads(self.log.read_text(encoding="utf-8-sig"))
        self.assertTrue(Path(config).samefile(self.config))
        self.assertTrue(Path(args[0]).samefile(project))
        self.assertEqual(args[1:], ["-unattended", "-nosplash", "-log", "-stdout",
                                    "-EnablePlugins=EditorScriptingUtilities",
                                    f'-ExecCmds=py "{self.script.as_posix()}"'])

    def test_project_precedence_and_forms(self):
        self.fake(self.project)
        self.assertEqual(self.launch().returncode, 0)
        self.fake(self.external, "sys.exit(13)")
        self.assertEqual(self.launch().returncode, 13)
        self.assertEqual(self.launch(env_project=self.project).returncode, 0)
        self.assertEqual(self.launch(env_project=self.project.parent).returncode, 0)
        result = self.launch("-Project", self.project.parent, env_project=self.external)
        self.assertEqual(result.returncode, 0, result)

    def test_invalid_explicit_project_never_falls_back(self):
        self.fake(self.project)
        result = self.launch(env_project=self.root / "missing")
        self.assertNotEqual(result.returncode, 0, result)
        self.assertFalse(self.log.exists())

    def test_watch_ignores_old_marker_even_after_append(self):
        self.watch.write_text("=== nav done ===\n", encoding="utf-8")
        self.fake(self.project, "with watch.open('a') as f: f.write('new task\\n')\n"
                                "time.sleep(4.5)\nsys.exit(19)")
        result = self.launch("-Project", self.project, "-WatchLog", self.watch)
        self.assertEqual(result.returncode, 19, result)

    def test_watch_preserves_exit_during_shutdown(self):
        self.fake(self.project, "watch.write_text('=== import done: 1/1 ok ===\\n')\n"
                                "time.sleep(0.8)\nsys.exit(21)")
        result = self.launch("-WatchLog", self.watch)
        self.assertEqual(result.returncode, 21, result)

    def test_watch_shutdown_hang_is_not_success(self):
        self.fake(self.project, "watch.write_text('=== rebuild done: 1/1 ok ===\\n')\ntime.sleep(20)")
        result = self.launch("-WatchLog", self.watch)
        self.assertEqual(result.returncode, 124, result)
        self.assertIn(b"WatchLog", result.stdout)

    def test_timeout_is_not_success(self):
        self.fake(self.project, "time.sleep(20)")
        result = self.launch(timeout=1)
        self.assertEqual(result.returncode, 124, result)
        self.assertIn(b"TIMEOUT", result.stdout)


if __name__ == "__main__":
    unittest.main()
