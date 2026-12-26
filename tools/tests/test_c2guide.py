"""Diagnostic discovery needs neither a traced compiler nor the executable."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2
import c2guide


class GuideTests(unittest.TestCase):
    def cli(self, *args):
        with patch.object(sys, "argv", ["c2.py", *args]), redirect_stdout(StringIO()) as out:
            c2.main()
            return out.getvalue()

    def test_discovery(self):
        self.assertIn("find stack", self.cli("--help"))
        self.assertIn("lod-why", self.cli("--help-all"))
        for terms, command, evidence in [
            ("scratch EAX", "realize why-scratch", "cursor"),
            ("stack offset", "slots --explain-target", "use counts"),
            ("loadcse", "loadcse", "REUSED"),
            ("x87 multiple", "--joint", "aligned_hits"),
        ]:
            result = self.cli("find", *terms.split())
            self.assertIn(command, result)
            self.assertIn(evidence, result)
        with self.assertRaisesRegex(SystemExit, "No diagnostic"):
            self.cli("find", "no-such-command")

    def test_address_alone(self):
        with patch.dict(sys.modules, {"score": unittest.mock.Mock()}) as modules:
            self.cli("0x421d10")
            modules["score"].diagnose.assert_called_once_with(0x421d10)

    def test_memory_test_before_register_noise(self):
        diffs = [("unaligned", "cmp    DWORD PTR [ecx+0x14],0x0", ""),
                 ("extra", "", "mov    eax,DWORD PTR [ecx+0x14]"),
                 ("gp-scratch", "mov edx,eax", "mov ecx,eax")]
        self.assertEqual(next(c2guide.suggest(0x421d10, diffs))[1], "python3 -I tools/c2.py 421d10 loadcse")

    def test_routes(self):
        self.assertEqual(list(c2guide.suggest(1, [])), [])
        for kind, a, b, command in [
            ("gp-scratch", "lea eax,[ebp-0x4]", "lea ecx,[ebp-0x4]", "realize why-scratch"),
            ("gp-scratch", "mov eax,ecx", "mov edx,ecx", "scratch --brief"),
            ("gp-callee", "mov esi,edi", "mov edi,esi", "try-regs --top 1 --out build/candidates/abc"),
            ("slot", "fld [ebp-0x4]", "fld [ebp-0x8]", "slots --explain-target"),
            ("other", "fld [eax+0x4]", "fld [eax+0x8]", "fields"),
            ("extra", "", "call T", "inline"),
            ("extra", "", "fld1", "try-constants"),
        ]:
            with self.subTest(command=command):
                first = next(c2guide.suggest(0xabc, [(kind, a, b)]))[1]
                self.assertIn(command, first)

    def test_followped_priorities(self):
        slots = [("other", "sub esp,0x6c", "sub esp,0x78"), ("slot", "fld [ebp-0x40]", "fld [ebp-0x6c]")]
        self.assertIn("try-lifetimes", next(c2guide.suggest(1, slots))[1])
        regs = [("gp-callee", "mov edi,ecx", "mov esi,ecx")] * 5
        gaps = [("extra", "", "mov esi,0x1"), ("unaligned", "cmp eax,0x1", "")]
        self.assertIn("try-regs", next(c2guide.suggest(1, regs + gaps))[1])
        swap = [("other", "fld [edi]", "fld [ebp-0x40]"), ("other", "fadd [ebp-0x40]", "fadd [edi]")]
        self.assertIn("--at 530b41", list(c2guide.suggest(1, swap, 0x530b41))[1][1])
        self.assertIn("--combine", list(c2guide.suggest(1, swap * 2))[1][1])
