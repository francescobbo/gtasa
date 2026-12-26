"""Data differences must not disappear behind pointer masks or guessed extents."""
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import contribcheck as audit
from exe.build import Coff


class Memory:
    base = 0x400000
    sections = {".text": (0, 0, 0, 0, 0), ".reloc": (0, 0, 0, 0, 0)}
    data = b""

    def __init__(self, blocks, sites=(), executable=()):
        self.blocks, self.sites, self.executable = blocks, set(sites), executable

    def read(self, address, size):
        for start, data in self.blocks.items():
            if start <= address and address + size <= start + len(data):
                return data[address - start:address - start + size]
        return None

    def import_at(self, address):
        return None

    def executable_address(self, address):
        return address in self.executable


class ContributionTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()

    def object(self, co, types):
        path = self.root / "unit.obj"
        co.write(str(path))
        unit = audit.Object(str(self.root / "unit.cpp"), path)
        unit.types = {name: dict(name=name, type="fixture", size=size, alignment=4,
                                 file="fixture.cpp", line=1, local_static=False) for name, size in types.items()}
        return unit

    def checker(self, unit, image, addresses, evidence="fixture"):
        return audit.Audit(image, [unit], lambda n: (addresses.get(n), evidence if n in addresses else None), [])

    def test_virtual_zero_fill_does_not_read_adjacent_file_contents(self):
        raw = bytearray(0x220)
        struct.pack_into("<I", raw, 0x3c, 0x80)
        struct.pack_into("<H", raw, 0x86, 1)
        struct.pack_into("<H", raw, 0x94, 0xe0)
        struct.pack_into("<H", raw, 0x98, 0x10b)
        struct.pack_into("<I", raw, 0xb4, 0x400000)
        header = 0x80 + 24 + 0xe0
        raw[header:header + 8] = b".data\0\0\0"
        struct.pack_into("<IIII", raw, header + 8, 12, 0x1000, 4, 0x200)
        raw[0x200:0x210] = b"DATAwrong bytes!"
        path = self.root / "original.exe"
        path.write_bytes(raw)
        image = audit.Image(path)
        self.assertEqual(image.read(0x401000, 12), b"DATA" + bytes(8))
        self.assertIsNone(image.read(0x401008, 8))

    def test_bss_is_zero_storage_not_a_coff_header_slice(self):
        co = Coff()
        section = co.section(".bss", None, 0xc0300080, size=16)
        co.define("_g", section, 0)
        unit = self.object(co, {"_g": 16})
        self.assertEqual(unit.bytes(section, 0, 16), bytes(16))
        rows = self.checker(unit, Memory({0x1000: bytes(16)}), {"_g": 0x1000}).data()
        self.assertEqual(rows[0]["status"], "MATCH")
        self.assertEqual(rows[0]["storage"], "zero")

    def test_trailing_zero_and_padding_differences_are_not_trimmed(self):
        co = Coff()
        section = co.section(".data", bytes(8), 0xc0300040)
        co.define("_g", section, 0)
        unit = self.object(co, {"_g": 8})
        row = self.checker(unit, Memory({0x1000: bytes(7) + b"\x01"}), {"_g": 0x1000}).data()[0]
        self.assertEqual(row["status"], "MISMATCH")
        self.assertEqual(row["issues"][0]["offsets"], [7])

    def test_pointer_targets_are_checked_instead_of_masked(self):
        co = Coff()
        section = co.section(".data", bytes(4), 0xc0300040)
        co.define("_pointer", section, 0)
        co.reloc(section, 0, "_target", audit.DIR32)
        unit = self.object(co, {"_pointer": 4})
        image = Memory({0x1000: struct.pack("<I", 0x3000)}, [0x1000])
        row = self.checker(unit, image, {"_pointer": 0x1000, "_target": 0x2000}).data()[0]
        self.assertEqual(row["status"], "MISMATCH")
        self.assertTrue(any(x["reason"] == "pointer target differs" for x in row["issues"]))

    def test_globals_in_one_section_need_not_be_contiguous_in_original(self):
        co = Coff()
        section = co.section(".data", bytes(4) + struct.pack("<I", 5), 0xc0300040)
        co.define("_a", section, 0)
        co.define("_b", section, 4)
        co.reloc(section, 0, "_b", audit.DIR32)
        unit = self.object(co, {"_a": 4, "_b": 4})
        image = Memory({0x1000: struct.pack("<I", 0x2000), 0x2000: struct.pack("<I", 5)}, [0x1000])
        rows = self.checker(unit, image, {"_a": 0x1000, "_b": 0x2000}).data()
        self.assertEqual([r["status"] for r in rows], ["MATCH", "MATCH"])

    def test_matching_integer_bytes_do_not_replace_a_native_pointer_relocation(self):
        co = Coff()
        section = co.section(".data", struct.pack("<I", 0x2000), 0xc0300040)
        co.define("_g", section, 0)
        unit = self.object(co, {"_g": 4})
        row = self.checker(unit, Memory({0x1000: struct.pack("<I", 0x2000)}, [0x1000]), {"_g": 0x1000}).data()[0]
        self.assertEqual(row["status"], "MISMATCH")
        self.assertIn("native relocation missing", row["issues"][0]["reason"])

    def test_unresolved_pointer_is_unknown_not_content_equivalent(self):
        co = Coff()
        section = co.section(".data", bytes(4), 0xc0300040)
        co.define("_g", section, 0)
        co.reloc(section, 0, "_unknown", audit.DIR32)
        unit = self.object(co, {"_g": 4})
        row = self.checker(unit, Memory({0x1000: struct.pack("<I", 0x2000)}, [0x1000]), {"_g": 0x1000}).data()[0]
        self.assertEqual(row["status"], "UNKNOWN")

    def test_equal_string_contents_do_not_prove_native_identity(self):
        co = Coff()
        section = co.section(".data", bytes(4), 0xc0300040)
        literal = co.section(".rdata", b"abc\0", 0x40301040)
        row = list(co.syms[literal - 1])
        aux = bytearray(row[-1])
        aux[14] = 2
        row[-1] = bytes(aux)
        co.syms[literal - 1] = tuple(row)
        co.define("_g", section, 0)
        co.define("??_C@literal", literal, 0)
        co.reloc(section, 0, "??_C@literal", audit.DIR32)
        unit = self.object(co, {"_g": 4})
        image = Memory({0x1000: struct.pack("<I", 0x2000), 0x2000: b"abc\0"}, [0x1000])
        checker = self.checker(unit, image, {"_g": 0x1000})
        data = checker.data()
        row = data[0]
        self.assertEqual(row["status"], "EQUIVALENT")
        contribution = next(r for r in checker.contributions(data) if r["section"] == literal)
        self.assertEqual(contribution["content_checks"][0]["status"], "MATCH")
        self.assertEqual(contribution["content_checks"][0]["native_base"], "0x2000")

    def test_extent_conflicts_are_reported_without_guessing_a_shorter_object(self):
        co = Coff()
        section = co.section(".data", bytes(12), 0xc0300040)
        co.define("_a", section, 0)
        co.define("_b", section, 4)
        unit = self.object(co, {"_a": 8, "_b": 4})
        row = self.checker(unit, Memory({0x1000: bytes(8), 0x2000: bytes(4)}), {"_a": 0x1000, "_b": 0x2000}).data()[0]
        self.assertEqual(row["status"], "UNKNOWN")
        self.assertEqual(row["size"], 8)

    def test_initializer_address_in_a_placeholder_name_is_not_data_storage(self):
        co = Coff()
        section = co.section(".bss", None, 0xc0100080, size=1)
        co.define("_gStatic_89a1d0", section, 0)
        unit = self.object(co, {"_gStatic_89a1d0": 1})
        image = Memory({0x89a1d0: b"\x68"}, executable=[0x89a1d0])
        row = self.checker(unit, image, {"_gStatic_89a1d0": 0x89a1d0}, "name suffix").data()[0]
        self.assertEqual(row["status"], "UNKNOWN")

    def test_eh_metadata_does_not_inherit_its_parent_function_address(self):
        co = Coff()
        section = co.section(".data", bytes(4), 0xc0300040)
        co.define("_g", section, 0)
        co.reloc(section, 0, "__unwindfunclet$?Func_5002f0@@YGKPAX@Z$0", audit.DIR32)
        unit = self.object(co, {"_g": 4})
        image = Memory({0x1000: struct.pack("<I", 0x888000)}, [0x1000])
        def resolver(name):
            return (0x1000, "fixture") if name == "_g" else (0x5002f0, "name suffix")
        row = audit.Audit(image, [unit], resolver, []).data()[0]
        self.assertEqual(row["status"], "UNKNOWN")

    def test_internal_metadata_pointer_uses_its_bounded_object_offset(self):
        co = Coff()
        section = co.section(".xdata$x", bytes(12), 0x40300040)
        co.define("_g", section, 0)
        co._sym("metadata", "__unwindtable$?Func_5002f0@@YGKPAX@Z", 8, section, 0, 3)
        co.reloc(section, 0, "metadata", audit.DIR32)
        unit = self.object(co, {"_g": 12})
        image = Memory({0x1000: struct.pack("<I", 0x1008) + bytes(8)}, [0x1000])
        def resolver(name):
            return (0x1000, "fixture") if name == "_g" else (0x5002f0, "name suffix")
        # Named globals are not silently allowed to overlap; compare the atomic
        # compiler contribution directly, whose extent includes the local label.
        checker = audit.Audit(image, [unit], resolver, [])
        self.assertEqual(checker.compare(unit, section, 0, 12, 0x1000)[0], "MATCH")

    def test_matching_helper_code_exposes_an_eh_data_contribution(self):
        raw = bytearray(0x244)
        struct.pack_into("<I", raw, 0x3c, 0x80)
        struct.pack_into("<H", raw, 0x86, 2)
        struct.pack_into("<H", raw, 0x94, 0xe0)
        struct.pack_into("<H", raw, 0x98, 0x10b)
        struct.pack_into("<I", raw, 0xb4, 0x400000)
        for i, (name, va, size, offset, flags) in enumerate([
                (b".text", 0x1000, 64, 0x200, 0x60000020),
                (b".rdata", 0x2000, 4, 0x240, 0x40000040)]):
            header = 0x178 + i * 40
            raw[header:header + 8] = name.ljust(8, b"\0")
            struct.pack_into("<IIII", raw, header + 8, size, va, size, offset)
            struct.pack_into("<I", raw, header + 36, flags)
        raw[0x200:0x240] = b"\xcc" * 64
        raw[0x200:0x206] = b"\xb8" + struct.pack("<I", 0x401020) + b"\xc3"
        raw[0x220:0x226] = b"\xb8" + struct.pack("<I", 0x402000) + b"\xc3"
        raw[0x240:0x244] = b"DATA"
        path = self.root / "code.exe"
        path.write_bytes(raw)
        image = audit.Image(path)
        image.sites = {0x401001, 0x401021}
        co = Coff()
        entry = co.section(".text$mn", b"\xb8\0\0\0\0\xc3", 0x60501020)
        helper = co.section(".text$mn", b"\xb8\0\0\0\0\xc3", 0x60501020)
        data = co.section(".xdata$x", b"DATA", 0x40301040)
        row = list(co.syms[data - 1])
        aux = bytearray(row[-1])
        aux[14] = 2
        row[-1] = bytes(aux)
        co.syms[data - 1] = tuple(row)
        co.define("_Entry", entry, 0, func=True)
        co.define("__ehhandler$Func", helper, 0, func=True)
        co.define("__ehfuncinfo$Func", data, 0)
        co.reloc(entry, 1, "__ehhandler$Func", audit.DIR32)
        co.reloc(helper, 1, "__ehfuncinfo$Func", audit.DIR32)
        unit = self.object(co, {})
        checker = audit.Audit(image, [unit], lambda _: (None, None), [(0x401000, unit.source, "_Entry", None)])
        contribution = next(r for r in checker.contributions([]) if r["section"] == data)
        self.assertEqual(contribution["content_checks"][0]["status"], "MATCH")
        self.assertEqual(contribution["content_checks"][0]["native_base"], "0x402000")

    def test_unannotated_deleting_destructor_is_inventory_not_proven_extra_code(self):
        co = Coff()
        section = co.section(".text$mn", b"\xc3", 0x60501020)
        co.define("??_GThing@@", section, 0, func=True)
        unit = self.object(co, {})
        checker = self.checker(unit, Memory({}), {})
        rows = checker.contributions([])
        self.assertEqual(rows[0]["placement"], "unmapped")
        self.assertEqual(rows[0]["unannotated_functions"], 1)
        self.assertIn("deleting_destructor", rows[0]["symbol_kinds"])

    def test_long_coff_section_names_are_preserved(self):
        co = Coff()
        co.section(".rdata$very_long_contribution", b"abc\0", 0x40300040)
        unit = self.object(co, {})
        self.assertEqual(unit.sections[0]["name"], ".rdata$very_long_contribution")

    def test_exit_status_distinguishes_differences_from_incomplete_coverage(self):
        self.assertEqual(audit.result_status({"MISMATCH": 1}), 1)
        self.assertEqual(audit.result_status({"UNKNOWN": 1}), 2)
        self.assertEqual(audit.result_status({"MATCH": 1}), 0)
        self.assertEqual(audit.result_status({"MISMATCH": 1}, changed=["unit.cpp"]), 2)

    def test_type_extents_use_i686_abi_and_include_record_padding(self):
        try:
            ci = audit.fieldify.load_clang()
        except (ImportError, OSError):
            self.skipTest("libclang required for type-layout integration")
        source = self.root / "src" / "types.cpp"
        source.parent.mkdir()
        source.write_text("struct Record { char a; int b; }; Record records[3]; long word; void* pointer;\n")
        with patch.object(audit, "ROOT", self.root):
            types, errors = audit.type_definitions(source, ci)
        self.assertEqual(errors, [])
        by_name = {d["name"]: d for d in types.values()}
        self.assertEqual(by_name["records"]["size"], 24)
        self.assertEqual(by_name["records"]["alignment"], 4)
        self.assertEqual(by_name["word"]["size"], 4)
        self.assertEqual(by_name["pointer"]["size"], 4)


if __name__ == "__main__":
    unittest.main()
