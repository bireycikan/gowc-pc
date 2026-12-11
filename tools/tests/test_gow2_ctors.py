import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from gow2_ctors import LINKED, link_entry, unlink_entry

STATIC_INIT = ('namespace gowc::game { void ai_functions_static_init2(); }\n'
               '\n'
               'extern "C" {\n'
               'void fn_0048ab44();\n'
               '}\n'
               '\n'
               'void run() {\n'
               '    fn_0048ab44();\n'
               '    ::gowc::xpath::lex_static_init();   // @gow2 00366550\n'
               '}\n')

LINKED_INIT = ('namespace gowc::game { void ai_functions_static_init2(); }\n'
               'namespace gowc::sound { void param_names_static_init(); }\n'
               '\n'
               'extern "C" {\n'
               '}\n'
               '\n'
               'void run() {\n'
               '    ::gowc::sound::param_names_static_init();   // @gow2 0048ab44\n'
               '    ::gowc::xpath::lex_static_init();   // @gow2 00366550\n'
               '}\n')


class StaticInit(unittest.TestCase):
    def test_link_replaces_the_placeholder_with_a_bare_tag(self):
        self.assertEqual(link_entry(STATIC_INIT, '0048ab44', 'gowc::sound', 'param_names_static_init'), LINKED_INIT)

    def test_link_of_a_global_function(self):
        text = link_entry(STATIC_INIT, '0048ab44', '', 'param_names_static_init')
        self.assertIn('void param_names_static_init();\n\nextern "C" {\n}\n', text)
        self.assertIn('    ::param_names_static_init();   // @gow2 0048ab44\n', text)

    def test_unlink_puts_the_placeholder_back(self):
        text = unlink_entry(LINKED_INIT, '0048ab44')
        self.assertIn('extern "C" {\nvoid fn_0048ab44();\n}\n', text)
        self.assertIn('    fn_0048ab44();\n', text)
        self.assertNotIn('param_names_static_init();   //', text)

    def test_linked_entries_are_read_from_bare_tags(self):
        self.assertEqual(LINKED.findall(LINKED_INIT), ['0048ab44', '00366550'])

    def test_linked_entries_with_old_text_after_the_tag(self):
        self.assertEqual(LINKED.findall('    ::a::b();   // @gow2 0048ab44; .ctors 0051027c\n'), ['0048ab44'])


if __name__ == '__main__':
    unittest.main()
