"""Regression cases for cinematic camera access on the 32-bit clang target."""
import contextlib
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import castlint
import lint


class LayoutLintTests(unittest.TestCase):
    def setUp(self):
        stack = contextlib.ExitStack()
        self.addCleanup(stack.close)
        root = stack.enter_context(tempfile.TemporaryDirectory())
        stack.enter_context(patch.object(castlint, "ROOT", root))
        self.path = Path(root, "camera.cpp")
        self.entry = {"arguments": ["clang++", "--target=i686-pc-windows-msvc", str(self.path)]}

    def check_rules(self, source, *rules):
        self.path.write_text(source)
        findings = castlint.scan(self.entry)
        self.assertFalse([f for f in findings if f[0] == "ERROR"], findings)
        for rule in rules:
            expected = [n for n, line in enumerate(source.splitlines(), 1) if rule in line]
            self.assertEqual([f[2] for f in findings if f[0] == rule], expected, findings)

    def test_strides_and_offsets(self):
        self.check_rules("""\
typedef int intptr_t;
typedef unsigned uintptr_t;
struct CCam { void* target; char pad[0x234]; };
struct Camera {
    unsigned char active;
    CCam cams[3];
    void test(int i, CCam* p, void* base) {
        CCam* a = (CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->active * 0x238 + 0x174); // literal-sizeof pointer-offset-math
        CCam* b = (CCam*)((uintptr_t)p + i * 0x238); // literal-sizeof pointer-offset-math
        auto c = reinterpret_cast<CCam*>(static_cast<uintptr_t>(i * 0x238 + reinterpret_cast<uintptr_t>(p))); // literal-sizeof pointer-offset-math
        CCam* d = (CCam*)((intptr_t)this - 0x174); // pointer-offset-math
        CCam* e = (CCam*)((uintptr_t)base + i); // pointer-offset-math
        CCam* f = &cams[active];
        CCam* g = (CCam*)(intptr_t)p;
        CCam* h = p + i;
        void* j = (void*)(intptr_t)(i + 1);
        intptr_t distance = (intptr_t)p - (intptr_t)this;
    }
};
""", "literal-sizeof", "pointer-offset-math")

    def test_scalar_index(self):
        self.check_rules("""\
char gbExitCam0;
unsigned SequenceOfCarCams;
struct S { int field; int array[4]; };
void test(int i, S* p, int& ref, int* ptr) {
    char c = (&gbExitCam0)[i]; // scalar-as-array
    int mode = (&SequenceOfCarCams)[1]; // scalar-as-array
    int local;
    (&local)[-1] = 2; // scalar-as-array
    (&p->field)[i] = 3; // scalar-as-array
    int zero = (&local)[0];
    int a = (&p->array[0])[i];
    int b = (&ref)[i];
    int d = (&*ptr)[i];
    int e = p->array[i];
    int f = (*(&p->array))[i];
}
""", "scalar-as-array")

    def test_byte_offset(self):
        lines = [
            'p = (CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->active * 0x238 + 0x174);',
            'p = (char*)object + index * 0x238;',
            'p = (uintptr_t)object + 0x174;',
            'p = (char*)object + index * sizeof(CCam);',
            'p = (char*)object + index; count = n * 4;',
            'p = (char*)object + index; // + 0x10',
            'p = (char*)gScriptSpace + 12;',
        ]
        self.assertEqual([n for n, _ in lint.check_no_byte_offset("camera.cpp", lines)], [1, 2, 3])

    def scoped_run(self, source, entries):
        self.path.write_text(source)
        (self.path.parent / "include").mkdir()
        (self.path.parent / "include/FileRecords32.h").touch()
        db = self.path.with_suffix(".json")
        db.write_text(json.dumps(entries))
        stderr = io.StringIO()
        with patch.object(castlint, "DB", str(db)), patch.object(sys, "argv", ["castlint", str(self.path)]), \
                patch.object(castlint.multiprocessing, "Pool") as pool, contextlib.redirect_stdout(io.StringIO()), \
                contextlib.redirect_stderr(stderr), self.assertRaises(SystemExit) as exit_code:
            pool.return_value.__enter__.return_value.map.side_effect = lambda fn, xs, **kw: list(map(fn, xs))
            castlint.main()
        return exit_code.exception.code, stderr.getvalue()

    def test_scoped_parse_failure(self):
        code, error = self.scoped_run("void f() { missing(); }", [self.entry])
        self.assertEqual(code, 1)
        self.assertIn("camera.cpp:1:", error)

    def test_scoped_missing_unit(self):
        code, _ = self.scoped_run("int x;", [])
        self.assertIn("Missing compile commands", str(code))

    def test_scoped_findings_do_not_check_baseline(self):
        code, _ = self.scoped_run("int x; int f(int i) { return (&x)[i]; }", [self.entry])
        self.assertEqual(code, 0)


if __name__ == "__main__":
    unittest.main()
