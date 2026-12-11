import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from gow2_seed import build_gmap_rows, build_manual_rows, scan_dual_tags, scan_stub_gmap


class Gow2Seed(unittest.TestCase):
    def test_scan_dual_tags_collects_functions_and_globals_and_skips_gow2_dir(self):
        with tempfile.TemporaryDirectory() as d:
            src = os.path.join(d, 'src')
            os.makedirs(os.path.join(src, 'engine'))
            os.makedirs(os.path.join(src, 'gow2'))
            os.makedirs(os.path.join(src, 'gow1', 'gen'))
            with open(os.path.join(src, 'engine', 'a.cpp'), 'w', encoding='utf-8') as f:
                f.write(
                    'int g_x; // @gow1 00500010 @gow2 00540010\n'
                    '// @gow1 00010000 @gow2 00020000\n'
                    'void f() {}\n'
                    '// @gow1 00010040 @gow2-open 00020040\n'
                    'void g() {}\n'
                )
            with open(os.path.join(src, 'gow2', 'b.cpp'), 'w', encoding='utf-8') as f:
                f.write('// @gow1 00010080 @gow2 00020080\nvoid h() {}\n')
            with open(os.path.join(src, 'gow1', 'gen', 'stubs.cpp'), 'w', encoding='utf-8') as f:
                f.write('// @gow1 000100c0 @gow2 000200c0\nvoid s() {}\n')
            fp, gp = scan_dual_tags(src, {0x10000, 0x10040, 0x10080, 0x100c0}, {0x20000, 0x20040, 0x20080, 0x200c0})
            self.assertEqual(fp, {
                0x20000: (0x10000, '', 'src/engine/a.cpp'),
                0x20040: (0x10040, '-open', 'src/engine/a.cpp'),
            })
            self.assertEqual(gp, {0x500010: 0x540010})

    def test_build_manual_rows_emits_none_for_inlined_zero_call_gow2_func(self):
        fp = {0x20000: (0x10000, '', 'src/gow1/x.cpp')}
        rows = build_manual_rows(
            fp, {}, lambda a: [0x11000, 0x12000], lambda b: [], {}, {}, {(0x10000, 0x20000)}, set(), {}
        )
        self.assertEqual(rows, [(0x20000, 0x10000, 'seeded from src/gow1/x.cpp', 'none')])

    def test_build_manual_rows_marks_trusted_per_game_helper_callees(self):
        fp = {0x20000: (0x10000, '', 'src/engine/f.cpp')}
        auto = {0x20000: ('open', 0x10000)}
        rows = build_manual_rows(
            fp, auto,
            lambda a: [0x11000, 0x12000],
            lambda b: [0x21000, 0x22000],
            {}, {},
            {(0x10000, 0x20000), (0x11000, 0x21000)},
            set(),
            {0x21000: 0x11000},
        )
        self.assertEqual(rows, [(0x20000, 0x10000, 'seeded from src/engine/f.cpp', '00021000=00011000,00022000=00012000!')])

    def test_build_gmap_rows_skips_already_matched_globals(self):
        rows = build_gmap_rows({0x500010: 0x540010, 0x500020: 0x540020}, {0x500010: 0x540010})
        self.assertEqual(rows, [(0x500020, 0x540020, 'seeded')])

    def test_scan_stub_gmap_reads_exact_notes_and_skips_near(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'stubs.cpp')
            with open(p, 'w', encoding='utf-8') as f:
                f.write(
                    'asm("...");   // gow1 00539c40 = gow2 005767ac\n'
                    'asm("...");   // gow1 005626fc = gow2 006b8a08 (near 005626f8)\n'
                )
            self.assertEqual(scan_stub_gmap(p), {0x00539c40: 0x005767ac})


if __name__ == '__main__':
    unittest.main()
