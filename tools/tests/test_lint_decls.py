"""Rules decls-top and no-decl-in-source of tools/lint.py."""
import os, sys, unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import lint  # noqa: E402

SRC = r'''#include "a.h"
#define X 1
extern int gA; // 0x100
int F(int);
static int S(void);
CVector gV(0.0f, 1.0f, 0.0f);
void (*gFp)(int);
namespace N {
extern "C" int C(void);
}
struct T { int f() { return 1; } };
CThing::CThing() : m{1} { int y; }
// 0x200
int G() { extern int gIn; return gIn; }
int gLate = 3;
int H();
struct CZone* Find(float* p);
typedef int I;
enum E { A, B };
int gArr[] = {1, 2};
template <class U> U Tm(U u) { return u; }
template void ObjectPool<CPed>::Delete(CPed* p);
using namespace N;
'''.split("\n")


class DeclsTop(unittest.TestCase):
    def test_lines(self):
        got = [ln for ln, _ in lint.check_decls_top("src/x.cpp", SRC)]
        self.assertEqual(got, [15, 16, 17, 18, 19, 20, 23])

    def test_header_exempt(self):
        self.assertEqual(lint.check_decls_top("src/x.h", SRC), [])


class NoDeclInSource(unittest.TestCase):
    def test_lines(self):
        got = [(ln, m.split(" `")[0]) for ln, m in lint.check_no_decl_in_source("src/x.cpp", SRC)]
        self.assertEqual(got, [(3, "extern variable"), (4, "function declaration"), (9, "function declaration"),
                               (14, "extern variable"), (16, "function declaration"), (17, "function declaration")])


if __name__ == "__main__":
    unittest.main()
