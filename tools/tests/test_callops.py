"""Integration guardrails: evidence must not turn uncertainty into exclusions."""
import sys
import os
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import callops as A


class ComparisonTests(unittest.TestCase):
    def row(self, kind='MISSING', orig='1'):
        return {'endpoint': '0x400000', 'kind': kind, 'orig': orig}

    def test_incomplete_original_cannot_disprove_a_call(self):
        self.assertEqual(A.classify(self.row(), {}, {}, False, {}), 'UNRESOLVED_OPERATION')

    def test_helper_body_is_not_a_raw_boundary_error(self):
        row = self.row('EXTRA', '0')
        self.assertEqual(A.classify(row, {'0x400000': 1}, {'0x400000': 1}, True, {},
                                    original_direct={}), 'CALL_SITES_ALIGN')

    def test_differing_multiplicity_stays_visible(self):
        self.assertEqual(A.classify(self.row('COUNT', '3'), {'0x400000': 3}, {'0x400000': 1},
                                    True, {}), 'TARGET_PRESENT_COUNT_DIFFERS')

    def test_positive_source_invocation_is_not_called_missing(self):
        self.assertEqual(A.classify(self.row(), {'0x400000': 1}, {'0x400000': 1}, True, {}),
                         'CALL_SITES_ALIGN')

    def test_unknown_source_dispatch_cannot_establish_absence(self):
        self.assertEqual(A.classify(self.row(), {'0x400000': 1}, {}, True, {},
                         source_complete=False), 'SOURCE_COVERAGE_INCOMPLETE')

    def test_unknown_original_dispatch_cannot_establish_extra_call(self):
        self.assertEqual(A.classify(self.row('EXTRA', '0'), {}, {'0x400000': 1}, True, {},
                         original_dispatch_complete=False), 'ORIGINAL_DISPATCH_UNRESOLVED')

    def test_synthetic_helper_identity_requires_expansion_evidence(self):
        row = self.row('UNRESOLVED', '0')
        self.assertEqual(A.classify(row, {}, {}, True, {}), 'UNRESOLVED_SYMBOL')
        row['helper_expanded'] = True
        self.assertEqual(A.classify(row, {}, {}, True, {}), 'HELPER_EXPANDED')

    def test_resolved_crt_alias_compares_its_real_endpoint(self):
        row = {**self.row('UNRESOLVED', '0'), 'symbol_resolved': True}
        self.assertEqual(A.classify(row, {'0x400000': 1}, {'0x400000': 1}, True, {}),
                         'CALL_SITES_ALIGN')

    def test_effect_proof_handles_call_vs_inline(self):
        self.assertEqual(A.classify(self.row('EXTRA', '0'), {}, {}, True,
                                    {'verdict': 'EQUIVALENT'}), 'EQUIVALENT_CALLER_PROVED')

    def test_original_noop_does_not_excuse_writing_source_implementation(self):
        self.assertFalse(self.source_noop(['mov dword ptr [ecx], 1', 'ret']))

    def test_void_noop_requires_actual_source_body(self):
        self.assertTrue(self.source_noop(['ret']))
        self.assertFalse(self.source_noop(['ret'], width=32))

    def source_noop(self, body, width=0):
        model = A.Model.__new__(A.Model)
        model.source_unit = lambda src: SimpleNamespace(functions={'f': object()})
        model.source_body = lambda src, name: 'token'
        model.source_bodies = {'token': body}
        model.symbol_widths = {'f': width}
        model.callee_bodies = {}
        return model.source_noop('unit.cpp', '0x400000', {'evidence': {'0x400000': [[{'callee': 'f'}]]}})

    def test_stale_normal_object_cannot_supply_an_effect_proof(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            src = root / 'src' / 'unit.cpp'
            obj = root / 'build' / 'match' / 'src_unit.obj'
            src.parent.mkdir(parents=True)
            obj.parent.mkdir(parents=True)
            src.write_text('void changed() {}')
            obj.write_bytes(b'old object')
            os.utime(obj, (1, 1))
            model = A.Model.__new__(A.Model)
            model.source_units = {}
            model.normal_header_mtime = 0
            model.stale_normal_units = []
            with patch.object(A, 'ROOT', root), patch.object(A.O, 'load_unit') as load:
                self.assertIsNone(model.source_unit(str(src)))
                load.assert_not_called()
            self.assertEqual(model.stale_normal_units, [str(src)])


class CrossUnitFrontierTests(unittest.TestCase):
    def inventory(self, name, calls, *, complete=True, expanded=()):
        evidence = {}
        for endpoint, callee in calls:
            evidence.setdefault(endpoint, []).append([{'function': name, 'callee': callee}])
        return {'counts': {k: len(v) for k, v in evidence.items()}, 'evidence': evidence,
                'addressed_expansions': [{'endpoint': x} for x in expanded],
                'functions': {name: {'reachable_instructions': 4}},
                'complete': complete, 'reasons': [] if complete else ['unresolved dispatch']}

    def run_frontier(self, parent, child, definitions=None, **kwargs):
        model = A.Model.__new__(A.Model)
        model.units = {'caller.cpp': SimpleNamespace(src='caller.cpp'),
                       'helper.cpp': SimpleNamespace(src='helper.cpp')}
        model.resolver = object()
        model.address_definitions = {0x400100: {('helper.cpp', 'helper')}} if definitions is None else definitions
        model.foreign_inventories = {}
        model.diagnostic_output = 'unused'
        with patch.object(A.O, 'invocation_inventory', side_effect=lambda u, n, *a, **k:
                          parent if n == 'caller' else child):
            return model.source_frontier('caller.cpp', 'caller', {'0x400200': 1}, **kwargs)

    def test_foreign_helper_exposes_nested_operation_and_retains_outer(self):
        result = self.run_frontier(self.inventory('caller', [('0x400100', 'alias')]),
                                   self.inventory('helper', [('0x400200', 'inner')]))
        self.assertEqual(result['counts'], {'0x400100': 1, '0x400200': 1})
        self.assertEqual([x['callee'] for x in result['evidence']['0x400200'][0]], ['alias', 'inner'])

    def test_occurrences_are_not_deduplicated(self):
        result = self.run_frontier(self.inventory('caller', [('0x400100', 'helper')] * 2),
                                   self.inventory('helper', [('0x400200', 'inner')] * 3))
        self.assertEqual(result['counts']['0x400200'], 6)

    def test_local_expansion_is_not_counted_twice(self):
        result = self.run_frontier(self.inventory('caller', [('0x400100', 'helper')], expanded=['0x400100']),
                                   self.inventory('helper', [('0x400200', 'inner')]))
        self.assertNotIn('0x400200', result['counts'])

    def test_ambiguous_definition_is_not_selected(self):
        definitions = {0x400100: {('helper.cpp', 'helper'), ('other.cpp', 'wrong')}}
        result = self.run_frontier(self.inventory('caller', [('0x400100', 'helper')]),
                                   self.inventory('helper', [('0x400200', 'inner')]), definitions)
        self.assertNotIn('0x400200', result['counts'])

    def test_depth_budget_is_enforced(self):
        result = self.run_frontier(self.inventory('caller', [('0x400100', 'helper')]),
                                   self.inventory('helper', [('0x400200', 'inner')]), max_depth=0)
        self.assertFalse(result['cross_unit_expansions'])

    def test_child_unknown_dispatch_stays_visible(self):
        result = self.run_frontier(self.inventory('caller', [('0x400100', 'helper')]),
                                   self.inventory('helper', [('0x400200', 'inner')], complete=False))
        self.assertFalse(result['complete'])
        self.assertIn('helper.cpp: unresolved dispatch', result['reasons'])


if __name__ == '__main__':
    unittest.main()
