from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import callops_inline as I


def ins(mnemonic, op_str='', *, anchor=None, target=None, address=0, size=1, flow=None):
    d = {'mnemonic': mnemonic, 'op_str': op_str, 'address': address, 'size': size}
    if anchor is not None:
        d['anchor'] = anchor
    if target is not None:
        d['target'] = target
    if flow is not None:
        d['flow'] = flow
    return d


SETTER = ['push ebp', 'mov ebp, esp', 'mov eax, dword ptr [ebp+8]',
          'mov dword ptr [ecx+16], eax', 'pop ebp', 'ret 4']


class InlineSliceTests(unittest.TestCase):
    def prove(self, original, source, bodies=None, expected='setter'):
        return I.prove_anchored_inline(original, source, left_anchor='L', right_anchor='R',
                                       expected_callee=expected,
                                       callee_bodies=bodies or {'setter': SETTER})

    def streams(self, original_mid, source_mid):
        return ([ins('mov', 'eax, ebx', anchor='L'), *original_mid,
                 ins('mov', 'ebx, eax', anchor='R')],
                [ins('mov', 'eax, ebx', anchor='L'), *source_mid,
                 ins('mov', 'ebx, eax', anchor='R')])

    def test_setter_call_matches_inline_effect(self):
        original, source = self.streams(
            [ins('mov', 'eax, dword ptr [esp+4]'), ins('mov', 'dword ptr [ecx+16], eax')],
            [ins('push', 'dword ptr [esp+4]'),
             ins('call', 'setter', target='setter', address=0x1000, size=5)])
        self.assertEqual(self.prove(original, source)['verdict'], 'EQUIVALENT')

    def test_rejects_wrong_field_offset(self):
        original, source = self.streams(
            [ins('mov', 'eax, dword ptr [esp+4]'), ins('mov', 'dword ptr [ecx+16], eax')],
            [ins('push', 'dword ptr [esp+4]'),
             ins('call', 'setter', target='setter', address=0x1000, size=5)])
        wrong = ['push ebp', 'mov ebp, esp', 'mov eax, dword ptr [ebp+8]',
                 'mov dword ptr [ecx+20], eax', 'pop ebp', 'ret 4']
        result = self.prove(original, source, {'setter': wrong})
        self.assertEqual(result['verdict'], 'DIFFERENT')

    def test_rejects_wrong_argument_setup(self):
        original, source = self.streams(
            [ins('mov', 'eax, dword ptr [esp+4]'), ins('mov', 'dword ptr [ecx+16], eax')],
            [ins('push', 'dword ptr [esp+8]'), ins('call', 'setter', target='setter',
             address=0x1000, size=5)])
        self.assertEqual(self.prove(original, source)['verdict'], 'DIFFERENT')

    def test_rejects_extra_observable_event(self):
        original, source = self.streams(
            [ins('mov', 'eax, dword ptr [esp+4]'), ins('mov', 'dword ptr [ecx+16], eax')],
            [ins('push', 'dword ptr [esp+4]'), ins('call', 'setter', target='setter',
             address=0x1000, size=5), ins('mov', 'eax, dword ptr [ecx+20]')])
        self.assertEqual(self.prove(original, source)['verdict'], 'DIFFERENT')

    def test_duplicate_anchor_is_unknown(self):
        original, source = self.streams(
            [ins('mov', 'eax, dword ptr [esp+4]'), ins('mov', 'dword ptr [ecx+16], eax')],
            [ins('push', 'dword ptr [esp+4]'), ins('call', 'setter', target='setter',
             address=0x1000, size=5)])
        source.insert(2, ins('nop', anchor='L'))
        self.assertEqual(self.prove(original, source)['verdict'], 'UNKNOWN')

    def test_branch_outside_slice_is_irrelevant_but_inside_is_unknown(self):
        original, source = self.streams(
            [ins('mov', 'eax, dword ptr [esp+4]'), ins('mov', 'dword ptr [ecx+16], eax')],
            [ins('push', 'dword ptr [esp+4]'), ins('call', 'setter', target='setter',
             address=0x1000, size=5)])
        # A caller's other branch is outside this anchored interval by contract.
        original.insert(0, ins('je', '0x2000'))
        source.insert(0, ins('je', '0x2000'))
        self.assertEqual(self.prove(original, source)['verdict'], 'EQUIVALENT')
        original, source = self.streams(
            [ins('mov', 'eax, dword ptr [esp+4]'), ins('je', '0x2000'),
             ins('mov', 'dword ptr [ecx+16], eax')],
            [ins('push', 'dword ptr [esp+4]'), ins('call', 'setter', target='setter',
             address=0x1000, size=5)])
        self.assertEqual(self.prove(original, source)['verdict'], 'UNKNOWN')

    def test_requires_exact_expected_call_and_two_anchors(self):
        original, source = self.streams(
            [ins('mov', 'eax, dword ptr [esp+4]'), ins('mov', 'dword ptr [ecx+16], eax')],
            [ins('push', 'dword ptr [esp+4]'), ins('call', 'other', target='other',
             address=0x1000, size=5)])
        self.assertEqual(self.prove(original, source)['verdict'], 'UNKNOWN')
        source.pop()
        self.assertEqual(self.prove(original, source)['verdict'], 'UNKNOWN')

    def test_requires_matching_normal_source_callee_body(self):
        import callops_inline as I
        callee = nullable_callee()
        normal = normal_caller()
        result = I.recognize_nullable_pointer_accessor(
            callee, nullable_inline(), normal, target=0x404b30, source_callee_cfg=callee)
        self.assertEqual(result['verdict'], 'EQUIVALENT_OPERATION_MEMBERSHIP', result)
        wrong = nullable_callee(field=0x18)
        result = I.recognize_nullable_pointer_accessor(
            callee, nullable_inline(), normal, target=0x404b30, source_callee_cfg=wrong)
        self.assertEqual(result['verdict'], 'UNKNOWN')
        self.assertIn('source callee semantics differ', result['reason'])

    def test_callee_prefix_base_adjust_is_not_ignored(self):
        import callops_inline as I
        callee = nullable_callee()
        callee.instructions[0x0fff] = ci(0x0fff, 'add', 'ecx, 8', size=3)
        callee.start = 0x0fff
        callee.edges.add((0x0fff, 0x1000))
        result = I.recognize_nullable_pointer_accessor(
            callee, nullable_inline(), normal_caller(), target=0x404b30)
        self.assertEqual(result['verdict'], 'UNKNOWN')
        self.assertIn('unique nullable-pointer accessor', result['reason'])

    def test_callee_nonzero_ret_cleanup_is_rejected(self):
        import callops_inline as I
        callee = nullable_callee()
        callee.instructions[0x100a] = ci(0x100a, 'ret', '4')
        result = I.recognize_nullable_pointer_accessor(
            callee, nullable_inline(), normal_caller(), target=0x404b30)
        self.assertEqual(result['verdict'], 'UNKNOWN')

    def test_callee_preserved_register_clobber_is_rejected(self):
        import callops_inline as I
        callee = nullable_callee()
        callee.instructions[0x1009] = ci(0x1009, 'mov', 'ebx, 7')
        callee.instructions[0x100a] = ci(0x100a, 'ret')
        callee.edges.add((0x1007, 0x1009))
        result = I.recognize_nullable_pointer_accessor(
            callee, nullable_inline(), normal_caller(), target=0x404b30)
        self.assertEqual(result['verdict'], 'UNKNOWN')


if __name__ == '__main__':
    unittest.main()

class CFG:
    def __init__(self, start, instructions, edges, direct_calls=(), complete=True):
        self.start = start
        self.instructions = {i['address']: i for i in instructions}
        self.edges = set(edges)
        self.direct_calls = list(direct_calls)
        self.complete = complete


def ci(address, mnemonic, op_str='', *, size=1, target=None, flow=None):
    d = {'address': address, 'size': size, 'mnemonic': mnemonic, 'op_str': op_str}
    if target is not None:
        d['target'] = target
    if flow is not None:
        d['flow'] = flow
    return d


def nullable_callee(field=0x14, nonnull=0x30, null=4):
    return CFG(0x1000, [
        ci(0x1000, 'mov', f'eax, dword ptr [ecx+{field:#x}]', size=3),
        ci(0x1003, 'test', 'eax, eax', size=2),
        ci(0x1005, 'je', '0x100b', size=2, target=0x100b, flow='conditional'),
        ci(0x1007, 'add', f'eax, {nonnull:#x}', size=3),
        ci(0x100a, 'ret'),
        ci(0x100b, 'lea', f'eax, [ecx+{null:#x}]', size=3),
        ci(0x100e, 'ret'),
    ], [(0x1005, 0x100b), (0x1005, 0x1007)])


def nullable_inline(field=0x14, nonnull=0x30, null=4, branch='jne', extra_call=False):
    instructions = [
        ci(0x2000, 'mov', f'eax, dword ptr [esi+{field:#x}]', size=3),
        ci(0x2003, 'lea', f'edx, [eax+{nonnull:#x}]', size=4),
        ci(0x2007, 'test', 'eax, eax', size=2),
        ci(0x2009, branch, '0x2012', size=2, target=0x2012, flow='conditional'),
        ci(0x200b, 'lea', f'edx, [esi+{null:#x}]', size=4),
        ci(0x200f, 'jmp', '0x2012', size=2, target=0x2012, flow='jmp'),
        ci(0x2012, 'ret'),
    ]
    edges = [(0x2009, 0x2012), (0x2009, 0x200b), (0x200f, 0x2012)]
    if extra_call:
        instructions.insert(5, ci(0x200f, 'call', '0x3000', size=5, target=0x3000, flow='call'))
        instructions[instructions.index(next(i for i in instructions if i['address'] == 0x200f))]['address'] = 0x2010
        instructions[-2]['address'] = 0x2015
        instructions[-1]['address'] = 0x2019
        edges = [(0x2009, 0x2019), (0x2009, 0x200b), (0x2015, 0x2019)]
    return CFG(0x2000, instructions, edges)


def normal_caller(target=0x404b30, count=1):
    calls = [{'address': 0x4000 + i * 5, 'target': target, 'kind': 'call'} for i in range(count)]
    return CFG(0x4000, [ci(c['address'], 'call', hex(target), size=5,
                           target=target, flow='call') for c in calls],
               [(c['address'], c['address'] + 5) for c in calls[:-1]], calls)


class NullablePointerAccessorTests(unittest.TestCase):
    def recognize(self, original=None, callee=None, normal=None):
        import callops_inline as I
        return I.recognize_nullable_pointer_accessor(
            callee or nullable_callee(), original or nullable_inline(),
            normal or normal_caller(), expected_callee=0x404b30)

    def test_derives_accessor_and_matches_inline_diamond(self):
        result = self.recognize()
        self.assertEqual(result['verdict'], 'EQUIVALENT_OPERATION_MEMBERSHIP', result)
        self.assertEqual(result['descriptor']['field_offset'], 0x14)
        self.assertEqual(result['descriptor']['nonnull_addend'], 0x30)
        self.assertEqual(result['descriptor']['null_addend'], 4)
        self.assertEqual(result['inline_occurrence_count'], 1)

    def test_rejects_wrong_field_or_either_addend(self):
        for original in (nullable_inline(field=0x18), nullable_inline(nonnull=0x34),
                         nullable_inline(null=8)):
            self.assertEqual(self.recognize(original=original)['inline_occurrence_count'], 0)

    def test_rejects_wrong_null_condition_orientation(self):
        self.assertEqual(self.recognize(original=nullable_inline(branch='je'))['inline_occurrence_count'], 0)

    def test_rejects_additional_call_in_diamond(self):
        result = self.recognize(original=nullable_inline(extra_call=True))
        self.assertEqual(result['inline_occurrence_count'], 0)

    def test_ignores_unreachable_matching_bytes(self):
        original = nullable_inline()
        # A disconnected block is not reachable in CFG edges and must not add a
        # second static inline occurrence.
        original.instructions[0x3000] = ci(0x3000, 'mov', 'eax, dword ptr [edi+0x14]', size=3)
        original.instructions[0x3003] = ci(0x3003, 'test', 'eax, eax', size=2)
        original.instructions[0x3005] = ci(0x3005, 'je', '0x300b', size=2,
                                           target=0x300b, flow='conditional')
        original.instructions[0x3007] = ci(0x3007, 'lea', 'edx, [eax+0x30]', size=4)
        original.instructions[0x300b] = ci(0x300b, 'lea', 'edx, [edi+4]', size=3)
        original.instructions[0x300e] = ci(0x300e, 'ret')
        self.assertEqual(self.recognize(original=original)['inline_occurrence_count'], 1)

    def test_accepts_accessor_load_in_predecessor_across_preserving_call(self):
        import callops_inline as I
        original = CFG(0x3000, [
            ci(0x3000, 'mov', 'edi, dword ptr [esi+0x14]', size=3),
            ci(0x3003, 'call', '0x5000', size=5, target=0x5000, flow='call'),
            ci(0x3008, 'test', 'eax, eax', size=2),
            ci(0x300a, 'je', '0x301c', size=2, target=0x301c, flow='conditional'),
            ci(0x300c, 'lea', 'edx, [edi+0x30]', size=4),
            ci(0x3010, 'test', 'edi, edi', size=2),
            ci(0x3012, 'jne', '0x301a', size=2, target=0x301a, flow='conditional'),
            ci(0x3014, 'lea', 'edx, [esi+4]', size=4),
            ci(0x3018, 'jmp', '0x301a', size=2, target=0x301a, flow='jmp'),
            ci(0x301a, 'ret'), ci(0x301c, 'ret'),
        ], [(0x300a, 0x301c), (0x300a, 0x300c), (0x3012, 0x301a),
            (0x3012, 0x3014), (0x3018, 0x301a)])
        result = self.recognize(original=original)
        self.assertEqual(result['inline_occurrence_count'], 1, result)
        self.assertEqual(result['inline_occurrences'][0]['pointer_load_address'], 0x3000)

    def test_reports_membership_count_per_occurrence(self):
        result = self.recognize(normal=normal_caller(count=2))
        self.assertEqual(result['verdict'], 'EQUIVALENT_OPERATION_MEMBERSHIP')
        self.assertEqual(result['count_relation'], 'fewer')
        self.assertEqual(result['source_call_count'], 2)
        self.assertEqual(result['inline_occurrence_count'], 1)
