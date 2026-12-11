import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from gow2_share import NH, minhash


class Minhash(unittest.TestCase):
    def test_short_sequence_returns_none(self):
        self.assertIsNone(minhash([]))
        self.assertIsNone(minhash([1, 2]))

    def test_returns_fixed_length_deterministic_signature(self):
        sig1 = minhash([10, 20, 30, 40, 50])
        sig2 = minhash([10, 20, 30, 40, 50])
        self.assertEqual(len(sig1), NH)
        self.assertEqual(sig1, sig2)

    def test_duplicate_shingles_do_not_change_signature(self):
        self.assertEqual(minhash([1, 2, 3, 1, 2, 3]), minhash([1, 2, 3, 1, 2, 3, 1, 2, 3]))

    def test_distinct_sequences_produce_distinct_signatures(self):
        self.assertNotEqual(minhash([1, 2, 3, 4, 5, 6]), minhash([100, 200, 300, 400, 500, 600]))


if __name__ == '__main__':
    unittest.main()
