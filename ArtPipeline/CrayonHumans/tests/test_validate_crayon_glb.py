import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from validate_crayon_glb import check_lods, validate_file


def write_glb(path: Path, *, skin=False, animation=False, morphs=0, vertices=3):
    binary = struct.pack("<" + "f" * (vertices * 3), *([0.0] * (vertices * 3)))
    doc = {
        "asset": {"version": "2.0"},
        "buffers": [{"byteLength": len(binary)}],
        "bufferViews": [{"buffer": 0, "byteOffset": 0, "byteLength": len(binary)}],
        "accessors": [{"bufferView": 0, "componentType": 5126, "count": vertices, "type": "VEC3"}],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0},
                                     "targets": [{"POSITION": 0} for _ in range(morphs)]}]}],
        "nodes": [{"name": "Root"}, {"name": "Body", "mesh": 0, **({"skin": 0} if skin else {})}],
    }
    if skin:
        doc["skins"] = [{"joints": [0], "skeleton": 0}]
    if animation:
        doc["animations"] = [{"samplers": [{"input": 0, "output": 0}],
                              "channels": [{"sampler": 0, "target": {"node": 0, "path": "translation"}}]}]
    j = json.dumps(doc, separators=(",", ":")).encode()
    j += b" " * ((4 - len(j) % 4) % 4)
    binary += b"\x00" * ((4 - len(binary) % 4) % 4)
    jc = struct.pack("<II", len(j), 0x4E4F534A) + j
    bc = struct.pack("<II", len(binary), 0x004E4942) + binary
    size = 12 + len(jc) + len(bc)
    path.write_bytes(struct.pack("<4sII", b"glTF", 2, size) + jc + bc)


class CrayonGlbTests(unittest.TestCase):
    def test_valid_static_glb(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "npc.glb"
            write_glb(p)
            r = validate_file(p, False, False, False)
            self.assertTrue(r.ok, r.errors)
            self.assertEqual((r.meshes, r.triangles_approx), (1, 1))

    def test_skin_animation_and_52_face_targets(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "npc.glb"
            write_glb(p, skin=True, animation=True, morphs=52)
            r = validate_file(p, True, True, True)
            self.assertTrue(r.ok, r.errors)

    def test_skin_requirement_rejects_static_mesh(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "npc.glb"
            write_glb(p)
            r = validate_file(p, True, False, False)
            self.assertFalse(r.ok)
            self.assertTrue(any("skinned mesh" in e for e in r.errors))

    def test_bad_declared_length(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "broken.glb"
            write_glb(p)
            raw = bytearray(p.read_bytes())
            struct.pack_into("<I", raw, 8, len(raw) + 10)
            p.write_bytes(raw)
            self.assertFalse(validate_file(p, False, False, False).ok)

    def test_lod_triangle_budget_order(self):
        with tempfile.TemporaryDirectory() as d:
            reports = []
            for level, count in enumerate((300, 180, 90, 30)):
                p = Path(d) / f"Civilian_LOD{level}.glb"
                write_glb(p, vertices=count)
                reports.append(validate_file(p, False, False, False))
            self.assertEqual(check_lods(reports, True), [])

    def test_lod_order_error(self):
        with tempfile.TemporaryDirectory() as d:
            reports = []
            for level, count in enumerate((30, 180, 90, 30)):
                p = Path(d) / f"Civilian_LOD{level}.glb"
                write_glb(p, vertices=count)
                reports.append(validate_file(p, False, False, False))
            self.assertTrue(any("LOD1 has more triangles" in e for e in check_lods(reports, True)))


if __name__ == "__main__":
    unittest.main()
