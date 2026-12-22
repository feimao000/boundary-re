"""Exercise PBAssets destination checks without initializing or copying anything."""
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

import setup_pbassets as setup


def alias_dir(source, link):
    if os.name == "nt":
        # Windows 普通用户无需特权即可在临时目录创建目录联接。
        import _winapi
        _winapi.CreateJunction(str(source), str(link))
    else:
        link.symlink_to(source, target_is_directory=True)


class ProjectGuardTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="PB guard ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.repo = self.root / "workspace" / "repo"
        self.main = self.repo / "ue"
        self.main.mkdir(parents=True)
        self.assets = self.root / "PBAssets"
        self.enterContext(patch.object(setup, "REPO", str(self.repo)))
        self.enterContext(patch.object(setup, "WORK", temp.name))
        self.enterContext(patch.object(setup._paths, "REPO_ROOT", str(self.repo)))
        self.enterContext(patch.dict(os.environ, {"PB_UE_PROJECT": "", "SystemDrive": temp.name}))

    def assert_refused(self, target, via_env=False):
        for flags in ([], ["--content-junction-only"]):
            args = [] if via_env else ["--project", str(target)]
            env = {"PB_UE_PROJECT": str(target)} if via_env else {}
            with (self.subTest(target=target, flags=flags), patch.dict(os.environ, env),
                  patch.object(sys, "argv", ["setup", *args, *flags]),
                  patch.object(os, "makedirs", side_effect=AssertionError("unexpected write")) as write):
                with self.assertRaisesRegex(SystemExit, "Refusing PBAssets target"):
                    setup.main()
                write.assert_not_called()

    def test_foreign_project_with_or_without_pbassets_file(self):
        self.assets.mkdir()
        (self.assets / "External.UPROJECT").touch()
        self.assert_refused(self.assets)
        (self.assets / "PBAssets.uproject").touch()
        self.assert_refused(self.assets, via_env=True)

    def test_project_file_including_nonexistent_file(self):
        self.assert_refused(self.root / "NotYet.UPROJECT")
        project = self.root / "PBAssets.uproject"
        project.touch()
        self.assert_refused(project, via_env=True)

    def test_repo_and_alias_even_without_descriptor(self):
        self.assert_refused(self.main)
        alias_dir(self.main, self.assets)
        self.assert_refused(self.assets)
        self.assert_refused(self.assets / "Source")

    def test_source_and_config_redirects(self):
        for name in ("Source", "Config", "Source/ProjectBoundary"):
            target = self.assets / name.replace("/", "-")
            link = target / name
            link.parent.mkdir(parents=True)
            src = self.main / name
            src.mkdir(parents=True, exist_ok=True)
            alias_dir(src, link)
            self.assert_refused(target)

    def test_fallback_never_selects_main_project(self):
        (self.root / "UEProjects" / "ProjectBoundary").mkdir(parents=True)
        expected = self.repo.parent / "UEProjects" / "PBAssets"
        self.assertEqual(Path(setup._paths.pb_ue_project()), expected)

    def test_new_and_existing_pbassets_directories(self):
        setup.check_project_dir(self.assets)
        self.assertFalse(self.assets.exists())
        self.assets.mkdir()
        (self.assets / "PBAssets.uproject").touch()
        alias_dir(self.main, self.assets / "Content")
        setup.check_project_dir(self.assets)


if __name__ == "__main__":
    unittest.main()
