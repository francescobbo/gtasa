#!/usr/bin/env python3
"""Semantic regression cases: inline/call agreement and observable differences."""
from pathlib import Path
import sys
import unittest
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import callops_equiv as E


class LeafEquivalenceTests(unittest.TestCase):
    def verdict(self, a, b, **kwargs):
        return E.equivalent(a, b, **kwargs)['verdict']

    def test_partial_boolean_return_preserves_width(self):
        a, b = ['xor al, al', 'ret 4'], ['xor eax, eax', 'ret 4']
        self.assertEqual(self.verdict(a, b, return_width=8), 'EQUIVALENT')
        self.assertEqual(self.verdict(a, b, return_width=32), 'DIFFERENT')

    def test_frame_and_tail_delegate_equal_inlined_return(self):
        direct = ['xor al, al', 'ret 4']
        delegate = ['push ebp', 'mov ebp, esp', 'pop ebp',
                    {'mnemonic': 'jmp', 'op_str': '0x403e70', 'target': 0x403e70}]
        result = E.equivalent(direct, delegate, return_width=8,
                              callee_bodies={0x403e70: direct})
        self.assertEqual(result['verdict'], 'EQUIVALENT')
        self.assertEqual(result['right']['composed_calls'][0]['kind'], 'jmp')

    def test_setter_call_composition_uses_this_and_stack_arguments(self):
        setter = ['push ebp', 'mov ebp, esp', 'mov eax, dword ptr [ebp+8]',
                  'mov dword ptr [ecx+16], eax', 'pop ebp', 'ret 4']
        inline = ['mov eax, dword ptr [esp+4]', 'mov dword ptr [ecx+16], eax', 'ret 4']
        caller = ['mov edx, dword ptr [esp+4]', 'push edx',
                  {'mnemonic': 'call', 'op_str': '0x1234', 'target': 0x1234,
                   'address': 0x1000, 'size': 5}, 'ret 4']
        result = E.equivalent(inline, caller, return_width=0, callee_bodies={0x1234: setter})
        self.assertEqual(result['verdict'], 'EQUIVALENT', result['reason'])

    def test_this_rebinding_before_helper_is_preserved(self):
        helper = ['mov dword ptr [ecx+4], 7', 'ret']
        inline = ['mov dword ptr [edx+4], 7', 'ret']
        called = ['mov ecx, edx', {'mnemonic': 'call', 'op_str': 'h', 'target': 1}, 'ret']
        self.assertEqual(self.verdict(inline, called, return_width=0,
                                     callee_bodies={1: helper}), 'EQUIVALENT')
        wrong = ['mov dword ptr [ecx+4], 7', 'ret']
        self.assertEqual(self.verdict(wrong, called, return_width=0,
                                     callee_bodies={1: helper}), 'DIFFERENT')

    def test_cdecl_caller_cleanup_is_simulated(self):
        helper = ['mov eax, dword ptr [esp+4]', 'ret']
        inline = ['mov eax, dword ptr [esp+4]', 'ret 4']
        called = ['mov eax, dword ptr [esp+4]', 'push eax',
                  {'mnemonic': 'call', 'op_str': 'helper', 'symbol': 'helper'},
                  'add esp, 4', 'ret 4']
        self.assertEqual(self.verdict(inline, called, callee_bodies={'helper': helper}), 'EQUIVALENT')

    def test_sign_extension_and_memory_read_width_are_preserved(self):
        signed = ['movsx eax, byte ptr [ecx+4]', 'ret']
        unsigned = ['movzx eax, byte ptr [ecx+4]', 'ret']
        self.assertEqual(self.verdict(signed, unsigned, return_width=8), 'EQUIVALENT')
        self.assertEqual(self.verdict(signed, unsigned, return_width=32), 'DIFFERENT')
        dword = ['mov eax, dword ptr [ecx+4]', 'ret']
        self.assertEqual(self.verdict(unsigned, dword, return_width=8), 'DIFFERENT')

    def test_getter_register_allocation_and_frame(self):
        a = ['mov eax, dword ptr [ecx+20]', 'ret']
        b = ['push ebp', 'mov ebp, esp', 'mov edx, ecx',
             'mov eax, dword ptr [edx+20]', 'pop ebp', 'ret']
        self.assertEqual(self.verdict(a, b), 'EQUIVALENT')
        self.assertEqual(self.verdict(a, ['mov eax, dword ptr [ecx+24]', 'ret']), 'DIFFERENT')

    def test_setter_constant_offset_and_width_not_erased(self):
        a = ['mov byte ptr [ecx+16], 1', 'ret']
        for b in [['mov byte ptr [ecx+16], 2', 'ret'],
                  ['mov byte ptr [ecx+17], 1', 'ret'],
                  ['mov dword ptr [ecx+16], 1', 'ret']]:
            self.assertEqual(self.verdict(a, b, return_width=0), 'DIFFERENT')

    def test_saved_register_clobber_is_not_ignored(self):
        self.assertEqual(self.verdict(['ret'], ['xor ebx, ebx', 'ret'], return_width=0), 'DIFFERENT')

    def test_stack_cleanup_is_not_ignored(self):
        self.assertEqual(self.verdict(['ret 4'], ['ret 8'], return_width=0), 'DIFFERENT')

    def test_memory_read_is_not_elided_for_void_noop(self):
        self.assertTrue(E.is_noop(E.summarize(['push ebp', 'mov ebp, esp', 'pop ebp', 'ret 4'], return_width=0)))
        self.assertFalse(E.is_noop(E.summarize(['mov eax, dword ptr [ecx+4]', 'ret'], return_width=0)))
        self.assertFalse(E.is_noop(E.summarize(['mov dword ptr [ecx+4], 1', 'ret'], return_width=0)))
        self.assertEqual(self.verdict(['ret'], ['mov eax, dword ptr [ecx+4]', 'ret'], return_width=0), 'DIFFERENT')

    def test_bool_setcc_signedness(self):
        zero = ['cmp dword ptr [ecx+4], 0', 'sete al', 'ret']
        not_zero = ['cmp dword ptr [ecx+4], 0', 'setne al', 'ret']
        self.assertEqual(self.verdict(zero, not_zero, return_width=8), 'DIFFERENT')
        unsigned = ['cmp eax, 1', 'setb al', 'ret']
        signed = ['cmp eax, 1', 'setl al', 'ret']
        self.assertEqual(self.verdict(unsigned, signed, return_width=8), 'DIFFERENT')

    def test_unsupported_is_unknown_not_equal(self):
        for body in [['fld dword ptr [ecx]', 'ret'], ['je 16', 'ret'],
                     ['call unknown', 'ret'], ['jmp unknown'], ['sub esp, 4', 'ret']]:
            self.assertEqual(self.verdict(body, body), 'UNKNOWN')

    def test_recursive_composition_hits_bound(self):
        recursive = [{'mnemonic': 'call', 'op_str': 'self', 'target': 1}, 'ret']
        summary = E.summarize(recursive, return_width=0, callee_bodies={1: recursive})
        self.assertFalse(summary.supported)
        self.assertIn('depth limit', summary.reason)

    def test_empty_lazy_callee_mapping_is_preserved(self):
        class LazyBodies(dict):
            def __contains__(self, key):
                if key == 123 and not dict.__contains__(self, key):
                    self[key] = ['xor al, al', 'ret 4']
                return dict.__contains__(self, key)
        bodies = LazyBodies()
        self.assertFalse(bodies)
        delegate = [{'mnemonic': 'jmp', 'op_str': '123', 'target': 123}]
        result = E.equivalent(['xor al, al', 'ret 4'], delegate,
                              return_width=8, callee_bodies=bodies)
        self.assertEqual(result['verdict'], 'EQUIVALENT')
        self.assertIn(123, bodies)

    def test_64_bit_return_checks_edx(self):
        a = ['xor eax, eax', 'xor edx, edx', 'ret']
        b = ['xor eax, eax', 'mov edx, 1', 'ret']
        self.assertEqual(self.verdict(a, b, return_width=32), 'EQUIVALENT')
        self.assertEqual(self.verdict(a, b, return_width=64), 'DIFFERENT')


if __name__ == '__main__':
    unittest.main()
