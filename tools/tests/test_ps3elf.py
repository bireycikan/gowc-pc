import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from ps3elf import branches


def b(off, link=False, absolute=False):
    return (18 << 26) | (off & 0x03fffffc) | (2 if absolute else 0) | (1 if link else 0)


class Branches(unittest.TestCase):
    def test_reads_relative_calls_and_jumps(self):
        words = [b(8, link=True), 0, b(-4)]
        self.assertEqual(branches(words, 0x10000, 0x10010, []), [(0x10000, 0x10008, 1), (0x10008, 0x10004, 0)])

    def test_skips_absolute_branches(self):
        self.assertEqual(branches([b(0x10004, link=True, absolute=True), 0], 0x10000, 0x10008, []), [])

    def test_skips_branches_inside_embedded_images(self):
        words = [b(4, link=True), b(-4, link=True)]
        self.assertEqual(branches(words, 0x10000, 0x10008, [(0x10004, 0x10008)]), [(0x10000, 0x10004, 1)])

    def test_skips_targets_outside_the_text(self):
        self.assertEqual(branches([b(0x100, link=True)], 0x10000, 0x10004, []), [])


if __name__ == '__main__':
    unittest.main()
