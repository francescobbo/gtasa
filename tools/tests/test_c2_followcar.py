"""Replay the six x87 swaps and the final five-byte mismatch in Camera.cpp."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import warnings
from unittest.mock import patch


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "requires c2scope, MSVC and the game")
class FollowCarTests(unittest.TestCase):
    def test_six_swaps(self):
        self.enterContext(patch.object(sys, "path", [str(Path(__file__).resolve().parents[1]), *sys.path]))
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")
        import c2
        import relocs
        import stackmap as sm

        addr = 0x5321c0
        src, target, prefix = sm.find(addr)
        root = Path(self.enterContext(tempfile.TemporaryDirectory(dir=Path(c2.M.ROOT, "build"))))
        self.enterContext(patch.object(c2, "OUT", str(root)))
        source = root / "Camera.cpp"
        def historical(rev):
            unit = subprocess.check_output(["git", "show", rev + ":src/Camera/Camera.cpp"], cwd=c2.M.ROOT)
            # Adapt two other camera modes to the corrected CPad declaration.
            return unit.replace(b"CPad::GetPad(0);\n        ClearMouseStates();",
                                b"CPad::GetPad(0)->ClearMouseHistory();")

        near = historical("5a7cffa8")
        source.write_bytes(near)

        def stock(path):
            obj = root / "stock.obj"
            parsed, messages = c2.M.compile_unit(str(path), c2.M.DEFAULT_FLAGS, obj=str(obj))
            self.assertIsNotNone(parsed, messages)
            result = c2.M.extract(addr, parsed, target, prefix, sm.EXE)
            self.assertNotIsInstance(result, str)
            ours, theirs, _, fn = result
            self.assertEqual(len(ours), 7005)
            differences = [addr + i for i, (x, y) in enumerate(zip(ours, theirs)) if x != y]
            # extract masks relocation bytes. Compare the raw addends and target
            # symbols against a separate stock build of the known matching unit.
            syms = relocs.obj_symbols(obj.read_bytes())
            sec = parsed[0][fn["sec"] - 1]
            refs = [(off - fn["value"], kind, syms[idx]["name"], sec["data"][off:off+4])
                    for off, idx, kind in sec["rels"] if fn["value"] <= off < fn["value"] + len(ours)]
            return differences, sorted(refs)

        diffs, _ = stock(source)
        self.assertEqual(len(diffs), 31, diffs)
        report = root / "result.json"
        out = root / "variants"
        rc = c2.one(addr, "realize", ["try-x87", "--combine", "--top", "1", "--src", str(source),
                                     "--out", str(out), "--json", str(report)])
        self.assertEqual(rc, 0)
        self.assertEqual(source.read_bytes(), near)
        result = json.loads(report.read_text())
        self.assertEqual(result["baseline"]["hits"], [])
        self.assertEqual(sorted(s["addresses"][0] for s in result["site"]["sites"]),
                         [0x532798, 0x532af2, 0x532c1f, 0x532ed2, 0x532fc1, 0x5336df])
        best = result["variants"][0]
        self.assertEqual(len(best["hits"]), 6)
        self.assertTrue(best["hit"])
        self.assertEqual(best["bdiff"], 0)
        candidate = Path(best["path"])
        self.assertTrue(candidate.resolve().is_relative_to(out.resolve()))
        diffs, refs = stock(candidate)
        self.assertEqual(diffs, [])
        self.assertTrue(refs)
        reference = root / "matching.cpp"
        reference.write_bytes(historical("0eef152f"))
        self.assertEqual(stock(reference), ([], refs))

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
