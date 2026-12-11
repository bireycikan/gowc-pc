import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from strip_comments import check_file, kind_of, parse_raw_tokens, python_shape, strip_text, tags_of


def cpp(src):
    return strip_text(src, 'cpp')[0]


class CppLexing(unittest.TestCase):
    def test_whole_line_comment_goes_with_its_line(self):
        self.assertEqual(cpp('int a;\n// note\nint b;\n'), 'int a;\nint b;\n')

    def test_trailing_comment_goes_with_its_spaces(self):
        self.assertEqual(cpp('int a;   // note\n'), 'int a;\n')

    def test_comment_markers_in_strings_stay(self):
        src = 'const char* s = "http://x /* y */";\n'
        self.assertEqual(cpp(src), src)

    def test_quote_in_char_literal_does_not_open_a_string(self):
        self.assertEqual(cpp("char q = '\"'; // a\nint b; // c\n"), "char q = '\"';\nint b;\n")

    def test_escaped_quote_in_string(self):
        self.assertEqual(cpp('auto s = "a\\" // b"; // c\n'), 'auto s = "a\\" // b";\n')

    def test_raw_string_keeps_its_contents(self):
        src = 'auto s = R"x(a )" // b)x"; // c\n'
        self.assertEqual(cpp(src), 'auto s = R"x(a )" // b)x";\n')

    def test_digit_separator_is_not_a_char_literal(self):
        self.assertEqual(cpp("int n = 1'000; // a\nint m = 2; // b\n"), "int n = 1'000;\nint m = 2;\n")

    def test_block_comment_between_words_leaves_a_space(self):
        self.assertEqual(cpp('int/*x*/y;\n'), 'int y;\n')

    def test_commented_out_parameter_name(self):
        self.assertEqual(cpp('void f(u32 /*planes*/) {}\n'), 'void f(u32) {}\n')

    def test_block_comment_before_code_keeps_indent(self):
        self.assertEqual(cpp('    /* a */ int b;\n'), '    int b;\n')

    def test_multi_line_block_comment_goes_with_its_lines(self):
        self.assertEqual(cpp('int a;\n/* one\n * two\n */\nint b;\n'), 'int a;\nint b;\n')

    def test_line_comment_continued_by_backslash(self):
        self.assertEqual(cpp('int a;\n// one \\\n   two\nint b;\n'), 'int a;\nint b;\n')

    def test_comment_in_directive(self):
        self.assertEqual(cpp('#include <cmath>   // fma\n#define N 4 /* n */\n'), '#include <cmath>\n#define N 4\n')

    def test_crlf_is_kept(self):
        self.assertEqual(cpp('int a;   // x\r\n// y\r\nint b;\r\n'), 'int a;\r\nint b;\r\n')

    def test_file_header_leaves_no_blank_first_line(self):
        self.assertEqual(cpp('// header\n// more\n\n#include <x>\n'), '#include <x>\n')

    def test_removed_lines_between_blanks_leave_one_blank(self):
        self.assertEqual(cpp('int a;\n\n// note\n\nint b;\n'), 'int a;\n\nint b;\n')

    def test_blank_after_removed_comment_at_block_start_goes(self):
        self.assertEqual(cpp('void f() {\n    // note\n\n    g();\n}\n'), 'void f() {\n    g();\n}\n')

    def test_trailing_blank_lines_go_at_the_end(self):
        self.assertEqual(cpp('int a;\n\n// end\n'), 'int a;\n')


class CppKept(unittest.TestCase):
    def test_address_tag_loses_its_text(self):
        src = '// @gow1 00092de8  takes hold of the rope\n// (more)\nu32 grab() { return 0; }\n'
        self.assertEqual(cpp(src), '// @gow1 00092de8\nu32 grab() { return 0; }\n')

    def test_tag_after_a_global_stays(self):
        src = 'Registry g_registry;   // @gow1 00698748\n'
        self.assertEqual(cpp(src), src)

    def test_every_tag_form_is_kept(self):
        src = ('// @gow1 00166920 @gow2-twin 000108ac @gow1-inline 0016691c @gow2-open 0025c4e0 x\n'
               'void a();\n'
               'f();   // @lib gow2 0036ade0 memcpy copies\n'
               '// @sdk cellFsOpen the file\n'
               '// @spu lr1 071f4..077e8 the loop\n'
               '// @gamesel 00010f68 onInit\n'
               '::x();   // @gow2 0048ab44; .ctors 0051027c; GOW1 004457c4 name\n')
        self.assertEqual(cpp(src), (
            '// @gow1 00166920 @gow2-twin 000108ac @gow1-inline 0016691c @gow2-open 0025c4e0\n'
            'void a();\n'
            'f();   // @lib gow2 0036ade0 memcpy\n'
            '// @sdk cellFsOpen\n'
            '// @spu lr1 071f4..077e8\n'
            '// @gamesel 00010f68\n'
            '::x();   // @gow2 0048ab44\n'))

    def test_field_offset_stays_without_its_text(self):
        src = 'struct S {\n    be<u32> a;   // 0x00 the count\n    be<u32> b;   // 0x04\n};\n'
        self.assertEqual(cpp(src), 'struct S {\n    be<u32> a;   // 0x00\n    be<u32> b;   // 0x04\n};\n')

    def test_two_game_offsets_stay(self):
        src = 'struct S {\n    be<u32> count;       // 0xf8 / 0xf0 items\n};\n'
        self.assertEqual(cpp(src), 'struct S {\n    be<u32> count;       // 0xf8 / 0xf0\n};\n')

    def test_offset_with_a_value_keeps_only_the_offset(self):
        src = 'struct S {\n    be<u32> _08;       // 0x08 0x400\n};\n'
        self.assertEqual(cpp(src), 'struct S {\n    be<u32> _08;       // 0x08\n};\n')

    def test_vtable_slot_offset_stays(self):
        src = 'struct Vt {\n    void (*dtor)(T* self);   // 0x00\n};\n'
        self.assertEqual(cpp(src), src)

    def test_offset_in_an_initializer_stays(self):
        src = 'const Vt g_vt = {\n    destruct,   // 0x00\n    destroy,    // 0x04\n};\n'
        self.assertEqual(cpp(src), src)

    def test_offset_in_a_function_body_goes(self):
        src = 'void f() {\n    std::memcpy(d + 0x30, s + 0x30, 0x28);   // 0x30..0x57\n}\n'
        self.assertEqual(cpp(src), 'void f() {\n    std::memcpy(d + 0x30, s + 0x30, 0x28);\n}\n')

    def test_offset_on_its_own_line_goes(self):
        self.assertEqual(cpp('struct S {\n    // 0x20..0x3f unknown\n    u8 pad[0x20];\n};\n'),
                         'struct S {\n    u8 pad[0x20];\n};\n')

    def test_offset_after_a_method_goes(self):
        src = 'struct S {\n    void f() {\n        x = 1;   // 0x10\n    }\n    u32 y;   // 0x14\n};\n'
        self.assertEqual(cpp(src), 'struct S {\n    void f() {\n        x = 1;\n    }\n    u32 y;   // 0x14\n};\n')

    def test_record_with_alignas_and_base(self):
        src = 'struct alignas(16) D : B {\n    u32 y;   // 0x14 y\n};\n'
        self.assertEqual(cpp(src), 'struct alignas(16) D : B {\n    u32 y;   // 0x14\n};\n')

    def test_function_returning_a_struct_pointer_is_not_a_record(self):
        src = 'struct S* f() {\n    u32 y;   // 0x14\n}\n'
        self.assertEqual(cpp(src), 'struct S* f() {\n    u32 y;\n}\n')

    def test_lambda_body_is_not_an_initializer(self):
        src = 'auto g = [&] {\n    h();   // 0x10\n};\n'
        self.assertEqual(cpp(src), 'auto g = [&] {\n    h();\n};\n')

    def test_pc_line_stays_and_its_continuation_goes(self):
        src = '    // PC: a held button does not end the movie\n    // (issue #17)\n    u32 stale = 0;\n'
        self.assertEqual(cpp(src), '    // PC: a held button does not end the movie\n    u32 stale = 0;\n')

    def test_other_comment_starting_with_pc_text_goes(self):
        self.assertEqual(cpp('// (PC) let go\nint a;\n'), 'int a;\n')


class OtherKinds(unittest.TestCase):
    def test_python_comments_and_docstrings_go(self):
        src = ('"""Module doc."""\n'
               'import os  # noqa\n'
               '\n'
               '\n'
               'def f(x):\n'
               '    """Doc."""\n'
               '    # step\n'
               '    return x  # done\n'
               '\n'
               '\n'
               'class C:\n'
               '    """Only a doc."""\n'
               '\n'
               '\n'
               's = "# not a comment"\n')
        self.assertEqual(strip_text(src, 'py')[0], (
            'import os\n'
            '\n'
            '\n'
            'def f(x):\n'
            '    return x\n'
            '\n'
            '\n'
            'class C:\n'
            '    pass\n'
            '\n'
            '\n'
            's = "# not a comment"\n'))

    def test_python_multi_line_docstring(self):
        src = 'def f():\n    """One.\n\n    Two.\n    """\n    return 1\n'
        self.assertEqual(strip_text(src, 'py')[0], 'def f():\n    return 1\n')

    def test_java_ghidra_directive_stays(self):
        src = '// header\n//@category SuperMedo\nimport java.io.*;   // io\n'
        self.assertEqual(strip_text(src, 'java')[0], '//@category SuperMedo\nimport java.io.*;\n')

    def test_rc_comments_go(self):
        src = '// icon\n1 ICON "gow1.ico"   // the icon\n'
        self.assertEqual(strip_text(src, 'rc')[0], '1 ICON "gow1.ico"\n')

    def test_cmake_comments_go_and_strings_stay(self):
        src = '# top\nset(A "x#y")   # why\n#[[ block\n]]\nset(B [[#z]])\n'
        self.assertEqual(strip_text(src, 'cmake')[0], 'set(A "x#y")\nset(B [[#z]])\n')

    def test_powershell_comments_go_and_strings_stay(self):
        src = "# usage\n<# block\n#>\n$a = 'x#y'   # why\n$b = \"q#`\"r\"\n"
        self.assertEqual(strip_text(src, 'ps1')[0], "$a = 'x#y'\n$b = \"q#`\"r\"\n")

    def test_batch_rem_lines_go(self):
        src = '@echo off\r\nrem builds it\r\nREM\r\n:: note\r\nset ROOT=%~dp0\r\n'
        self.assertEqual(strip_text(src, 'bat')[0], '@echo off\r\nset ROOT=%~dp0\r\n')

    def test_gitignore_comment_lines_go(self):
        self.assertEqual(strip_text('# build\n/build*/\n\n# data\n/work/\n', 'gitignore')[0],
                         '/build*/\n\n/work/\n')

    def test_xml_comments_go(self):
        src = '<?xml version="1.0"?>\n<!-- one\n     two -->\n<assembly/>\n'
        self.assertEqual(strip_text(src, 'xml')[0], '<?xml version="1.0"?>\n<assembly/>\n')

    def test_file_kinds(self):
        self.assertEqual([kind_of(p) for p in ('src/a.cpp', 'b.h', 'c.inc', 'CMakeLists.txt', '.gitignore',
                                               'res/g.rc', 'res/gowc.manifest', 't.py', 'r.ps1', 'b.bat',
                                               'G.java', 'README.md')],
                         ['cpp', 'cpp', 'cpp', 'cmake', 'gitignore', 'rc', 'xml', 'py', 'ps1', 'bat', 'java', None])


class Proof(unittest.TestCase):
    def test_raw_token_dump_drops_comments_and_whitespace(self):
        dump = ("comment          '// a'\tLoc=<a.cpp:1:1>     [StartOfLine]\n"
                "unknown          '\\015\\n'                        Loc=<a.cpp:1:5>\n"
                "int              'int'\t Loc=<a.cpp:2:1>     [StartOfLine]\n"
                "identifier       'x'\t Loc=<a.cpp:2:5>\t[LeadingSpace]\n"
                "unknown          '@'\t Loc=<a.cpp:2:6>\n")
        self.assertEqual(parse_raw_tokens(dump), [('int', 'int'), ('identifier', 'x'), ('unknown', '@')])

    def test_python_shape_ignores_comments_and_docstrings(self):
        self.assertEqual(python_shape('def f():\n    """d"""\n    return 1  # c\n'),
                         python_shape('def f():\n    return 1\n'))
        self.assertNotEqual(python_shape('x = 1\n'), python_shape('x = 2\n'))

    def test_python_shape_treats_a_lone_docstring_as_pass(self):
        self.assertEqual(python_shape('class C:\n    """d"""\n'), python_shape('class C:\n    pass\n'))

    def test_check_file_finds_a_changed_python_tool(self):
        self.assertIsNone(check_file('tools/a.py', '# c\nx = 1\n', 'x = 1\n', ''))
        self.assertIsNotNone(check_file('tools/a.py', 'x = 1\n', 'x = 2\n', ''))

    def test_check_file_finds_a_lost_tag(self):
        self.assertEqual(check_file('src/a.cpp', '// @gow1 0016670c\nint f();\n', 'int f();\n', ''),
                         'address tags differ')

    def test_tags_of_finds_every_form(self):
        self.assertEqual(tags_of('// @gow2-open 0025c4e0 x @lib gow1 0032cf04 malloc @sdk cellFsOpen'),
                         ['@gow2-open 0025c4e0', '@lib gow1 0032cf04 malloc', '@sdk cellFsOpen'])


if __name__ == '__main__':
    unittest.main()
