"""Fixtures for accesscheck.py / globalcheck.py: instruction tables built by hand. No game executable required
for the pure functions (importing the tools needs the repository tools, not the exe)."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "exe"))
import accesscheck as AC
import globalcheck as GC


def table(*lines):
    """[(mnemonic, operands)] -> {address: (length, mnemonic, operands)} at 0x1000, 4 bytes each."""
    return {0x1000 + 4 * i: (4, mn, ops) for i, (mn, ops) in enumerate(lines)}


def obj(lines, norel=lambda a, n: False):
    ins = table(*lines)
    return AC.objects(ins, 0x1000, 0x1000 + 4 * len(lines), norel)


class MemOperand(unittest.TestCase):
    def test_base_disp(self):
        self.assertEqual(AC.mem_operand("DWORD PTR [ecx+0x10],eax"), (0, "ecx", False, 1, 0x10))

    def test_index_scale(self):
        self.assertEqual(AC.mem_operand("eax,DWORD PTR [ecx+edx*4+0x8]"), (1, "ecx", True, 4, 8))

    def test_negative(self):
        self.assertEqual(AC.mem_operand("eax,DWORD PTR [ebp-0x4]")[4], -4)


class SignedLoads(unittest.TestCase):
    def kind(self, *after):
        ins = table(("movzx", "eax,WORD PTR [ecx+0x22]"), *after)
        order = sorted(ins)
        return AC.effective_ext(ins, order, 0, "movzx", "eax")

    def test_low_part_only_is_indifferent(self):
        self.assertIsNone(self.kind(("cmp", "ax,cx")))

    def test_followed_by_movsx_is_signed(self):
        self.assertEqual(self.kind(("movsx", "edx,ax")), "movsx")

    def test_full_register_use_keeps_the_load(self):
        self.assertEqual(self.kind(("add", "eax,0x4")), "movzx")


class Objects(unittest.TestCase):
    def test_store_through_this(self):
        a = obj([("mov", "DWORD PTR [ecx+0x10],0x0"), ("ret", "")])
        self.assertEqual(sorted(a["write"])[0], ("this", 0x10))
        self.assertEqual(len(a["write"]), 4)  # per byte

    def test_copy_and_lea(self):
        a = obj([("mov", "esi,ecx"), ("lea", "edi,[esi+0x20]"), ("mov", "DWORD PTR [edi+0x4],eax"), ("ret", "")])
        self.assertIn(("this", 0x24), a["write"])

    def test_argument_object(self):
        ins = table(("push", "ebp"), ("mov", "ebp,esp"), ("mov", "eax,DWORD PTR [ebp+0x8]"),
                    ("mov", "BYTE PTR [eax+0x3],0x1"), ("pop", "ebp"), ("ret", ""))
        a = AC.objects(ins, 0x1000, 0x1000 + 24, lambda x, n: False)
        self.assertEqual(list(a["write"]), [("arg0", 3)])

    def test_call_clobbers_scratch_registers(self):
        a = obj([("call", "0x2000"), ("mov", "DWORD PTR [ecx+0x4],0x0"), ("ret", "")])
        self.assertEqual(a["write"], {})

    def test_compare_is_a_read(self):
        a = obj([("cmp", "DWORD PTR [ecx+0x4],0x0"), ("ret", "")])
        self.assertEqual(a["write"], {})
        self.assertIn(("this", 4), a["read"])


class Runs(unittest.TestCase):
    def test_contiguous_bytes_become_one_run(self):
        keys = [("this", 0x10 + i) for i in range(4)] + [("this", 0x20)]
        self.assertEqual([(r[0][1], r[1]) for r in AC.runs(keys)], [(0x10, 4), (0x20, 1)])


class Compare(unittest.TestCase):
    def test_lost_store(self):
        o = obj([("mov", "DWORD PTR [ecx+0x10],0x0"), ("ret", "")])
        m = obj([("ret", ""), ("ret", "")])
        m["read"][("this", 0)] = 0x1000  # ours addresses the object somewhere, so it is compared
        self.assertIn("NOWRITE", [k for k, _ in AC.compare_objects(o, m)])

    def test_extra_store(self):
        o = obj([("mov", "eax,DWORD PTR [ecx+0x4]"), ("ret", "")])
        m = obj([("mov", "DWORD PTR [ecx+0x4],eax"), ("ret", "")])
        self.assertEqual([k for k, _ in AC.compare_objects(o, m)], ["WRITE"])

    def test_same_footprint_is_clean(self):
        o = obj([("mov", "DWORD PTR [ecx+0x4],0x1"), ("ret", "")])
        m = obj([("mov", "DWORD PTR [ecx+0x4],eax"), ("ret", "")])
        self.assertEqual(AC.compare_objects(o, m), [])

    def test_signed_field_flip(self):
        o = AC.features(table(("movsx", "eax,WORD PTR [ecx+0xa]"), ("add", "eax,0x1")), 0x1000, 0x1008, lambda a, n: False)
        m = AC.features(table(("movzx", "eax,WORD PTR [ecx+0xa]"), ("add", "eax,0x1")), 0x1000, 0x1008, lambda a, n: False)
        self.assertIn("SIGNFIELD", [k for k, _ in AC.compare(o, m)])


class CodeEnd(unittest.TestCase):
    def test_stops_at_padding_after_ret(self):
        ins = table(("push", "ebp"), ("ret", ""), ("int3", ""), ("mov", "eax,ecx"))
        self.assertEqual(AC.code_end(ins, 0x1000, 0x1010), 0x1008)

    def test_jump_table_start(self):
        self.assertEqual(AC.table_start([0x1000, 0x1010, 0x1014, 0x1018, 0x101c], 0x1100), 0x1010)


class GlobalUses(unittest.TestCase):
    def test_store_is_a_write(self):
        self.assertEqual(GC.classify("mov", "DWORD PTR ds:0xca3db0,ecx"), "write")

    def test_load_is_a_read(self):
        self.assertEqual(GC.classify("mov", "eax,DWORD PTR ds:0xca3db0"), "read")

    def test_compare_is_a_read(self):
        self.assertEqual(GC.classify("cmp", "DWORD PTR ds:0xca3db0,0x0"), "read")

    def test_address_load(self):
        self.assertEqual(GC.classify("mov", "edi,0x9e3b0c"), "addr")

    def test_lea_forms_an_address(self):
        self.assertEqual(GC.classify("lea", "eax,[ecx*4+0x9e3b0c]"), "addr")

    def test_add_of_an_address_is_not_a_read(self):
        self.assertEqual(GC.classify("add", "eax,0xca4908"), "addr")
        self.assertEqual(GC.classify("cmp", "esi,0xca4904"), "addr")

    def test_split_operands(self):
        self.assertEqual(GC.split_operands("DWORD PTR [eax+ecx*4+0x10],0x5"), ["DWORD PTR [eax+ecx*4+0x10]", "0x5"])


if __name__ == "__main__":
    unittest.main()
