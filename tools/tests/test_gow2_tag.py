import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from gow2_tag import drop_tags, gow2_only_lines


class DropTags(unittest.TestCase):
    def test_drops_only_named_gow2_tags(self):
        line = 'bep<Instance> g_medusa_head;       // @gow1 005620ec @gow2 0058cfc4'
        self.assertEqual(drop_tags(line, {0x0058cfc4}), ('bep<Instance> g_medusa_head;       // @gow1 005620ec', 1))

    def test_keeps_other_gow2_and_gow1_tags(self):
        line = '// @gow1 000ec9e4 @gow2 001080ec @gow2-open 00109999'
        self.assertEqual(drop_tags(line, {0x001080ec}), ('// @gow1 000ec9e4 @gow2-open 00109999', 1))

    def test_leaves_unrelated_lines_alone(self):
        line = 'bep<Instance> g_medusa_head;       // @gow1 005620ec'
        self.assertEqual(drop_tags(line, {0x0058cfc4}), (line, 0))

    def test_removes_empty_comment_when_no_tags_remain(self):
        line = 'void foo();   // @gow2 001080ec'
        self.assertEqual(drop_tags(line, {0x001080ec}), ('void foo();', 1))

    def test_preserves_crlf_line_ending(self):
        line = 'void foo();   // @gow2 001080ec\r'
        self.assertEqual(drop_tags(line, {0x001080ec}), ('void foo();\r', 1))


class Gow2OnlyLines(unittest.TestCase):
    def test_marks_if_gow2_and_else_of_if_gow1(self):
        lines = [
            '#if GOWC_GAME == 1',
            '// @gow1 00010000',
            '#else',
            '// @gow2 00020000',
            '#endif',
            '#if GOWC_GAME == 2',
            '// @gow2 00030000',
            '#endif',
            '// @gow1 00040000 @gow2 00050000',
        ]
        self.assertEqual(gow2_only_lines(lines), {3, 6})

    def test_nested_conditionals_preserve_gow2_state(self):
        lines = [
            '#if GOWC_GAME == 2',
            '#ifdef DEBUG',
            '// @gow2 00010000',
            '#endif',
            '// @gow2 00020000',
            '#endif',
            '// @gow2 00030000',
        ]
        self.assertEqual(gow2_only_lines(lines), {2, 4})


if __name__ == '__main__':
    unittest.main()
