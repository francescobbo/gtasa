"""Reproduce the two last-mile edits in TryToStartNewCamMode on stock MSVC."""
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
import warnings


def near_miss(text, bulk):
    start = text.index("// These unused Android locals", text.index("bool CCamera::TryToStartNewCamMode"))
    end = text.index("TempSource =", start)
    indent = text[text.rfind("\n", 0, start)+1:start]
    tail = text[end:]
    if bulk:
        fields = ("\n" + indent).join(f"TempSource.{c} += pos.{c};" for c in "xyz")
        assert fields in tail
        tail = tail.replace(fields, "TempSource += pos;", 1)
    return text[:start] + "CVector TempSource;\n" + indent + tail


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "needs Android pieces, LLVM, c2scope, MSVC and the game")
class MovieTests(unittest.TestCase):
    def test_android_restoration(self):
        self.enterContext(patch.object(sys, "path", [str(Path(__file__).resolve().parents[1]), *sys.path]))
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")
        import c2
        import relocs
        import stackmap as sm

        addr = 0x52bac0
        src, target, prefix = sm.find(addr)
        root = Path(self.enterContext(tempfile.TemporaryDirectory(dir=Path(c2.M.ROOT, "build"))))
        self.enterContext(patch.object(c2, "OUT", str(root)))

        def stock(path):
            obj = root / "stock.obj"
            parsed, messages = c2.M.compile_unit(str(path), c2.M.DEFAULT_FLAGS, obj=str(obj))
            self.assertIsNotNone(parsed, messages)
            ours, theirs, _, fn = c2.M.extract(addr, parsed, target, prefix, sm.EXE)
            self.assertEqual(len(ours), 7416)
            syms = relocs.obj_symbols(obj.read_bytes())
            sec = parsed[0][fn["sec"] - 1]
            # Switch labels can be renumbered. Compare their section offsets.
            refs = [(off, kind, syms[idx]["value"] if syms[idx]["sec"] == fn["sec"] else syms[idx]["name"],
                     sec["data"][off:off+4]) for off, idx, kind in sec["rels"]]
            return sum(a != b for a, b in zip(ours, theirs)), sorted(refs)

        expected = stock(src)
        self.assertEqual((expected[0], len(expected[1])), (0, 318))
        for arch, bulk, count in (("armv7", False, 4), ("arm64", True, 10)):
            with self.subTest(arch=arch):
                source = root / (arch + ".cpp")
                original = near_miss(Path(src).read_text(), bulk)
                source.write_text(original)
                self.assertEqual(stock(source)[0], count)
                report = root / (arch + ".json")
                out = root / arch
                rc = c2.one(addr, "realize", ["try-x87", "--at", "52c8c3", "--src", str(source),
                                             "--android-dwarf", arch, "--out", str(out), "--json", str(report)])
                self.assertEqual(rc, 0)
                self.assertEqual(source.read_text(), original)
                best = json.loads(report.read_text())["variants"][0]
                self.assertTrue(best["hit"])
                self.assertEqual([(r["name"], r["line"]) for r in best["restored"]],
                                 [("TempFront", 15667), ("Angle", 15668)])
                self.assertEqual(stock(best["path"]), expected)


if __name__ == "__main__":
    unittest.main()
