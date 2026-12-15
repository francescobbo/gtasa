"""Reproduce the final five-byte x87 mismatch from the matching Camera.cpp."""
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
import warnings
from unittest.mock import patch


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "requires c2scope, MSVC and the game")
class FollowCarTests(unittest.TestCase):
    def test_reference_order(self):
        self.enterContext(patch.object(sys, "path", [str(Path(__file__).resolve().parents[1]), *sys.path]))
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")
        import c2
        import stackmap as sm

        addr = 0x5321c0
        src, target, prefix = sm.find(addr)
        root = Path(self.enterContext(tempfile.TemporaryDirectory(dir=Path(c2.M.ROOT, "build"))))
        self.enterContext(patch.object(c2, "OUT", str(root)))
        source = root / "Camera.cpp"
        original = Path(src).read_text()
        ref = "    const float& yawSpeed = m_fBetaSpeed;\n"
        flag = "    bool mouse = false;\n"
        self.assertEqual(original.count(ref + flag), 1)
        near = original.replace(ref + flag, flag + ref)
        source.write_text(near)
        def differences(path):
            parsed, messages = c2.M.compile_unit(str(path), c2.M.DEFAULT_FLAGS, obj=str(root / "test.obj"))
            self.assertIsNotNone(parsed, messages)
            ours, theirs, _, _ = c2.M.extract(addr, parsed, target, prefix, sm.EXE)
            self.assertEqual(len(ours), 7005)
            return [addr + i for i, (x, y) in enumerate(zip(ours, theirs)) if x != y]

        self.assertEqual(differences(source), [0x5336e0, 0x5336e1, 0x5336e2, 0x5336e3, 0x5336e6])
        report = root / "result.json"
        rc = c2.one(addr, "realize", ["try-x87", "--at", "5336df", "--src", str(source),
                                     "--out", str(root / "variants"), "--json", str(report)])
        self.assertEqual(rc, 0)
        self.assertEqual(source.read_text(), near)
        result = json.loads(report.read_text())
        self.assertTrue(result["variants"], result.get("reason"))
        self.assertGreater(result["baseline"]["bdiff"], 0)
        best = result["variants"][0]
        self.assertTrue(best["hit"])
        self.assertEqual(best["bdiff"], 0)
        self.assertEqual(Path(best["path"]).read_text(), original)
        self.assertEqual(differences(best["path"]), [])


if __name__ == "__main__":
    unittest.main()
