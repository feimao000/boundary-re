import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
import scene_batch as sb


class BatchTests(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory(prefix="岛屿 batch ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.file = sb.write_demo(self.root, 64)
        self.config = self.file.with_suffix(".scene.json")

    def change(self, path, update):
        obj = sb.read_json(path)
        update(obj)
        path.write_text(sb.json_text(obj, True), encoding="utf-8")

    def test_report_and_play(self):
        original = self.file.read_bytes()
        out, result = sb.process(self.file, self.root)
        doc, data = sb.unpack(out / "scene.glb")
        self.assertEqual(result["expanded"], 64)
        self.assertNotIn(sb.EXT, doc.get("extensionsUsed", []))
        self.assertEqual(len(doc["images"]), 2)
        self.assertTrue(all("uri" not in i for i in doc["images"]))
        self.assertEqual(doc["meshes"][1]["primitives"][0]["material"], 1)
        self.assertEqual(len(result["repairedImages"]), 1)
        self.assertEqual(len(result["assignedChannels"]), 1)
        path = sb.Patrol(sb.read_json(out / "route.json"))
        self.assertFalse(path.move(900))
        for _ in range(100):
            if path.won:
                break
            self.assertTrue(path.move(path.hint()))
        self.assertTrue(path.won)
        self.assertEqual(original, self.file.read_bytes())
        out2, rep = sb.process(out / "scene.glb", self.root)
        self.assertEqual(rep["expanded"], 0)
        self.assertEqual(len(sb.unpack(out2 / "scene.glb")[0]["nodes"]), 66)

    def test_obstruction_and_no_snap_across_floors(self):
        self.change(self.config, lambda c: c["navigation"].update(minWidth=2.0))
        rows, _ = sb.batch([self.file], self.root)
        self.assertEqual(sb.status_code(rows), 2)
        self.change(self.config, lambda c: c["navigation"]["checkpoints"][1].update(xyz=[4.35,10,2.8]))
        out, result = sb.process(self.file, self.root)
        self.assertIsNone(result["navigation"]["checkpoints"][1]["face"])
        self.assertNotEqual(str(out), rows[0]["output"])

    def test_parent_transforms(self):
        self.change(self.file, lambda d: d["nodes"][1].update(scale=[2, 1, 1]))
        out, _ = sb.process(self.file, self.root)
        d, _ = sb.unpack(out / "scene.glb")
        p = sb.transform(sb.world_matrix(d["nodes"], 34), (0, 0, 0))
        self.assertEqual(p, (2, -1, 0))

    def test_missing_and_ambiguous_textures(self):
        folder = self.file.parent / "textures"
        image = folder / "Tile_baseColor.png"
        raw = image.read_bytes()
        image.unlink()
        with self.assertRaises(ValueError):
            sb.process(self.file, self.root)
        image.write_bytes(raw)
        (folder/"two").mkdir()
        (folder/"two"/image.name).write_bytes(raw)
        with self.assertRaises(ValueError):
            sb.process(self.file, self.root)
        self.change(self.config, lambda c: c.update(images={"old/Tile_baseColor.png":"textures/Tile_baseColor.png"}))
        out, rep = sb.process(self.file, self.root)
        self.assertEqual(len(rep["repairedImages"]), 1)

    def test_invalid_buffer_does_not_break_batch(self):
        broken = self.root / "broken.gltf"
        d = sb.read_json(self.file)
        d["buffers"][0]["uri"] = "../missing.bin"
        broken.write_text(json.dumps(d))
        rows, summary = sb.batch([broken, self.file], self.root)
        self.assertEqual(sb.status_code(rows), 1)
        self.assertTrue(rows[0]["error"])
        self.assertEqual(rows[1]["instances"], 64)
        self.assertTrue(summary.is_file())
        self.assertFalse((self.root/"broken.result").exists())

    def test_huge_count_refused(self):
        self.change(self.file, lambda d: d["accessors"][-1].update(count=10**12))
        with self.assertRaises(ValueError):
            sb.process(self.file, self.root)

    def test_attribute_mismatch(self):
        self.change(self.file, lambda d: d["nodes"][1]["extensions"][sb.EXT]["attributes"].update(SCALE=0))
        with self.assertRaisesRegex(ValueError, "数量不同"):
            sb.process(self.file, self.root)

    def test_input_without_route(self):
        self.config.unlink()
        _, report = sb.process(self.file, self.root)
        self.assertEqual(report["navigation"]["status"], "not_configured")
        self.assertEqual(report["unassignedPrimitives"], [[1,0]])


if __name__ == "__main__":
    unittest.main()
