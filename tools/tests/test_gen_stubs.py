import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from gen_stubs import extern_sizes, gmap_from_stubs, picked_names

STUBS = ('alignas(16) unsigned char g_005624a4[0x1c];   // gow1 005624a4 = gow2 0058d5cc\n'
         'alignas(16) unsigned char g_00810618[0x10];   // gow1 00810618: no GOW2 counterpart known (zero)\n'
         'asm(".globl g_0052b220\\n.set g_0052b220, g_0056b8a8");   // gow1 0052b220 = gow2 0056b8a8\n'
         'asm(".globl g_005626fc\\n.set g_005626fc, g_006b8a08");   // gow1 005626fc = gow2 006b8a08 (near 005626f8)\n'
         'alignas(16) unsigned char g_0082253c[0x108];\n')


class GmapFromStubs(unittest.TestCase):
    def test_reads_the_pairs_of_storage_and_alias_notes(self):
        self.assertEqual(gmap_from_stubs(STUBS), {0x005624a4: 0x0058d5cc, 0x0052b220: 0x0056b8a8})

    def test_leaves_out_pairs_the_tool_found_by_nearness(self):
        self.assertNotIn(0x005626fc, gmap_from_stubs(STUBS))

    def test_empty_without_notes(self):
        self.assertEqual(gmap_from_stubs('alignas(16) unsigned char g_0082253c[0x108];\n'), {})


class ExternSizes(unittest.TestCase):
    def test_reads_a_plain_bound_as_bytes(self):
        self.assertEqual(extern_sizes('extern gowc::u8 g_005626dc[0x1c], g_0052b56c[12];', 'gow1'),
                         {0x005626dc: 0x1c, 0x0052b56c: 12})

    def test_reads_the_value_of_its_own_game_from_a_pick(self):
        code = 'extern gowc::u8 g_00563a20[GOWC_PICK(0x44, 0x3c)];'
        self.assertEqual(extern_sizes(code, 'gow1'), {0x00563a20: 0x44})
        self.assertEqual(extern_sizes(code, 'gow2'), {0x00563a20: 0x3c})

    def test_counts_pick_elements_of_wider_types(self):
        code = 'extern gowc::be<u32> g_005708a4[GOWC_PICK(16, 18)];'
        self.assertEqual(extern_sizes(code, 'gow1'), {0x005708a4: 64})
        self.assertEqual(extern_sizes(code, 'gow2'), {0x005708a4: 72})

    def test_names_only_the_picked_bounds(self):
        code = 'extern gowc::u8 g_00563a20[GOWC_PICK(0x44, 0x3c)], g_005626dc[0x1c];'
        self.assertEqual(picked_names(code), {0x00563a20})


if __name__ == '__main__':
    unittest.main()
