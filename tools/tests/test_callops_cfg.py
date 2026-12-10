#!/usr/bin/env python3
"""CFG recovery regressions: data is not code and estimates are not boundaries."""
import os
from pathlib import Path
import struct
import sys
import unittest
import warnings

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import callops_cfg as cfg


class Memory:
    def __init__(self, chunks):
        self.chunks = chunks

    def read(self, address, size):
        for start, data in self.chunks.items():
            if start <= address < start + len(data):
                return data[address - start:address - start + size]
        return None


def relative(op, site, target):
    return bytes([op]) + struct.pack('<i', target - site - 5)


class SyntheticTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.decoder = cfg.Decoder()

    def walk(self, chunks, start=0x1000, **kwargs):
        return cfg.walk_cfg(Memory(chunks).read, start, decoder=self.decoder, **kwargs)

    def test_relative_targets_and_return(self):
        data = b'\x66\xe9\x01\x00'
        ins = self.decoder.decode(data, 0x1000)
        self.assertEqual((ins.flow, ins.target, ins.size), ('jmp', 0x1005, 4))
        self.assertEqual(self.decoder.decode(b'\xf3\xc3', 0x1000).flow, 'return')

    def test_self_call_is_counted_but_loop_is_not_a_call(self):
        data = relative(0xe8, 0x1000, 0x1000) + b'\x75\xf9\xc3'
        result = self.walk({0x1000: data})
        self.assertTrue(result.complete, result.reasons)
        self.assertEqual([(c.address, c.target, c.kind) for c in result.calls], [(0x1000, 0x1000, 'call')])

    def test_return_does_not_swallow_neighbour_or_data(self):
        data = b'\xc3\xcc' + relative(0xe8, 0x1002, 0x2000) + b'\xc3'
        result = self.walk({0x1000: data}, known_starts={0x1002})
        self.assertEqual(set(result.instructions), {0x1000})
        self.assertFalse(result.calls)
        self.assertTrue(result.complete)

    def test_known_entry_is_tailcall(self):
        result = self.walk({0x1000: relative(0xe9, 0x1000, 0x2000)}, known_starts={0x2000})
        self.assertTrue(result.complete)
        self.assertEqual([(c.target, c.kind) for c in result.calls], [(0x2000, 'tailcall')])

    def test_known_entry_fallthrough_is_not_silently_complete(self):
        result = self.walk({0x1000: b'\x90\xc3'}, known_starts={0x1001})
        self.assertFalse(result.complete)
        self.assertNotIn(0x1001, result.instructions)

    def test_indirect_call_is_visible_and_indirect_jump_incomplete(self):
        result = self.walk({0x1000: b'\xff\xd0\xff\xe0'})
        self.assertEqual([c.address for c in result.indirect_calls], [0x1000])
        self.assertFalse(result.complete)
        self.assertIn('unresolved indirect jump', result.reasons[0])

    def test_coff_relocated_tailcall_override(self):
        result = self.walk({0x1000: b'\xe9\x00\x00\x00\x00'}, end=0x1005,
                           transfer_targets={0x1000: '?Other@@YAXXZ'}, external_jumps={0x1000})
        self.assertTrue(result.complete)
        self.assertEqual([(c.target, c.kind) for c in result.calls], [('?Other@@YAXXZ', 'tailcall')])

    def test_resolved_indirect_import_tailcall(self):
        result = self.walk({0x1000: bytes.fromhex('ff2500200000')}, end=0x1006,
                           transfer_targets={0x1000: '__imp_exit'})
        self.assertTrue(result.complete)
        self.assertEqual([(c.target, c.kind) for c in result.calls], [('__imp_exit', 'tailcall')])

    def test_noreturn_marker_stops_before_unreachable_call(self):
        data = relative(0xe8, 0x1000, 0x2000) + relative(0xe8, 0x1005, 0x3000) + b'\xc3'
        result = self.walk({0x1000: data}, noreturn_calls={0x1000})
        self.assertTrue(result.complete)
        self.assertEqual([c.target for c in result.calls], [0x2000])
        self.assertNotIn(0x1005, result.instructions)

    def table_memory(self, prefix=b''):
        # cmp eax,2; ja 0x1030; jmp dword ptr[eax*4+0x2000]
        branch = bytes.fromhex('83f802') + b'\x77' + bytes([0x1030 - (0x1000 + len(prefix) + 5)])
        dispatch = bytes.fromhex('ff248500200000')
        return {0x1000: prefix + branch + dispatch,
                0x1030: b'\xc3', 0x1100: relative(0xe8, 0x1100, 0x3000) + b'\xc3',
                0x1110: b'\xc3', 0x1120: relative(0xe9, 0x1120, 0x4000),
                0x2000: struct.pack('<III', 0x1100, 0x1110, 0x1120)}

    def test_guarded_jump_table_follows_cases_not_table_bytes(self):
        result = self.walk(self.table_memory(), known_starts={0x3000, 0x4000})
        self.assertTrue(result.complete, result.reasons)
        self.assertEqual({c.target for c in result.calls}, {0x3000, 0x4000})
        self.assertEqual(len(result.tables), 1)
        self.assertFalse(any(0x2000 <= a < 0x200c for a in result.instructions))

    def test_guarded_byte_index_mapping(self):
        # cmp edx,4; ja default; movzx eax,byte ptr[edx+0x2100]; jmp [eax*4+0x2000]
        memory = self.table_memory()
        memory[0x1000] = bytes.fromhex('83fa04772b0fb68200210000ff248500200000')
        memory[0x2100] = bytes([1, 0, 1, 2, 0])
        result = self.walk(memory, known_starts={0x3000, 0x4000})
        self.assertTrue(result.complete, result.reasons)
        self.assertEqual(result.tables[0]['indices'], [0, 1, 2])
        self.assertEqual({c.target for c in result.calls}, {0x3000, 0x4000})

    def test_unguarded_jump_table_is_incomplete(self):
        result = self.walk({0x1000: bytes.fromhex('ff248500200000'), 0x2000: struct.pack('<I', 0x1100), 0x1100: b'\xc3'})
        self.assertFalse(result.complete)
        self.assertFalse(result.tables)

    def test_partial_register_write_invalidates_guard(self):
        # cmp eax,2; ja default; mov al,cl; jmp [eax*4+0x2000]
        memory = self.table_memory()
        memory[0x1000] = bytes.fromhex('83f802772b88c8ff248500200000')
        result = self.walk(memory)
        self.assertFalse(result.complete)
        self.assertFalse(result.tables)

    def test_clobbered_flags_do_not_create_index_bound(self):
        # cmp eax,2; xor ecx,ecx; ja default; jmp [eax*4+0x2000]
        memory = self.table_memory()
        memory[0x1000] = bytes.fromhex('83f80231c97729ff248500200000')
        result = self.walk(memory)
        self.assertFalse(result.complete)
        self.assertFalse(result.tables)

    def test_constant_register_comparison_bounds_table(self):
        # xor ebx,ebx; lea edi,[ebx+2]; cmp eax,edi; ja default; jmp table
        memory = self.table_memory()
        memory[0x1000] = bytes.fromhex('31db8d7b023bc77727ff248500200000')
        result = self.walk(memory, known_starts={0x3000, 0x4000})
        self.assertTrue(result.complete, result.reasons)
        self.assertEqual(len(result.tables), 1)

    def test_guarded_stack_parameter_loaded_into_index(self):
        # cmp [ebp+8],2; ja default; mov eax,[ebp+8]; jmp table
        memory = self.table_memory()
        memory[0x1000] = bytes.fromhex('837d0802772a8b4508ff248500200000')
        result = self.walk(memory, known_starts={0x3000, 0x4000})
        self.assertTrue(result.complete, result.reasons)
        self.assertEqual(len(result.tables), 1)

    def test_memory_store_invalidates_stack_parameter_guard(self):
        # Guard old [ebp+8], then store through an unknown pointer and reload it.
        memory = self.table_memory()
        memory[0x1000] = bytes.fromhex('837d0802772a89028b4508ff248500200000')
        result = self.walk(memory)
        self.assertFalse(result.complete)
        self.assertFalse(result.tables)

    def test_nonflag_register_write_invalidates_saved_comparison(self):
        # Flags describe the old EAX, not the value loaded before the JA.
        memory = self.table_memory()
        memory[0x1000] = bytes.fromhex('83f8028b077729ff248500200000')
        result = self.walk(memory)
        self.assertFalse(result.complete)
        self.assertFalse(result.tables)

    def test_instruction_overlap_is_explicit(self):
        # JNZ enters the middle of MOV EAX,imm32.
        result = self.walk({0x1000: bytes.fromhex('7501b800000000c3')})
        self.assertFalse(result.complete)
        self.assertTrue(any('overlap' in r for r in result.reasons), result.reasons)

    def test_gnu_fallback_decodes_target(self):
        decoder = cfg.Decoder(backend='objdump')
        ins = decoder.decode(relative(0xe8, 0x1000, 0x2000), 0x1000)
        self.assertEqual((ins.mnemonic, ins.target), ('call', 0x2000))


class OriginalRegressionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import match
        import relocs
        if not Path(match.EXE).exists():
            raise unittest.SkipTest('Original executable is not installed')
        # Existing repository readers use temporary open(...).read() handles.
        # Their ResourceWarnings are unrelated to the CFG regression assertions.
        with warnings.catch_warnings():
            warnings.simplefilter('ignore', ResourceWarning)
            cls.exe = relocs.Exe(match.EXE)
            cls.starts = match._starts()
        cls.decoder = cfg.Decoder()

    def original(self, address):
        return cfg.walk_cfg(self.exe.read, address, known_starts=self.starts, decoder=self.decoder)

    def test_fire_update_stops_before_unannotated_timer_helper(self):
        result = self.original(0x54ac90)
        self.assertTrue(result.complete, result.reasons)
        self.assertFalse({0x57a890, 0x57a840} & {c.target for c in result.calls})
        self.assertIn(0x54b827, result.instructions)
        self.assertNotIn(0x54b830, result.instructions)

    def test_control_subtask_switch_data_is_never_disassembled(self):
        result = self.original(0x64e600)
        self.assertTrue(result.complete, result.reasons)
        targets = {c.target for c in result.calls}
        self.assertTrue({0x60bd00, 0x6c06f0, 0x63dbe0, 0x641200, 0x647ae0} <= targets)
        self.assertFalse({0xe973ebbe, 0xe9a9ebc6} & targets)
        self.assertEqual(len(result.tables), 2)
        self.assertFalse(any(0x64eb54 <= a < 0x64eb74 for a in result.instructions))

    def test_handling_loader_does_not_truncate_at_ghidra_size(self):
        result = self.original(0x5daeb0)
        self.assertTrue(result.complete, result.reasons)
        self.assertIn((0x5dbb4f, 0x548970), {(c.address, c.target) for c in result.calls})
        self.assertIn(0x5dbb5c, result.instructions)


if __name__ == '__main__':
    unittest.main()
