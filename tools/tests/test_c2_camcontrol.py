"""Live scratch realization regression. See docs/c2.md for prerequisites."""
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
import warnings


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "requires c2scope, MSVC and the game")
class CamControlTests(unittest.TestCase):
    def test_from_four_bytes_to_match(self):
        self.enterContext(patch.object(sys, "path", [str(Path(__file__).resolve().parents[1]), *sys.path]))
        # unittest enables warnings for every legacy annotation reader in the project.
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")
        import c2
        import stackmap as sm

        addr = 0x536010
        src, target, prefix = sm.find(addr)
        with tempfile.TemporaryDirectory(dir=Path(c2.M.ROOT, "build")) as tmp, patch.object(c2, "OUT", tmp):
            root = Path(tmp)
            source = root / "Camera.cpp"
            # Remove the workaround and its explanation. No pick number, line,
            # register, guard or replacement is supplied to the solver.
            lines = Path(src).read_text().splitlines(keepends=True)
            [call] = [i for i, line in enumerate(lines)
                      if "garage->FindDoorsWithGarage(&d1," in line and "?" in line]
            first = call
            while first and lines[first - 1].lstrip().startswith("//"):
                first -= 1
            indent = lines[call][:len(lines[call]) - len(lines[call].lstrip())]
            lines[first:call + 1] = [indent + "garage->FindDoorsWithGarage(&d1, &d2);\n"]
            original = "".join(lines)
            source.write_text(original)

            def differences(path):
                obj, messages = c2.M.compile_unit(str(path), c2.M.DEFAULT_FLAGS, obj=str(root / "test.obj"))
                self.assertIsNotNone(obj, messages)
                result = c2.M.extract(addr, obj, target, prefix, sm.EXE)
                self.assertNotIsInstance(result, str)
                ours, theirs, _, _ = result
                self.assertEqual(len(ours), 14256)
                return [addr + i for i, (x, y) in enumerate(zip(ours, theirs)) if x != y]

            self.assertEqual(differences(source), [0x537288, 0x53728a, 0x53728c, 0x53728e])
            report = root / "results.json"
            out = root / "candidates"
            rc = c2.one(addr, "realize", ["try-scratch", "--src", str(source),
                                         "--out", str(out), "--json", str(report)])
            self.assertEqual(rc, 0)
            self.assertEqual(source.read_text(), original)
            result = json.loads(report.read_text())
            self.assertTrue(result["variants"], result.get("reason"))
            best = result["variants"][0]
            self.assertTrue(best["hit"])
            self.assertLess(best["bdiff"], result["baseline"]["bdiff"])
            candidate = Path(best["path"])
            self.assertTrue(candidate.resolve().is_relative_to(out.resolve()))
            self.assertEqual(differences(candidate), [])


if __name__ == "__main__":
    unittest.main()
