import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from gow2_tag import TOK, drop_lines, drop_tags, game_only_lines, gow2_only_lines, retag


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

    def test_drops_unnamed_lib_tag(self):
        line = '// @lib gow1 00001000 @lib gow2 00002000'
        self.assertEqual(drop_tags(line, {0x00002000}), ('// @lib gow1 00001000', 1))

    def test_preserves_crlf_line_ending(self):
        line = 'void foo();   // @gow2 001080ec\r'
        self.assertEqual(drop_tags(line, {0x001080ec}), ('void foo();\r', 1))


class DropLines(unittest.TestCase):
    def test_deletes_tag_only_lines_and_keeps_code(self):
        lines = ['// @gow2-inline 004f4f20', 'void f();   // @gow2 004f4f20', '// @gow2 00010000 @gow2 004f4f20']
        out, k, _ = drop_lines(lines, {0x004f4f20})
        self.assertEqual((out, k), (['void f();', '// @gow2 00010000'], 3))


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


class GameOnlyLines(unittest.TestCase):
    def test_marks_if_gow1_and_else_of_if_gow2(self):
        lines = ['#if GOWC_GAME == 1', 'a', '#else', 'b', '#endif', 'c']
        self.assertEqual(game_only_lines(lines, 'gow1'), {1})
        self.assertEqual(game_only_lines(lines, 'gow2'), {3})


def tags(text):
    return sorted(m.group(0).strip() for m in TOK.finditer(text))


def run(texts, to2=None, cls=None, funcs1=(), funcs2=(), gdata=None, built=()):
    return retag(texts, to2 or {}, cls or {}, set(funcs1), set(funcs2), gdata or {}, set(built))


class Retag(unittest.TestCase):
    def test_reads_unnamed_lib_tags(self):
        self.assertEqual(TOK.match(' @lib gow1 00001000 @lib gow2 00002000').group(5), '00001000')

    def test_keeps_unnamed_lib_copies_without_duplicates(self):
        line = '// @lib gow1 00001000 @lib gow1 00001100 map @lib gow2 00002000 @lib gow2 00002100 map'
        out, _, _ = run({'src/sdk/a.cpp': line}, {0x1000: [0x2000], 0x1100: [0x2100]},
                        {0x2000: 'closed', 0x2100: 'closed'}, {0x1000, 0x1100}, {0x2000, 0x2100})
        self.assertEqual(tags(out['src/sdk/a.cpp']), tags(line))

    def test_promotes_open_tag_when_pair_closes(self):
        line = '// @gow1 00001000 @gow2-open 00002000'
        out, tot, diffs = run({'src/shared/a.cpp': line}, {0x1000: [0x2000]}, {0x2000: 'closed'}, {0x1000}, {0x2000})
        self.assertEqual(out['src/shared/a.cpp'], '// @gow1 00001000 @gow2 00002000')
        self.assertEqual((tot['sync'], len(diffs)), (1, 1))

    def test_reports_added_global_tags_in_the_same_run(self):
        line = 'int g;   // @gow1 00500000'
        out, tot, diffs = run({'src/shared/a.cpp': line}, gdata={0x500000: 0x600000})
        self.assertEqual(out['src/shared/a.cpp'], 'int g;   // @gow1 00500000 @gow2 00600000')
        self.assertEqual((tot['add'], len(diffs)), (1, 1))

    def test_adds_no_gow2_tag_inside_gow1_only_block(self):
        text = '#if GOWC_GAME == 1\nint g;   // @gow1 00500000\n#else\nint g;   // @gow2 00700000\n#endif'
        out, tot, _ = run({'src/shared/a.cpp': text}, gdata={0x500000: 0x600000})
        self.assertEqual(out['src/shared/a.cpp'], text)

    def test_adds_no_global_tag_already_written_elsewhere(self):
        texts = {'src/shared/a.cpp': 'int g;   // @gow1 00500000', 'src/gow2/b.cpp': 'int h;   // @gow2 00600000'}
        out, tot, _ = run(texts, gdata={0x500000: 0x600000})
        self.assertEqual(out, texts)


if __name__ == '__main__':
    unittest.main()
