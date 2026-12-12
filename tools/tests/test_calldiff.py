"""Check calldiff's jump-table guard for the Ghidra-size extension."""
import struct
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from calldiff import _ends_with_ret, _jump_table_after


class JumpTableAfterTests(unittest.TestCase):
    addr = 0x468fa0
    size = 391  # CollectParameters: [0x468fa0, 0x469127)

    def test_table_with_nop_padding(self):
        # The real table follows a nop at 0x469127; entries are absolute VAs.
        raw = b"\x90" + b"".join(
            struct.pack("<I", v) for v in (0x468FD6, 0x468FE8, 0x469001, 0x469028))
        self.assertTrue(_jump_table_after(raw, self.addr, self.size))

    def test_one_entry_is_not_enough(self):
        raw = b"\x90" + struct.pack("<I", 0x468FD6)
        self.assertFalse(_jump_table_after(raw, self.addr, self.size))

    def test_ordinary_code_is_not_a_table(self):
        self.assertFalse(_jump_table_after(b"\x55\x8b\xec\x83\xec\x10", self.addr, self.size))

    def test_out_of_range_entry_breaks_the_sequence(self):
        raw = b"\x90" + struct.pack("<II", 0x468FD6, 0x500000)
        self.assertFalse(_jump_table_after(raw, self.addr, self.size))

    def test_int3_padding_is_skipped(self):
        raw = b"\xcc\xcc" + struct.pack("<II", 0x468FD6, 0x468FE8)
        self.assertTrue(_jump_table_after(raw, self.addr, self.size))


class EndsWithRetTests(unittest.TestCase):
    addr = 0x54EC70

    def test_ret_is_terminal(self):
        self.assertTrue(_ends_with_ret(b"\x55\x8b\xec\xc3", self.addr))

    def test_ret_imm_is_terminal(self):
        self.assertTrue(_ends_with_ret(b"\x55\x8b\xec\xc2\x04\x00", self.addr))

    def test_trailing_nop_is_skipped(self):
        self.assertTrue(_ends_with_ret(b"\x55\x8b\xec\xc3\x90", self.addr))

    def test_code_without_ret_is_not_terminal(self):
        self.assertFalse(_ends_with_ret(b"\x55\x8b\xec", self.addr))

    def test_int3_padding_is_skipped(self):
        self.assertTrue(_ends_with_ret(b"\x55\x8b\xec\xc3\xcc\xcc", self.addr))


if __name__ == "__main__":
    unittest.main()
