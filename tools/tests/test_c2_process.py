"""Recreate the last reversed x87 addition from the matching CCamera::Process."""
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
import warnings


def near_miss(text):
    """Undo the matching edits. The candidate generator sees only this version."""
    start = text.index("void CCamera::Process() {")
    end = text.index("\n}", start)
    body = text[start:end]

    def replace(first, after, replacement=""):
        nonlocal body
        lo = body.index(first)
        hi = body.index(after, lo)
        body = body[:lo] + replacement + body[hi:]

    replace("    // Android DWARF lines", "    bool wasDoingACarLookThingy")
    replace("    // Give Z", "    CVector right,")
    replace("            const CVector& offset", "            front =",
            "            pos += m_vecClearGeometryVec;\n")
    replace("                // The outer parentheses", "            interValue =",
            "                tempInterValue = (m_fFractionInterToStopMoving - interFraction) / m_fFractionInterToStopMoving;\n")
    replace("            CVector diff = m_cams", "            pos = m_vecSourceWhenInterPol",
            "            const CVector& delta = (m_cams[m_nActiveCam].m_vecSource - m_vecSourceWhenInterPol) * interValue;\n")
    body = body.replace("m ? &m->pos : m_placement.GetPos()", "m ? &m->pos : (CVector*)&m_placement")
    return text[:start] + body + text[end:]


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "requires c2scope, MSVC and the game")
class ProcessTests(unittest.TestCase):
    def test_from_eleven_bytes_to_match(self):
        self.enterContext(patch.object(sys, "path", [str(Path(__file__).resolve().parents[1]), *sys.path]))
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")
        import c2
        import relocs
        import stackmap as sm

        addr = 0x5397c0
        src, target, prefix = sm.find(addr)
        root = Path(self.enterContext(tempfile.TemporaryDirectory(dir=Path(c2.M.ROOT, "build"))))
        self.enterContext(patch.object(c2, "OUT", str(root)))
        source = root / "Camera.cpp"
        original = near_miss(Path(src).read_text())
        source.write_text(original)

        def stock(path):
            obj = root / "stock.obj"
            parsed, messages = c2.M.compile_unit(str(path), c2.M.DEFAULT_FLAGS, obj=str(obj))
            self.assertIsNotNone(parsed, messages)
            result = c2.M.extract(addr, parsed, target, prefix, sm.EXE)
            self.assertNotIsInstance(result, str)
            ours, theirs, _, fn = result
            self.assertEqual(len(ours), 5826)
            differences = [addr + i for i, (x, y) in enumerate(zip(ours, theirs)) if x != y]
            # extract masks relocation bytes. Compare the raw addends and target
            # symbols against a separate stock build of the known matching unit.
            syms = relocs.obj_symbols(obj.read_bytes())
            sec = parsed[0][fn["sec"] - 1]
            refs = [(off - fn["value"], kind, syms[idx]["name"], sec["data"][off:off+4])
                    for off, idx, kind in sec["rels"] if fn["value"] <= off < fn["value"] + len(ours)]
            return differences, sorted(refs)

        self.assertEqual(stock(source)[0], list(range(0x53a1cf, 0x53a1da)))
        report = root / "result.json"
        out = root / "candidates"
        rc = c2.one(addr, "realize", ["try-x87", "--at", "53a1ce", "--src", str(source),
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
        diffs, refs = stock(candidate)
        self.assertEqual(diffs, [])
        self.assertEqual(len(refs), 160)
        self.assertEqual(stock(src), ([], refs))


if __name__ == "__main__":
    unittest.main()
