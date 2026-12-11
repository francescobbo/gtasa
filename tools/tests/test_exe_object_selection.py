"""Link small COFF fixtures to check selection and initializer relocation behavior."""

from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "exe"))
import build
from object_selection import LNK_REMOVE, order_initializers, select_comdats

HAVE_LINKER = bool(shutil.which("wine") and (Path(build.ROOT) / "msvc/bin/link.exe").is_file())


def selection(coff, section, kind, parent=0):
    row = list(coff.syms[section - 1])
    # These fixtures add all sections before function symbols.
    aux = bytearray(row[-1])
    struct.pack_into("<H", aux, 12, parent)
    aux[14] = kind
    row[-1] = bytes(aux)
    coff.syms[section - 1] = tuple(row)


class ObjectSelectionTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.info = {}

    def save(self, name, co):
        obj = self.root / (name + ".obj")
        co.write(str(obj))
        self.info[str(obj)] = build.obj_info(str(obj))
        return name + ".cpp", str(obj)

    def link(self, objects):
        exe, mapfile = self.root / "test.exe", self.root / "test.map"
        result = subprocess.run([build.LINK, "/nologo", "/NODEFAULTLIB", "/ENTRY:entry",
                                 "/SUBSYSTEM:CONSOLE", "/SAFESEH:NO", "/OPT:NOREF", "/IGNORE:4210",
                                 "/OUT:" + build.win(str(exe)), "/MAP:" + build.win(str(mapfile)),
                                 *[build.win(o) for _, o in objects]], capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("warning LNK", result.stdout)
        self.map = mapfile.read_text()
        return exe.read_bytes()

    def address(self, name):
        hit = re.search(r"^\s+[0-9a-f]+:[0-9a-f]+\s+" + re.escape(name) +
                        r"\s+([0-9a-f]+)\b", self.map, re.M | re.I)
        self.assertIsNotNone(hit, name + " missing from map")
        return int(hit[1], 16)

    @unittest.skipUnless(HAVE_LINKER, "MSVC linker under Wine required")
    def test_owner_wins_even_when_later_and_associated_sections_are_removed(self):
        wrong = build.Coff()
        fn = wrong.section(".text$mn", b"\xb8\x0b\0\0\0\xc3", 0x60501020)
        eh = wrong.section(".xdata", bytes(4), 0x40301040)
        chained = wrong.section(".pdata", bytes(4), 0x40301040)
        entry = wrong.section(".text", b"\xe8\0\0\0\0\xc3", 0x60500020)
        selection(wrong, fn, 2)
        selection(wrong, eh, 5, fn)
        selection(wrong, chained, 5, eh)
        wrong.define("_Pick", fn, 0, func=True)
        wrong.define("_entry", entry, 0, func=True)
        wrong.reloc(entry, 1, "_Pick", build.REL32)
        wrong.reloc(eh, 0, "_MustNotSurvive", build.DIR32)
        wrong.reloc(chained, 0, "_NorThis", build.DIR32)
        right = build.Coff()
        sec = right.section(".text$mn", b"\xb8\x16\0\0\0\xc3", 0x60501020)
        selection(right, sec, 2)
        right.define("_Pick", sec, 0, func=True)
        objects = [self.save("first", wrong), self.save("owner", right)]
        selected, report = select_comdats(objects, self.info, [(0x401000, "owner.cpp", "_Pick", None)],
                                          str(self.root / "selected"), build.obj_info, self.fail)
        self.assertEqual(len(report), 1)
        data, sections, symbols = self.info[selected[0][1]]
        flags = build.relocs.sec_flags(data)
        self.assertTrue(all(flags[s - 1] & LNK_REMOVE for s in (fn, eh, chained)))
        self.assertEqual(next(s for s in symbols.values() if s["name"] == "_Pick")["sec"], 0)
        exe = self.link(selected)
        address = self.address("_Pick")
        self.assertEqual(build.match.exe_bytes(exe, address, 6), b"\xb8\x16\0\0\0\xc3")
        caller = self.address("_entry")
        displacement = struct.unpack("<i", build.match.exe_bytes(exe, caller + 1, 4))[0]
        self.assertEqual(caller + 5 + displacement, address)

    def initializer(self, name):
        co = build.Coff()
        code = co.section(".text$yc", b"\xc3", 0x60500020)
        table = co.section(".CRT$XCU", bytes(4), 0x40300040)
        symbol = "??__E" + name + "@@YAXXZ"
        index = co._sym(symbol, symbol, 0, code, 0x20, 3)
        co.secs[table - 1]["relocs"].append((0, index, build.DIR32))
        return co, symbol

    @unittest.skipUnless(HAVE_LINKER, "MSVC linker under Wine required")
    def test_original_table_order_replaces_object_order_without_duplicates(self):
        first, a = self.initializer("A")
        second, b = self.initializer("B")
        objects = [self.save("a", first), self.save("b", second)]
        native = [0x402000, 0x401000]
        patched, exports = order_initializers(objects, self.info,
                                              [(0x401000, "a.cpp", a, None), (0x402000, "b.cpp", b, None)],
                                              native, str(self.root / "init"), build.obj_info)
        for _, obj in patched:
            data, secs, _ = self.info[obj]
            flags = build.relocs.sec_flags(data)
            self.assertFalse(any(s["name"] == ".CRT$XCU" and not f & LNK_REMOVE
                                 for s, f in zip(secs, flags)))
        co = build.Coff()
        table = co.section(".CRT$XCU", bytes(8), 0x40300040)
        code = co.section(".text", b"\xc3", 0x60500020)
        co.define("_entry", code, 0, func=True)
        co.define("_Table", table, 0)
        for i, addr in enumerate(native):
            co.reloc(table, i * 4, exports[addr], build.DIR32)
        exe = self.link(patched + [self.save("table", co)])
        actual = struct.unpack("<II", build.match.exe_bytes(exe, self.address("_Table"), 8))
        self.assertEqual(actual, tuple(self.address(exports[a]) for a in native))
        self.assertEqual(len(re.findall(r"\.CRT\$XCU\s+DATA", self.map)), 1)
        order = [(a, exports[a]) for a in native]
        result = build.verify_linked_layout(str(self.root / "test.exe"), str(self.root / "test.map"), [], order)
        self.assertEqual(result["initializer_entries"], 2)
        with self.assertRaisesRegex(ValueError, "initializer #0"):
            build.verify_linked_layout(str(self.root / "test.exe"), str(self.root / "test.map"), [], order[::-1])

    def test_unmapped_initializer_is_not_silently_removed_or_run_early(self):
        co, _ = self.initializer("Unknown")
        objects = [self.save("unknown", co)]
        with self.assertRaisesRegex(ValueError, "unmapped .CRT\\$XCU"):
            order_initializers(objects, self.info, [], [0x401000], str(self.root / "init"), build.obj_info)

    def test_pinned_symbol_without_a_relocation_still_needs_a_definition(self):
        co = build.Coff()
        co.extern("_Pinned")
        objects = [self.save("pinned", co)]
        defined, undefined, calls = build.symbol_usage([objects[0][1]], self.info)
        self.assertNotIn("_Pinned", defined)
        self.assertEqual(undefined["_Pinned"], {objects[0][1]})
        self.assertNotIn("_Pinned", calls)


if __name__ == "__main__":
    unittest.main()
