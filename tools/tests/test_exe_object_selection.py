"""Link small COFF fixtures to check which definition of a function the exe gets."""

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
import original
from object_selection import LNK_REMOVE, select_comdats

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
        wrong.reloc(entry, 1, "_Pick", original.REL32)
        wrong.reloc(eh, 0, "_MustNotSurvive", original.DIR32)
        wrong.reloc(chained, 0, "_NorThis", original.DIR32)
        right = build.Coff()
        sec = right.section(".text$mn", b"\xb8\x16\0\0\0\xc3", 0x60501020)
        selection(right, sec, 2)
        right.define("_Pick", sec, 0, func=True)
        objects = [self.save("first", wrong), self.save("owner", right)]
        selected = select_comdats(objects, self.info, [(0x401000, "owner.cpp", "_Pick", None)],
                                  str(self.root / "selected"), self.fail)
        data, sections, symbols = build.obj_info(selected[0][1])
        flags = build.relocs.sec_flags(data)
        self.assertTrue(all(flags[s - 1] & LNK_REMOVE for s in (fn, eh, chained)))
        self.assertEqual(next(s for s in symbols.values() if s["name"] == "_Pick")["sec"], 0)
        exe = self.link(selected)
        address = self.address("_Pick")
        self.assertEqual(build.match.exe_bytes(exe, address, 6), b"\xb8\x16\0\0\0\xc3")
        caller = self.address("_entry")
        displacement = struct.unpack("<i", build.match.exe_bytes(exe, caller + 1, 4))[0]
        self.assertEqual(caller + 5 + displacement, address)

    @unittest.skipUnless(HAVE_LINKER, "MSVC linker under Wine required")
    def test_normal_definition_replaces_an_inline_copy(self):
        inline = build.Coff()
        fn = inline.section(".text$mn", b"\xb8\x0b\0\0\0\xc3", 0x60501020)
        entry = inline.section(".text", b"\xe8\0\0\0\0\xc3", 0x60500020)
        selection(inline, fn, 2)
        inline.define("_Pick", fn, 0, func=True)
        inline.define("_entry", entry, 0, func=True)
        inline.reloc(entry, 1, "_Pick", original.REL32)
        normal = build.Coff()
        sec = normal.section(".text$mn", b"\xb8\x16\0\0\0\xc3", 0x60501020)
        selection(normal, sec, 1)  # IMAGE_COMDAT_SELECT_NODUPLICATES, what /Gy makes of a normal function
        normal.define("_Pick", sec, 0, func=True)
        objects = [self.save("inline", inline), self.save("normal", normal)]
        exe = self.link(select_comdats(objects, self.info, [(0x401000, "normal.cpp", "_Pick", None)],
                                       str(self.root / "selected"), self.fail))
        self.assertEqual(build.match.exe_bytes(exe, self.address("_Pick"), 6), b"\xb8\x16\0\0\0\xc3")

    def test_two_normal_definitions_stay_for_the_linker_to_report(self):
        objects = []
        for name in ("a", "b"):
            co = build.Coff()
            sec = co.section(".text$mn", b"\xc3", 0x60501020)
            selection(co, sec, 1)
            co.define("_Pick", sec, 0, func=True)
            objects.append(self.save(name, co))
        kept = select_comdats(objects, self.info, [(0x401000, "a.cpp", "_Pick", None)],
                              str(self.root / "selected"), self.fail)
        self.assertEqual(kept, objects)


if __name__ == "__main__":
    unittest.main()
