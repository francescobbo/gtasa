"""Small x86 fixtures for constructor write coverage. No game executable required."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ctorcheck as check


def stores(hex_code):
    return check.writes(bytes.fromhex(hex_code))


def gaps(original, ours):
    return [(off, gap, partial) for _, off, gap, partial in check.missing(stores(original), stores(ours))]


class ConstructorWrites(unittest.TestCase):
    def test_packed_flags(self):
        # mov dword [ecx+8], 100h vs mov word [ecx+8], 100h
        original = 'c7 41 08 00 01 00 00'
        ours = '66 c7 41 08 00 01'
        self.assertEqual(gaps(original, ours), [(8, 0xffff0000, True)])
        self.assertEqual(gaps(original, ours + ' 66 c7 41 0a 00 00'), [])

    def test_alias_across_call(self):
        # ESI keeps this across the call, ECX no longer names this.
        original = '8b f1 e8 00 00 00 00 66 89 46 28 89 41 40'
        self.assertEqual(gaps(original, '88 41 28'), [(0x28, 0xff00, True)])

    def test_mask_carried_through_branch(self):
        # Combine two arguments with the masked old field, then conditionally set bit 2.
        original = '8b f1 8a 46 24 24 e4 0a c8 0a ca 88 4e 24 74 01 90 80 c9 04 88 4e 24'
        ours = '0f b6 41 24 24 fc 0a c2 88 41 24 80 49 24 04'
        self.assertEqual(gaps(original, ours), [(0x24, 0x18, True)])
        self.assertEqual(gaps(original, ours.replace('24 fc', '24 e4')), [])

    def test_word_mask_preserves_upper_byte(self):
        # mov edx, 0xfffe / and word [ecx+1e], dx clears only bit zero.
        self.assertEqual(gaps('ba fe ff 00 00 66 21 51 1e', '80 61 1e fe'), [])

    def test_independent_paths_and_nested_member(self):
        # Branch past a return. Both paths write a separate byte of the same word.
        ours = '8d 71 20 74 04 88 46 08 c3 88 46 09 c3'
        self.assertEqual(gaps('66 89 41 28', ours), [])

    def test_unmatched_store_is_audit_only(self):
        self.assertEqual(gaps('89 41 10', '89 41 18'), [(0x10, 0xffffffff, False)])

    def test_join_discards_conflicting_alias(self):
        self.assertEqual(stores('8b f1 74 02 8b f2 89 46 08'), [])


if __name__ == '__main__':
    unittest.main()
