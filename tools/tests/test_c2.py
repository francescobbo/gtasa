"""Wrapper tests without Wine, GTA or a c2scope installation."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2


class C2Tests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        tools = self.root / "tools"
        (tools / "invert").mkdir(parents=True)
        (tools / "invert" / "example.py").touch()
        self.out = self.root / "out" / "1234"
        self.out.mkdir(parents=True)
        for key, value in (("C2", str(self.root)), ("OUT", str(self.out.parent))):
            p = patch.object(c2, key, value)
            p.start()
            self.addCleanup(p.stop)

    def test_native_discovery_and_exit_code(self):
        with patch.object(subprocess, "call", return_value=7) as invoke:
            args = ["--c2", "13.10", "two words", "--", "/O2"]
            self.assertEqual(c2.native("tools/invert/example.py", args), 7)
            self.assertEqual(invoke.call_args.args[0], [
                "uv", "run", "python", str(self.root / "tools/invert/example.py"), *args])
            self.assertIsNone(invoke.call_args.kwargs["env"])
            self.assertEqual(invoke.call_args.kwargs["cwd"], str(self.root))
            with self.assertRaises(SystemExit):
                c2.native("../example", [])
            with self.assertRaises(SystemExit):
                c2.native("rasim", [])
            invoke.assert_called_once()

    def test_missing_local_tool(self):
        with self.assertRaisesRegex(SystemExit, "x87vals.py.*C2SCOPE"):
            c2.bridge("x87vals", "orig.s")

    def test_raw_lazy_tokens(self):
        with patch.object(c2, "resolve") as resolve, patch.object(c2, "native") as call:
            c2.one(0x1234, "raw", ["rasim", "check", "@regs", "@va", "x@src"])
            resolve.assert_not_called()
            self.assertEqual(call.call_args.args[1], ["check", str(self.out / "rsnap.json"), "1234", "x@src"])
            resolve.return_value = ("unit.cpp", "?name")
            c2.one(0x1234, "raw", ["--src", "some file.cpp", "sample", "@src", "@func", "--", "@flags"])
            resolve.assert_called_once_with(0x1234, str(Path("some file.cpp").absolute()), None)
            self.assertEqual(call.call_args.args[1], ["unit.cpp", "?name", "--", *c2.FLAGS])

    def test_snapshot_choice(self):
        with patch.object(c2, "resolve") as resolve, patch.object(c2, "c2run") as call:
            (self.out / "rsnap.json").touch()
            (self.out / "scratch.json").touch()
            for sub in ("blocks", "order", "need", "pieces", "check", "fold", "regs"):
                c2.one(0x1234, "rasim", [sub, "--pass", "4"])
                call.assert_called_with("rasim", sub, str(self.out / "rsnap.json"), "--pass", "4")
            c2.one(0x1234, "rasim", ["scratch", "--target", "--top", "2"])
            call.assert_called_with("rasim", "scratch", str(self.out / "scratch.json"),
                                    "--target", str(self.out / "scratch_target.json"), "--top", "2")
            with self.assertRaises(SystemExit):
                c2.one(0x1234, "rasim", ["check", "--snap", "other.json", "--fresh"])
            resolve.assert_not_called()

    def test_slot_replay_requires_matching_listing(self):
        with patch.object(c2, "resolve") as resolve, patch.object(c2, "bridge") as call:
            with self.assertRaises(SystemExit):
                c2.one(0x1234, "solve", ["slots", "--snap", "my.json"])
            c2.one(0x1234, "solve", ["slots", "--snap", "my.json", "--asm", "my.asm"])
            call.assert_called_with("slots", str(Path("my.json").absolute()), "--asm",
                                    str(Path("my.asm").absolute()), "--image", c2.EXE, "--va", "1234")
            resolve.assert_not_called()

    def test_source_flags_and_paths(self):
        with patch.object(c2, "resolve", return_value=("u.cpp", "?F")) as resolve, \
                patch.object(c2, "orig_s", return_value="orig.s"), patch.object(c2, "c2run") as call:
            c2.one(0x1234, "fpp", ["--at-orig", "1238", "--diff", "other.cpp", "--src", "base.cpp"])
            resolve.assert_called_once_with(0x1234, str(Path("base.cpp").absolute()))
            call.assert_called_with("c2fpp", "u.cpp", "--func", "?F", "--orig", "1234", "--exe",
                                    c2.EXE, "--at-orig", "1238", "--diff", str(Path("other.cpp").absolute()),
                                    "--", *c2.FLAGS)
            c2.one(0x1234, "il", ["--diff", "PassA,PassB"])
            self.assertIn("PassA,PassB", call.call_args.args)
            for mode in ("schedwant", "force", "icount", "regroles"):
                c2.one(0x1234, mode, [])
                self.assertEqual(call.call_args.args[4:8], ("--asm-vs", "orig.s", "--asm-func", "?F"))
            c2.one(0x1234, "schedwant", ["--want-lex", "3,2,1"])
            self.assertNotIn("--asm-vs", call.call_args.args)

    def test_inline_event_filter(self):
        output = " 1 read inlinee ABC#1 (call line 3)\n 2 splice XYZ#1 (call line 7)\n 3 alloc ABC\n"
        with patch.object(c2, "resolve", return_value=("u.cpp", "?F")), redirect_stdout(StringIO()) as text, \
                patch.object(c2, "c2run", return_value=subprocess.CompletedProcess([], 0, output, "")):
            self.assertEqual(c2.one(0x1234, "inline", ["--callee", "ABC"]), 0)
            self.assertIn("read inlinee ABC", text.getvalue())
            self.assertNotIn("XYZ", text.getvalue())
            self.assertNotIn("alloc", text.getvalue())


if __name__ == "__main__":
    unittest.main()
