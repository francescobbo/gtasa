"""Exercise cast lint rules with the same 32-bit type model as the compile db."""
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import castlint


class SentinelWidthTests(unittest.TestCase):
    def test_direct_uses(self):
        source = """\
typedef int intptr_t;
typedef unsigned uintptr_t;
typedef unsigned size_t;
typedef unsigned long DWORD;
typedef long LONG;
typedef uintptr_t Handle;
typedef DWORD Color;
void player(int);
void handle(Handle);
intptr_t test(long n, size_t count, Handle h) {
    player(0xffffffff);
    handle(0xffffffff); // warn
    long a = (0XFFFFFFFFu); // warn
    unsigned long b = 0xffffffffUL; // warn
    h = 0xffffffff; // warn
    bool eq = count == 0xffffffff; // warn
    bool ne = 0xffffffff != n; // warn
    bool gt = h > 0xffffffff; // warn
    void* p = reinterpret_cast<void*>(0xffffffff); // warn
    long c = (intptr_t)0xffffffff; // warn
    auto d = static_cast<size_t>(0xffffffff); // warn
    unsigned u = 0xffffffff;
    Color color = 0xffffffff;
    LONG fixed = 0xffffffff;
    long long wide = 0xffffffff;
    long mask = n & 0xffffffff;
    long sign = (int)0xffffffff;
    handle(-1);
    bool same = u == 0xffffffff;
    return 0xffffffff; // warn
}
"""
        with tempfile.TemporaryDirectory() as tmp, patch.object(castlint, "ROOT", tmp):
            path = Path(tmp, "test.cpp")
            path.write_text(source)
            results = castlint.scan({"arguments": ["clang++", "--target=i686-pc-windows-msvc", str(path)]})
        self.assertFalse([r for r in results if r[0] == "ERROR"], results)
        expected = [n for n, line in enumerate(source.splitlines(), 1) if "// warn" in line]
        self.assertEqual([r[2] for r in results if r[0] == "sentinel-width"], expected, results)


class ConstructorOverloadTests(unittest.TestCase):
    def test_record_pointer_overloads(self):
        source = """\
struct Position {};
struct Entity {};
struct Ped : Position, Entity {};
struct Unknown;
typedef Position Point;
struct Face {
    Face(Entity*, float);
    Face(Position*, float);
    Face(Ped*, float);
    Face(Unknown*, float);
};
struct Different { Different(Entity*, float); Different(Position*, int); };
struct Hidden { Hidden(Entity*); private: Hidden(Position*); };
struct Deleted { Deleted(Entity*); Deleted(Position*) = delete; };
struct Second { Second(int, Entity*); Second(int, Position*); };
void test(Point* pos, Ped* ped, Unknown* unknown, void* raw) {
    new Face((Entity*)pos, 1.0f); // warn
    Second s(1, reinterpret_cast<Entity*>(pos)); // warn
    Face a(pos, 1.0f);
    Face b((Entity*)0, 1.0f);
    Face c((Entity*)ped, 1.0f);
    Face d((Entity*)unknown, 1.0f);
    Face e((Entity*)raw, 1.0f);
    Different f((Entity*)pos, 1.0f);
    Hidden g((Entity*)pos);
    Deleted h((Entity*)pos);
}
"""
        with tempfile.TemporaryDirectory() as tmp, patch.object(castlint, "ROOT", tmp):
            path = Path(tmp, "test.cpp")
            path.write_text(source)
            results = castlint.scan({"arguments": ["clang++", "--target=i686-pc-windows-msvc", str(path)]})
        self.assertFalse([r for r in results if r[0] == "ERROR"], results)
        expected = [n for n, line in enumerate(source.splitlines(), 1) if "// warn" in line]
        self.assertEqual([r[2] for r in results if r[0] == "ctor-overload"], expected, results)


if __name__ == "__main__":
    unittest.main()
