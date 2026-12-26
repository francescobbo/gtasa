"""Scratch search tests with small deterministic rasim substitutes."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from scratchsearch import parse_scan, reversed_rotations, search


class ScratchSearchTests(unittest.TestCase):
    def test_reverse_block_order(self):
        a = dict(n=29, block=87, cls="int", how="ROT", reg="ecx", cand=["ecx", "edx"],
                 cur="ecx", cur_after="edx")
        pref = dict(a, n=30, how="pref", reg="eax", cur="edx")
        b = dict(a, n=31, block=92, reg="edx", cur="edx", cur_after="eax")
        want = {29: "edx", 31: "ecx"}
        self.assertEqual(list(reversed_rotations([a, pref, b], want)), [(a, b)])
        for other in (dict(b, block=87), dict(b, cand=["edx"]), dict(b, cur="eax")):
            self.assertEqual(list(reversed_rotations([a, pref, other], want)), [])
        self.assertEqual(list(reversed_rotations([a, a, b], want)), [])
        self.assertEqual(list(reversed_rotations([a, b], {29: "edx"})), [])

    def test_scan(self):
        output = ("baseline: 2 of 4 known picks on the original's register; 1 of 3 groups exact\n"
                  "edit ins:14 group block 3 +0x81  net +1  gains 1 loses 0  picks -1 (4 picks change)\n")
        self.assertEqual(parse_scan(output), ((1, 2), (3, 4), [('ins:14', 1, -1)]))
        with self.assertRaises(ValueError):
            parse_scan("warning: unreliable\n" + output)

    def test_beam_crosses_valley(self):
        a, b = 'ins:1', 'ins:2'
        def scan(state):
            scores = {(): 2, (a,): 3, (b,): 1, (b, b): 5}
            value = scores[state]
            rows = [(e, scores[(*state, e)] - value, 0) for e in (a, b) if (*state, e) in scores]
            return (value, 5), (5, 5), rows
        self.assertEqual(search(scan, [a, b], set(), 2, 1, 0, 1)[1], (a,))
        self.assertEqual(search(scan, [a, b], set(), 2, 2, 0, 1)[1], (b, b))

    def test_anneal_explores_unranked_moves(self):
        def trial():
            seen = []
            def scan(state):
                seen.append(state)
                self.assertLessEqual(len(state), 2)
                self.assertLessEqual(state.count('drop:3'), 1)
                return (state.count('ins:1') // 2, 1), (1, 1), []
            result = search(scan, ['ins:1', 'drop:3'], set(), 2, 2, 100, 8)
            self.assertEqual(result, ((), ('ins:1', 'ins:1')))
            return seen
        self.assertEqual(trial(), trial())

    def test_exclude_known_drop(self):
        def scan(state):
            return (len(state), 1), (2, 2), [('drop:1', 2, 0), ('ins:2', 1, 0)]
        self.assertEqual(search(scan, ['ins:2'], {'drop:1'}, 1, 1, 0, 1)[1], ('ins:2',))


if __name__ == '__main__':
    unittest.main()
