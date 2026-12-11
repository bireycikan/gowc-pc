import collections
import os
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from gow2_pair import compare


class FakeGame:
    def __init__(self, toc, slots):
        self.toc = toc
        self.slots = slots

    def kind(self, v):
        return 'data' if 0x500000 <= v < 0x900000 else None

    def rd(self, v, n):
        val = self.slots.get(v)
        return struct.pack('>I', val) if val is not None and n == 4 else None


def lwz(rt, ra, disp):
    return (32 << 26) | (rt << 21) | (ra << 16) | (disp & 0xffff)


def stw(rs, ra, disp):
    return (36 << 26) | (rs << 21) | (ra << 16) | (disp & 0xffff)


def addi(rt, ra, imm):
    return (14 << 26) | (rt << 21) | (ra << 16) | (imm & 0xffff)


BLR = 0x4e800020


class AnchorVotes(unittest.TestCase):
    def test_votes_for_the_accessed_address_not_an_unaccessed_base(self):
        g1 = FakeGame(0x500000, {0x4ff000: 0x005620ec})
        g2 = FakeGame(0x540000, {0x53f000: 0x0058cfc8})
        ws1 = [lwz(11, 2, -0x1000), lwz(9, 11, 4), addi(9, 9, -1), stw(9, 11, 4), BLR]
        ws2 = [lwz(11, 2, -0x1000), lwz(9, 11, 0), addi(9, 9, -1), stw(9, 11, 0), BLR]
        votes = collections.Counter()
        err, _ = compare(g1, 0x000ec9e4, ws1, g2, 0x001080ec, ws2, votes, anchor=True)
        self.assertIsNone(err)
        self.assertEqual(votes[(0x005620ec, 0x0058cfc4)], 0)
        self.assertEqual(votes[(0x005620f0, 0x0058cfc8)], 1)

    def test_positive_offset_shift_votes_for_the_accessed_field(self):
        g1 = FakeGame(0x500000, {0x4ff000: 0x005624bc})
        g2 = FakeGame(0x540000, {0x53f000: 0x0058de30})
        ws1 = [lwz(11, 2, -0x1000), lwz(9, 11, 8), addi(9, 9, -1), stw(9, 11, 8), BLR]
        ws2 = [lwz(11, 2, -0x1000), lwz(9, 11, 12), addi(9, 9, -1), stw(9, 11, 12), BLR]
        votes = collections.Counter()
        err, _ = compare(g1, 0x000fa594, ws1, g2, 0x00142a94, ws2, votes, anchor=True)
        self.assertIsNone(err)
        self.assertEqual(votes[(0x005624bc, 0x0058de34)], 0)
        self.assertEqual(votes[(0x005624c4, 0x0058de3c)], 1)

    def test_zero_offset_on_gow1_keeps_base_to_shifted_anchor_vote(self):
        g1 = FakeGame(0x500000, {0x4ff000: 0x00562000})
        g2 = FakeGame(0x540000, {0x53f000: 0x0058c000})
        ws1 = [lwz(11, 2, -0x1000), lwz(9, 11, 0), BLR]
        ws2 = [lwz(11, 2, -0x1000), lwz(9, 11, 0x14), BLR]
        votes = collections.Counter()
        err, _ = compare(g1, 0x10000, ws1, g2, 0x20000, ws2, votes, anchor=True)
        self.assertIsNone(err)
        self.assertEqual(votes[(0x00562000, 0x0058c014)], 1)


if __name__ == '__main__':
    unittest.main()
