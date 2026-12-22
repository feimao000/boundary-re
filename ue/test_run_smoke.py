"""Exercise the runner with a separate Python process in place of the editor."""

from contextlib import redirect_stderr, redirect_stdout
from io import StringIO
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

import run_smoke


REFLECTION = "OK   PBGameMode_Menu_BP : class=Demo isA=1\n"
WORLD = "WORLD BeginPlay done\n"
PCR = "WORLD PCR 213/208/AutoGenFunc OK isExitingRange=0\n"
LP = "WORLD LP slate-create-attempt=0 slate=0 lp-create=1 setplayer=1 widget=1\n"
CONFIRM = ("WORLD LP round23 confirmflow=1 (want 1)\n"
           "WORLD LP round28 confirm-delegate-bound=1 confirm-callback=1 (want both 1)\n")
SUCCESS = "RESULT: 0 fail(s)\n"


class SmokeRunnerTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="UE smoke ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.project = self.root / "Fake Project.uproject"
        self.saved = self.root / "Saved"
        self.saved.mkdir()
        self.previous = self.saved / "PBRecompSmoke.txt"
        self.previous.write_text(REFLECTION + SUCCESS, encoding="utf-8")

    def test_project_file_or_directory_and_engine_precedence(self):
        default = Path(run_smoke.__file__).resolve().with_name("ProjectBoundary.uproject")
        env = {"PB_UE_PROJECT": "", "UE427_ROOT": "", "ProgramFiles": str(self.root),
               "HOME": str(self.root), "USERPROFILE": str(self.root)}
        with patch.dict(os.environ, env):
            self.assertEqual(run_smoke.project_path(), default)
            self.assertEqual(run_smoke.engine_root(), self.root.resolve() / "Epic Games" / "UE_4.27")
            os.environ["PB_UE_PROJECT"] = "~/Project Folder"
            os.environ["UE427_ROOT"] = "~/Engine Root"
            self.assertEqual(run_smoke.project_path(), self.root.resolve() / "Project Folder" / default.name)
            self.assertEqual(run_smoke.engine_root(), self.root.resolve() / "Engine Root")
            os.environ["PB_UE_PROJECT"] = str(self.project)
            self.assertEqual(run_smoke.project_path(), self.project.resolve())
            self.assertEqual(run_smoke.project_path("relative.UPROJECT"), Path("relative.UPROJECT").resolve())
            self.assertEqual(run_smoke.engine_root("relative"), Path("relative").resolve())

    def test_cli_project_directory_and_all(self):
        argv = ["run_smoke.py", "--mode", "all", "--project", str(self.root), "--engine", str(self.root)]
        with patch.object(sys, "argv", argv), patch("run_smoke.run_smoke", return_value=1) as run:
            self.assertEqual(run_smoke.main(), 1)
        run.assert_called_once_with(self.root.resolve() / "Engine" / "Binaries" / "Win64" / "UE4Editor-Cmd.exe",
                                    self.root.resolve() / "ProjectBoundary.uproject", "all")

    def simulate(self, report, *, mode="default", flags=(), code=0, encoding="utf-8"):
        # Use a real child process to check cwd, argument boundaries, report identity and exit codes.
        self.project.write_text(
            "from pathlib import Path\n"
            "import re, sys\n"
            "assert Path.cwd().samefile(Path(__file__).parent)\n"
            "assert sys.argv[1] == '-run=PBRecompSmoke'\n"
            "run = re.fullmatch(r'-SmokeRunId=([a-f0-9]{32})', sys.argv[2]).group(1)\n"
            f"assert sys.argv[3:] == {list(flags)!r} + ['-stdout', '-unattended', '-nosplash', '-log']\n"
            "out = Path('Saved') / ('PBRecompSmoke-' + run + '.txt')\n"
            f"data = {report!r}\n"
            f"if data is not None: out.write_text(data, encoding={encoding!r})\n"
            f"sys.exit({code})\n",
            encoding="utf-8",
        )
        out, err = StringIO(), StringIO()
        with redirect_stdout(out), redirect_stderr(err):
            status = run_smoke.run_smoke(Path(sys.executable), self.project, mode)
        return status, out.getvalue(), err.getvalue()

    def test_modes_require_their_own_checks_and_keep_separate_reports(self):
        for mode, flags, details in [
            ("default", (), ""),
            ("world", ("-world",), WORLD),
            ("pcr", ("-world", "-pcr"), WORLD + PCR),
            ("lp", ("-world", "-lp"), WORLD + LP),
            ("lpconfirm", ("-world", "-lp", "-lpconfirm"),
             WORLD + CONFIRM + LP.replace("attempt=0 slate=0", "attempt=1 slate=1")),
        ]:
            with self.subTest(mode=mode):
                status, out, err = self.simulate(REFLECTION + details + SUCCESS, mode=mode, flags=flags)
                self.assertEqual(status, 0, err)
                self.assertIn("PASS " + mode, out)
        self.assertEqual(len(list(self.saved.glob("PBRecompSmoke-*.txt"))), 5)

    def test_boundary_only_coverage_is_visible_and_failing_contract_rejected(self):
        coverage = "WORLD GES mode=boundary-only; SKIP event-chain (PBRecompGES.h absent)\n"
        report = REFLECTION + WORLD + coverage
        status, out, err = self.simulate(report + SUCCESS, mode="world", flags=("-world",))
        self.assertEqual(status, 0, err)
        self.assertIn(coverage, out)
        with self.assertRaisesRegex(ValueError, "failure reported"):
            run_smoke.check_report(report + "FAIL WORLD GES contract\n" + SUCCESS, "world")

    def test_all_modes_continue_after_missing_report_without_reusing_previous_success(self):
        reports = {(): "", ("-world",): WORLD, ("-world", "-pcr"): WORLD + PCR,
                   ("-world", "-lp"): WORLD + LP, ("-world", "-lp", "-lpconfirm"): WORLD + CONFIRM + LP}
        for omit_pcr in (False, True):
            with self.subTest(omit_pcr=omit_pcr):
                if omit_pcr:
                    del reports[("-world", "-pcr")]
                self.project.write_text(
                    "from pathlib import Path\n"
                    "import sys\n"
                    "run = sys.argv[2].split('=')[1]\n"
                    f"checks = {reports!r}.get(tuple(sys.argv[3:-4]))\n"
                    "if checks is not None:\n"
                    "    out = Path('Saved') / ('PBRecompSmoke-' + run + '.txt')\n"
                    f"    out.write_text({REFLECTION!r} + checks + {SUCCESS!r}, encoding='utf-8')\n",
                    encoding="utf-8",
                )
                with redirect_stdout(StringIO()) as out, redirect_stderr(StringIO()) as err:
                    status = run_smoke.run_smoke(Path(sys.executable), self.project, "all")
                self.assertEqual(status, 1 if omit_pcr else 0, err.getvalue())
                if omit_pcr:
                    self.assertIn("No report for this run", err.getvalue())
                self.assertEqual(out.getvalue().split("Summary:\n")[-1].splitlines(),
                                 ["  default: PASS", "  world: PASS", "  pcr: FAIL(1)" if omit_pcr else "  pcr: PASS",
                                  "  lp: PASS", "  lpconfirm: PASS"])
        self.assertEqual(len(list(self.saved.glob("PBRecompSmoke-*.txt"))), 9)

    def test_legacy_success_cannot_mask_missing_report(self):
        status, out, err = self.simulate(None)
        self.assertNotEqual(status, 0)
        self.assertIn("Editor exit: 0", out)
        self.assertIn("No report for this run", err)
        self.assertNotIn("PASS", out)
        self.assertEqual(self.previous.read_text(encoding="utf-8"), REFLECTION + SUCCESS)

    def test_nonzero_editor_exit_cannot_pass_with_good_assertions(self):
        for code in (1, 2, 17):
            with self.subTest(code=code):
                status, out, err = self.simulate(REFLECTION + SUCCESS, code=code)
                self.assertNotEqual(status, 0)
                self.assertIn(f"Editor exit: {code}", out)
                self.assertNotIn("PASS", out)
                self.assertIn("Smoke assertions passed", err)

    def test_partial_bad_or_conflicting_results(self):
        for text in ("", SUCCESS, REFLECTION, REFLECTION + "RESULT: partial\n",
                     REFLECTION + "FAIL WORLD CreateWorld returned null\n" + SUCCESS,
                     REFLECTION + "RESULT: 2 fail(s)\n", REFLECTION + SUCCESS + SUCCESS,
                     REFLECTION + "RESULT: 1 fail(s)\n" + SUCCESS, REFLECTION + SUCCESS + "crash\n"):
            with self.subTest(text=text), self.assertRaises(ValueError):
                run_smoke.check_report(text, "default")

    def test_mode_skipped_or_incomplete(self):
        for mode, details in [
            ("world", ""), ("pcr", WORLD + "WORLD PCR spawn -> null\n"),
            ("lp", WORLD), ("lp", WORLD + LP.replace("setplayer=1", "setplayer=0")),
            ("lpconfirm", WORLD + LP), ("lpconfirm", WORLD + LP + CONFIRM.replace("callback=1", "callback=0")),
            ("lpconfirm", WORLD + LP + CONFIRM.replace("confirmflow=1", "confirmflow=0")),
        ]:
            with self.subTest(mode=mode, details=details), self.assertRaises(ValueError):
                run_smoke.check_report(REFLECTION + details + SUCCESS, mode)

    def test_unicode_report(self):
        for encoding in ("utf-8-sig", "utf-16"):
            with self.subTest(encoding=encoding):
                status, _, err = self.simulate(REFLECTION + "测试\n" + SUCCESS, encoding=encoding)
                self.assertEqual(status, 0, err)

    def test_editor_launch_failure(self):
        self.project.touch()
        with patch("run_smoke.subprocess.run", side_effect=OSError("editor unavailable")):
            with redirect_stderr(StringIO()) as err, redirect_stdout(StringIO()):
                status = run_smoke.run_smoke(Path(sys.executable), self.project, "world")
            self.assertEqual(status, 2)
            self.assertIn("Editor launch failed", err.getvalue())

    def test_write_failure_leaves_partial_report(self):
        status, out, err = self.simulate("RESULT: partial\n", code=2)
        self.assertNotEqual(status, 0)
        self.assertIn("Editor exit: 2", out)
        self.assertIn("RESULT: partial", err)
        self.assertNotIn("PASS", out)

    def test_existing_run_id_is_not_reused(self):
        self.project.touch()
        name = "a" * 32
        old = self.saved / f"PBRecompSmoke-{name}.txt"
        old.write_text(REFLECTION + SUCCESS, encoding="utf-8")
        with patch("run_smoke.uuid.uuid4") as generate, patch("run_smoke.subprocess.run") as launch:
            generate.return_value.hex = name
            with redirect_stderr(StringIO()):
                status = run_smoke.run_smoke(Path(sys.executable), self.project, "default")
        self.assertEqual(status, 2)
        launch.assert_not_called()
        self.assertEqual(old.read_text(encoding="utf-8"), REFLECTION + SUCCESS)


if __name__ == "__main__":
    unittest.main()
