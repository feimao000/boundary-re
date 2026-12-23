"""Keep the GES declaration unique without rerunning unrelated historical patches."""

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

import apply_pbgenerated_patches as patches


GENERATED = '#include "PBGenerated.generated.h"\n'
GES = '#include "PBRecompGES.h"\n'


class GESHeaderTests(unittest.TestCase):
    def test_fresh_and_tracked_headers(self):
        self.assertEqual(patches.patch_ges(GENERATED), GES + GENERATED)
        tracked = Path(patches.DEFAULT).read_text(encoding="utf-8")
        self.assertEqual(patches.patch_ges(tracked), tracked)
        self.assertEqual(tracked.count(GES), 1)
        self.assertIn(GES + GENERATED, tracked)

    def test_legacy_header_round_trip(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "PBGenerated.h"
            path.write_bytes((GENERATED + patches.LEGACY_GES).replace("\n", "\r\n").encode())
            for _ in range(2):
                subprocess.run([sys.executable, patches.__file__, "--ges-only", str(path)],
                               check=True, capture_output=True)
                self.assertEqual(path.read_bytes(), (GES + GENERATED).replace("\n", "\r\n").encode())

    def test_do_not_replace_a_custom_class(self):
        custom = patches.LEGACY_GES.replace("void Activate();", "void CustomActivate();")
        with self.assertRaisesRegex(SystemExit, "custom GES"):
            patches.patch_ges(GENERATED + custom)

    def test_reject_ambiguous_or_invalid_includes(self):
        for text in ("", GENERATED + GENERATED, GES + GES + GENERATED, GENERATED + GES):
            with self.subTest(text=text), self.assertRaises(SystemExit):
                patches.patch_ges(text)


if __name__ == "__main__":
    unittest.main()
