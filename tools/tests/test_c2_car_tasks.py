"""Live replays for EH state mapping, scoped output flags and inline accessors."""
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
import warnings


@unittest.skipUnless(os.environ.get("C2_LIVE") == "1", "requires c2scope, MSVC and the game")
class CarTaskTests(unittest.TestCase):
    def setUp(self):
        self.enterContext(patch.object(sys, "path", [str(Path(__file__).resolve().parents[1]), *sys.path]))
        self.enterContext(warnings.catch_warnings())
        warnings.filterwarnings("ignore", category=ResourceWarning, module="^(match|stackmap)$")
        import c2
        self.c2 = c2
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory(dir=Path(c2.M.ROOT, "build"))))
        self.enterContext(patch.object(c2, "OUT", str(self.root / "trace")))
        self.report = self.root / "result.json"

    def test_ehmap(self):
        for caller, factory, cases, calls in [
            (0x666370, 0x665650, [0xca, 0xca, 0x2cc, 0x2cf], []),
            # Driver and passenger call the same constructor. Base 1 is a weaker alternative to 0.
            (0x65a070, 0x651fd0, [0xd6, 0xd6, 0x2c1, 0x2c5], [0x65a2c1]),
            (0x666580, 0x665650, [0x330], []),
        ]:
            with self.subTest(caller=hex(caller)):
                self.assertEqual(self.c2.one(caller, "ehmap", ["--json", str(self.report)]), 0)
                data, = json.loads(self.report.read_text())["factories"]
                self.assertEqual(data["entry"], factory)
                self.assertEqual(data["direct_calls"], calls)
                if caller == 0x65a070:
                    self.assertEqual([(g["base"], g["support"], g["alternatives"])
                                      for g in data["groups"][:2]], [(0, 2, [1]), (1, 1, [0])])
                self.assertEqual([{n for h in g["hits"] for n in h["cases"]} for g in data["groups"]],
                                 [{n} for n in cases])

    def replay(self, addr, command, before, after, count, *options):
        import stackmap as sm
        import relocs
        src, target, prefix = sm.find(addr)
        text = Path(src).read_text()
        start = text.index(f"// 0x{addr:x}\n")
        end = text.index("\n}", start)
        body = text[start:end]
        self.assertIn(before, body)
        draft = text[:start] + body.replace(before, after) + text[end:]
        near = self.root / Path(src).name
        near.write_text(draft)
        out = self.root / "candidates"
        args = [command, "--src", str(near), "--top", "1", "--out", str(out), "--json", str(self.report)]
        self.assertEqual(self.c2.one(addr, "realize", [*args, *options]), 0)
        self.assertEqual(near.read_text(), draft)
        report = json.loads(self.report.read_text())
        self.assertGreater(report["baseline"]["bdiff"], 0)
        best = report["variants"][0]
        self.assertEqual((best["bdiff"], best["rdiff"]), (0, 0))
        candidate = Path(best["path"])
        self.assertTrue(candidate.resolve().is_relative_to(out.resolve()))

        def stock(path):
            obj = self.root / "stock.obj"
            m = self.c2.M
            parsed, messages = m.compile_unit(str(path), m.DEFAULT_FLAGS, obj=str(obj))
            self.assertIsNotNone(parsed, messages)
            result = m.extract(addr, parsed, target, prefix, sm.EXE)
            self.assertNotIsInstance(result, str)
            ours, theirs, _, fn = result
            self.assertEqual(ours, theirs)
            symbols = relocs.obj_symbols(obj.read_bytes())
            section = parsed[0][fn["sec"] - 1]
            return sorted((off - fn["value"], kind, symbols[idx]["name"], section["data"][off:off+4])
                          for off, idx, kind in section["rels"]
                          if fn["value"] <= off < fn["value"] + len(ours))

        # Count direct COFF records. relocs.py also follows references in EH data.
        refs = stock(candidate)
        self.assertEqual(len(refs), count)
        self.assertEqual(refs, stock(src))

    def test_accessors(self):
        self.replay(0x41cf20, "try-accessors", "->GetIntelligence()->ClearTasks", "->m_intelligence->ClearTasks",
                    49, "--getters", str(Path(self.c2.M.ROOT, "src/Entity/Ped/Ped.h")))

    def test_scopes(self):
        self.replay(0x60f140, "try-scopes", """    if (ClearPath_60f(pos, pos + dir)) {
        CVector ahead = dir * 3.0f + pos;
        bool found = false;
        float drop = ahead.z - GroundZ(ahead.x, ahead.y, ahead.z, &found, 0);
        if (found && drop < 3.0f)
            return true;
    }""", """    if (!ClearPath_60f(pos, pos + dir))
        return false;
    bool found = false;
    CVector ahead = dir * 3.0f + pos;
    float drop = ahead.z - GroundZ(ahead.x, ahead.y, ahead.z, &found, 0);
    if (found && drop < 3.0f)
        return true;""", 16)
