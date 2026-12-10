"""Check ordering consensus against exhaustive solutions, including tied repairs."""
import itertools
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from globalowners import compatible, consensus


class OwnershipConsensusTests(unittest.TestCase):
    def test_all_short_sequences(self):
        # A and B have overlapping code spans. Neither can anchor the other.
        owners = [dict(owner='A', lo=10, hi=30), dict(owner='B', lo=20, hi=40),
                  dict(owner='C', lo=50, hi=60)]
        for size in range(6):
            for sequence in itertools.product(owners, repeat=size):
                valid = []
                for mask in range(1 << size):
                    indices = [i for i in range(size) if mask & (1 << i)]
                    if all(compatible(sequence[a], sequence[b])
                           for a, b in zip(indices, indices[1:])):
                        valid.append(set(indices))
                longest = max(map(len, valid))
                solutions = [s for s in valid if len(s) == longest]
                expected = (longest, set.intersection(*solutions), set.union(*solutions))
                self.assertEqual(consensus(sequence), expected)

    def test_sandwich_and_tie(self):
        a = dict(owner='A', lo=10, hi=10)
        b = dict(owner='B', lo=20, hi=20)
        self.assertEqual(consensus([a, b]), (2, {0, 1}, {0, 1}))
        self.assertEqual(consensus([b, a]), (1, set(), {0, 1}))
        self.assertEqual(consensus([a, b, a]), (2, {0}, {0, 1, 2}))
        self.assertEqual(consensus([a, a, b, a, a]), (4, {0, 1, 3, 4}, {0, 1, 3, 4}))


if __name__ == '__main__':
    unittest.main()
