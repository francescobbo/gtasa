"""Wrapper tests without Wine, GTA or a c2scope installation."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import Mock, patch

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
            c2.one(0x1234, "copies", ["--name", "vec", "--at", "1238", "--json", "copies.json"])
            call.assert_called_with("c2copy", "u.cpp", "--func", "?F", "--asm-vs", "orig.s",
                                    "--name", "vec", "--at", "1238", "--json",
                                    str(Path("copies.json").absolute()), "--", *c2.FLAGS)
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

    def test_field_provenance(self):
        with patch.object(c2, "resolve", return_value=("u.cpp", "?F")), \
                patch.object(c2, "orig_s", return_value="orig.s"), patch.object(c2, "c2run") as call:
            c2.one(0x1234, "fields", ["--at", "1238", "--bundle", "trace.json", "--json=field.json"])
            call.assert_called_once_with("c2fields", "u.cpp", "--func", "?F", "--asm-vs", "orig.s",
                                         "--at", "1238", "--bundle", str(Path("trace.json").absolute()),
                                         "--json=" + str(Path("field.json").absolute()), "--", *c2.FLAGS)

    def test_ehmap_originals(self):
        annotations = [(0x1200, "a.cpp", None, "?CreateSubTask@Car@@"),
                       (0x1234, "b.cpp", "?Start@Car@@QAEXXZ", None),
                       (0x1250, "b.cpp", None, "?CreateSubTask@Bike@@")]
        with patch.object(c2.M, "annotations", return_value=annotations), \
                patch.object(c2, "orig_s", side_effect=lambda addr, d: f"{addr:x}.s"), \
                patch.object(c2, "c2run") as call, patch.object(c2, "resolve") as compile_src:
            c2.one(0x1234, "ehmap", ["--json", "states.json"])
            call.assert_called_with("ehmap", "1234.s", "--factory", "1200.s",
                                    "--json", str(Path("states.json").absolute()))
            c2.one(0x1234, "ehmap", ["--factory", "0x1250", "--factory=1200"])
            call.assert_called_with("ehmap", "1234.s", "--factory", "1250.s", "--factory", "1200.s")
            c2.one(0x1200, "ehmap", [])
            call.assert_called_with("ehmap", "1200.s")
            with self.assertRaisesRegex(SystemExit, "hexadecimal"):
                c2.one(0x1234, "ehmap", ["--factory", "wrong"])
            compile_src.assert_not_called()

    def test_source_tools(self):
        src = str(Path("near.cpp").absolute())
        for sub in ("try-regs", "try-constants", "try-lifetimes", "try-scopes", "try-accessors"):
            with self.subTest(sub=sub), patch.object(c2, "resolve", return_value=(src, "?F")) as resolve, \
                    patch.object(c2, "orig_s", return_value="orig.s"), patch.object(c2, "c2run") as call:
                c2.one(0x530790, "realize", [sub, "--help"])
                call.assert_called_once_with("realize", sub, "--help")
                resolve.assert_not_called()
                call.return_value = 7
                args = [sub, "--src", "near.cpp", "--dry-run", "--top", "2",
                        "--out", "my dir", "--json=result.json"]
                self.assertEqual(c2.one(0x530790, "realize", args), 7)
                resolve.assert_called_once_with(0x530790, src)
                call.assert_called_with("realize", sub, src, "--func", "?F", "--asm-vs", "orig.s",
                                        "--dry-run", "--top", "2", "--out", str(Path("my dir").absolute()),
                                        "--json=" + str(Path("result.json").absolute()), "--", *c2.FLAGS)

    def test_allocation_and_rounding_diagnostics(self):
        src = str(self.root / "MenuPages.cpp")
        img = ["--image", c2.EXE, "--va", "1234"]
        with patch.object(c2, "resolve", return_value=(src, "?F")) as resolve, patch.object(c2, "c2run") as call:
            c2.one(0x1234, "imm-why", ["--src", src, "--value", "0x2b", "--json", "why.json"])
            resolve.assert_called_once_with(0x1234, src)
            call.assert_called_with("immwhy", src, "--func", "?F", "--value", "0x2b", "--json",
                                    str(Path("why.json").absolute()), "--", *c2.FLAGS)
            c2.one(0x1234, "slots", ["--explain-target"])
            call.assert_called_with("c2trace.py", "slots", src, "--func", "?F", *img, "--export",
                                    str(self.out / "snap.json"), "--explain-target", "--", *c2.FLAGS)
            c2.one(0x1234, "x87round", ["--why-unpaired"])
            call.assert_called_with("x87round", src, "--func", "?F", *img, "--why-unpaired", "--", *c2.FLAGS)

    def test_try_x87(self):
        src = str(self.root / "Camera.cpp")
        with patch.object(c2, "resolve", return_value=(src, "?Process@CCamera@@QAEXXZ")) as resolve, \
                patch.object(c2, "orig_s", return_value="orig.s"), patch.object(c2, "c2run") as call:
            c2.one(0x5397c0, "realize", ["try-x87", "--help"])
            call.assert_called_once_with("realize", "try-x87", "--help")
            resolve.assert_not_called()
            c2.one(0x5397c0, "realize", ["try-x87", "--pools", "--at", "53a1ce", "--src", src,
                                         "--bundle", "trace.json", "--out", "variants", "--json=result.json"])
            resolve.assert_called_once_with(0x5397c0, src)
            call.assert_called_with("realize", "try-x87", src, "--func", "?Process@CCamera@@QAEXXZ",
                                    "--asm-vs", "orig.s", "--pools", "--at", "53a1ce",
                                    "--bundle", str(Path("trace.json").absolute()),
                                    "--out", str(Path("variants").absolute()),
                                    "--json=" + str(Path("result.json").absolute()), "--", *c2.FLAGS)

    def test_try_x87_getters_path(self):
        for args in [["--inline", "--getters", "include/Matrix.h"], ["--getters=include/Matrix.h"]]:
            c2.paths("realize", args)
            self.assertEqual(args[-1].split("=")[-1], str(Path("include/Matrix.h").absolute()))

    def test_try_x87_android_unit_uses_original_source(self):
        src = str(self.root / "variant.cpp")
        for pc, android, fn in [("BikeControl", "Bike", "?ProcessControl@CBike@@UAEXXZ"),
                                ("Camera", "Camera", "?Process@CCamera@@UAEXXZ")]:
            with self.subTest(pc=pc), patch.object(c2, "resolve", return_value=(src, fn)), \
                    patch.dict(sys.modules, stackmap=Mock(find=Mock(return_value=(pc + ".cpp", None, None)))), \
                    patch("androidlocals.extract", return_value={"locals": []}) as extract, \
                    patch.object(c2, "source_command"):
                c2.one(0x1234, "realize", ["try-x87", "--src", src, "--android-dwarf", "armv7"])
                self.assertEqual(extract.call_args.args[1:], (android, fn))

    def test_scratch_help_without_compile(self):
        with patch.object(c2, "c2run") as call, patch.object(c2, "scratch") as trace:
            c2.one(0x1234, "realize", ["try-scratch", "--help"])
            call.assert_called_once_with("realize", "try-scratch", "--help")
            trace.assert_not_called()

    def test_scratch_provenance_cache(self):
        src = self.root / "Camera.cpp"
        src.touch()
        listing = self.out / "Camera.asm"
        snap = self.out / "scratch.json"
        target = self.out / "scratch_target.json"
        def invoke(tool, *args, **kwargs):
            if tool == "c2scratch.py":
                self.assertTrue(kwargs["capture"])
                for path in (listing, snap, target):
                    path.touch()
                return subprocess.CompletedProcess(args, 0, "phase report", "")
            return 0

        with patch.dict(sys.modules, {"stackmap": None}), patch.object(c2, "EXE", str(src)), \
                patch.object(c2, "resolve", return_value=(str(src), "?F")), \
                patch.object(c2, "orig_s", return_value="orig.s"), patch.object(c2, "c2run", side_effect=invoke) as call:
            args = ["why-scratch", "--src", str(src), "--pick", "398"]
            for extra, expected in (([], 2), ([], 1), (["--fresh"], 2)):
                call.reset_mock()
                c2.one(0x1234, "realize", args + extra)
                self.assertEqual(call.call_count, expected)
                call.assert_called_with("realize", "why-scratch", str(snap), "--target", str(target),
                                        "--src", str(src), "--asm", str(listing), "--asm-vs", "orig.s",
                                        "--pick", "398")
            call.reset_mock()
            c2.one(0x1234, "realize", ["try-scratch", "--src", str(src), "--pick", "398",
                                      "--out", "my variants", "--json=rank.json", "--dry-run"])
            call.assert_called_once_with(
                "realize", "try-scratch", str(snap), "--target", str(target),
                "--src", str(src), "--asm", str(listing), "--asm-vs", "orig.s",
                "--pick", "398", "--out", str(Path("my variants").absolute()),
                "--json=" + str(Path("rank.json").absolute()), "--dry-run", "--", *c2.FLAGS)
            target.unlink()
            call.reset_mock()
            c2.one(0x1234, "realize", args.copy())
            self.assertEqual(call.call_count, 2)


if __name__ == "__main__":
    unittest.main()
