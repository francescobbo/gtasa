from pathlib import Path
import csv
import tempfile
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import callops_review as R


class ReviewCacheTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        for name in ('src/caller.cpp', 'src/callee.cpp', 'include/base.h', 'cl',
                     'tools/match.py', 'msvc/bin/cl.exe'):
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(b'original')
        self.audit = self.root / 'audit.tsv'
        with self.audit.open('w') as stream:
            writer = csv.DictWriter(stream, fieldnames=['caller', 'target', 'classification',
                                    'source', 'source_sha256', 'reason'], delimiter='\t')
            writer.writeheader()
            writer.writerow({'caller': '0x100', 'target': '0x200', 'classification': 'EQUIVALENT',
                             'source': 'src/caller.cpp', 'source_sha256': R.sha256(b'original'),
                             'reason': 'Reviewed matching operation'})
        R.seal(self.audit, self.root, b'exe', '/O2')

    def load(self, binary=b'exe', flags='/O2'):
        return R.load(self.audit, self.root, binary, flags)

    def test_valid_review_is_separate_from_automatic_classification(self):
        rows, status = self.load()
        self.assertEqual(status['status'], 'VALID')
        result = R.apply({'addr': '0x100', 'target': '0x200',
                          'classification': 'UNMATCHED_SOURCE_OPERATION'}, rows)
        self.assertEqual(result['classification'], 'UNMATCHED_SOURCE_OPERATION')
        self.assertEqual(result['review_status'], 'REVIEWED_EQUIVALENT')
        self.assertFalse(result['needs_review'])

    def test_changed_callee_header_or_toolchain_invalidates_review(self):
        for name in ('src/callee.cpp', 'include/base.h', 'cl', 'msvc/bin/cl.exe'):
            path = self.root / name
            path.write_bytes(b'changed')
            self.assertEqual(self.load()[1]['status'], 'STALE_OR_INVALID', name)
            path.write_bytes(b'original')

    def test_new_source_file_invalidates_review(self):
        (self.root / 'src/new.cpp').write_text('new callback')
        self.assertFalse(self.load()[0])

    def test_included_data_changes_invalidate_review(self):
        data = self.root / 'src/values.inc'
        data.write_text('old initializer')
        R.seal(self.audit, self.root, b'exe', '/O2')
        data.write_text('changed callback initializer')
        self.assertFalse(self.load()[0])

    def test_binary_flags_and_review_tampering_invalidate_review(self):
        self.assertFalse(self.load(binary=b'other exe')[0])
        self.assertFalse(self.load(flags='/Od')[0])
        with self.audit.open('a') as stream:
            stream.write('# changed review\n')
        self.assertFalse(self.load()[0])

    def test_fixed_review_never_hides_a_new_missing_operation(self):
        entries = {('0x100', '0x200'): {'classification': 'FIXED', 'reason': 'Previously restored'}}
        row = R.apply({'addr': '0x100', 'target': '0x200',
                       'classification': 'UNMATCHED_ORIGINAL_OPERATION'}, entries)
        self.assertTrue(row['needs_review'])

    def test_new_candidate_is_not_covered_by_a_neighbors_review(self):
        row = R.apply({'addr': '0x101', 'target': '0x200',
                       'classification': 'UNMATCHED_SOURCE_OPERATION'}, self.load()[0])
        self.assertTrue(row['needs_review'])


if __name__ == '__main__':
    unittest.main()
