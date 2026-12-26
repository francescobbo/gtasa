"""The extracted library objects, relocated back to their original addresses, are the original's bytes."""
import contextlib, io, os, struct, sys, tempfile, unittest

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(ROOT, "tools"), os.path.join(ROOT, "tools", "exe")]
import extract_libs, match, relocs  # noqa: E402
from original import DIR32, Orig  # noqa: E402


def bss_start(orig):
    start, _, raw = orig.sections[".data"][:3]
    return start + raw


@unittest.skipUnless(os.path.exists(match.EXE), "needs the original executable")
class ExtractLibs(unittest.TestCase):
    def test_relocated_objects_are_the_original(self):
        orig = Orig()
        names = extract_libs.load_names()
        addresses = {}
        for address, known in names.items():
            for symbol in known:
                addresses.setdefault(symbol, set()).add(address)
        for name, lib in extract_libs.LIBS.items():
            with tempfile.TemporaryDirectory() as directory:
                extract_libs.LIB_DIR, saved = directory, extract_libs.LIB_DIR
                try:
                    with contextlib.redirect_stdout(io.StringIO()):
                        extract_libs.extract(orig, name, lib["code"], lib["data"], names)
                finally:
                    extract_libs.LIB_DIR = saved
                data = open(os.path.join(directory, name + ".obj"), "rb").read()
            sections, symbols = match.coff(data)[0], relocs.obj_symbols(data)
            blocks = sorted(lib["code"] + lib["data"])  # the order of their sections; shared constants follow
            base = {n: lo & -extract_libs.ALIGN for n, (lo, _) in enumerate(blocks, 1)}
            checked = 0
            for number, ((lo, hi), section) in enumerate(zip(blocks, sections), 1):
                if lo >= bss_start(orig):
                    continue
                body = bytearray(section["data"])
                for offset, index, kind in section["rels"]:
                    symbol = symbols[index]
                    if symbol["sec"] == 0:  # an outside symbol: its listed address must give the original field
                        there = orig.u32(base[number] + offset) + (0 if kind == DIR32 else base[number] + offset + 4)
                        there = (there - struct.unpack_from("<I", body, offset)[0]) & 0xffffffff
                        self.assertIn(there, addresses[symbol["name"]], symbol["name"])
                        target = there
                    elif symbol["sec"] in base:
                        target = base[symbol["sec"]] + symbol["value"]
                    else:  # a shared constant: its value must be right, not its address
                        there = orig.u32(base[number] + offset)
                        self.assertEqual(sections[symbol["sec"] - 1]["data"][:8], orig.read(there, 8))
                        target = there
                    field = struct.unpack_from("<I", body, offset)[0] + target
                    if kind != DIR32:
                        field -= base[number] + offset + 4
                    struct.pack_into("<I", body, offset, field & 0xffffffff)
                    checked += 1
                self.assertEqual(bytes(body[lo - base[number]:hi - base[number]]), orig.read(lo, hi - lo), hex(lo))
            self.assertGreater(checked, 1000)
            for symbol in symbols.values():  # what our code uses of the library is at its listed address
                if symbol["cls"] == 2 and symbol["sec"] > 0:
                    self.assertIn(base[symbol["sec"]] + symbol["value"], addresses[symbol["name"]], symbol["name"])


if __name__ == "__main__":
    unittest.main()
