"""Undo individual BikeControl edits and ask try-x87 to recover their codegen."""
import json
import os
from pathlib import Path
import re
import sys
import tempfile
import unittest
from unittest.mock import patch
import warnings


CASES = {
    "wheelie": (
        "6eaf23",
        """CVector offset = centre + m_matrix->up;
                float torque = gTimeStep * 0.5f * error * m_turnMass;
                ApplyTurnForce(torque * m_matrix->at, offset);""",
        "ApplyTurnForce(gTimeStep * 0.5f * error * m_turnMass * m_matrix->at, centre + m_matrix->up);",
    ),
    "stoppie": (
        "6eb2b9",
        "DotProduct(m_vecMoveSpeed, m_matrix->GetRight())",
        "DotProduct(m_vecMoveSpeed, m_matrix->right)",
    ),
}


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "needs c2scope, MSVC and the game")
class BikeTests(unittest.TestCase):
    def test_inline_recovery(self):
        tests = Path(__file__).resolve().parent
        self.enterContext(patch.object(sys, "path", [str(tests.parent), str(tests), *sys.path]))
        from bike_fixture import restore_bike
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")
        import c2
        import relocs
        import stackmap as sm

        addr = 0x6e7b10
        _, target, prefix = sm.find(addr)
        root = Path(self.enterContext(tempfile.TemporaryDirectory(dir=Path(c2.M.ROOT, "build"))))
        src = restore_bike(root)
        self.enterContext(patch.object(c2, "OUT", str(root)))

        def stock(path):
            obj = root / "stock.obj"
            parsed, messages = c2.M.compile_unit(str(path), c2.M.DEFAULT_FLAGS, obj=str(obj))
            self.assertIsNotNone(parsed, messages)
            result = c2.M.extract(addr, parsed, target, prefix, sm.EXE)
            self.assertNotIsInstance(result, str)
            ours, _, _, fn = result
            sec = parsed[0][fn["sec"] - 1]
            syms = relocs.obj_symbols(obj.read_bytes())
            # Compare unmasked addends and normalize compiler-generated switch labels.
            refs = []
            for off, idx, kind in sec["rels"]:
                if fn["value"] <= off < fn["value"] + len(ours):
                    sym = syms[idx]
                    dest = sym["value"] if sym["sec"] == fn["sec"] else sym["name"]
                    refs.append((off - fn["value"], kind, dest, sec["data"][off:off+4]))
            return bytes(ours), sorted(refs)

        text = Path(src).read_text()
        expected = stock(src)
        for case in ("wheelie", "wheelie-reuse", "stoppie"):
            with self.subTest(case=case):
                va, fixed, broken = CASES[case.split("-")[0]]
                source = root / (case + ".cpp")
                # The shared patch ignores indentation-only changes within ProcessControl.
                pattern = r"\n[ \t]*".join(re.escape(line.lstrip()) for line in fixed.splitlines())
                original, count = re.subn(pattern, broken, text)
                self.assertEqual(count, 1)
                if case == "wheelie-reuse":
                    original = original.replace("speedMag = sqrtf(m_vecMoveSpeed.MagnitudeSqr());",
                                                "float speed = sqrtf(m_vecMoveSpeed.MagnitudeSqr());", 1)
                    original = original.replace("limit = speedMag >", "limit = speed >", 1)
                source.write_text(original)
                self.assertNotEqual(stock(source), expected)
                report = root / (case + ".json")
                args = ["try-x87", "--inline", "--at", va, "--src", str(source), "--top", "1",
                        "--bundle", str(root / (case + ".json.gz")),
                        "--out", str(root / case), "--json", str(report)]
                if case == "stoppie":
                    args.extend(["--getters", str(Path(c2.M.ROOT, "include/Matrix.h"))])
                self.assertEqual(c2.one(addr, "realize", args), 0)
                self.assertEqual(source.read_text(), original)
                variants = json.loads(report.read_text())["variants"]
                self.assertTrue(variants, f"No candidate for {va}")
                self.assertEqual(stock(variants[0]["path"]), expected)


if __name__ == "__main__":
    unittest.main()
