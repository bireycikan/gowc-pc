import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from stub_reach import Types, scan_ir, stub_sizes

STUBS = ('alignas(16) unsigned char g_005775b8[0x3b4];\n'
         'alignas(16) unsigned char g_0052b59c[0xc8] = {0x00,0x01};\n'
         'asm(".globl g_0052b630\\n.set g_0052b630, g_0052b59c+0x94");\n'
         'asm(".globl g_0052b220\\n.set g_0052b220, g_0056b8a8");   // gow1 0052b220 = gow2 0056b8a8\n')

TYPES = ('%"struct.gowc::be" = type { float }\n'
         '%struct.Pad = type { i8, i32, i16 }\n'
         '%struct.Packed = type <{ i8, i32 }>\n')


class StubSizes(unittest.TestCase):
    def test_storage_and_the_rest_of_it_behind_an_alias(self):
        sizes, alias = stub_sizes(STUBS)
        self.assertEqual(sizes['g_005775b8'], 0x3b4)
        self.assertEqual(sizes['g_0052b630'], 0xc8 - 0x94)
        self.assertEqual(alias['g_0052b630'], ('g_0052b59c', 0x94))

    def test_alias_of_a_whole_global_has_no_offset(self):
        self.assertEqual(stub_sizes(STUBS)[1]['g_0052b220'], ('g_0056b8a8', 0))


class TypeSizes(unittest.TestCase):
    def setUp(self):
        self.t = Types(TYPES)

    def test_struct_fields_are_aligned(self):
        self.assertEqual(self.t.size('%struct.Pad'), 12)

    def test_packed_struct_has_no_padding(self):
        self.assertEqual(self.t.size('%struct.Packed'), 5)

    def test_array_of_named_struct(self):
        self.assertEqual(self.t.size('[16 x %"struct.gowc::be"]'), 0x40)

    def test_vector(self):
        self.assertEqual(self.t.size('<2 x i32>'), 8)

    def test_gep_into_a_struct_field(self):
        self.assertEqual(self.t.gep_offset('%struct.Pad', [1, 2]), 12 + 8)


class ScanIr(unittest.TestCase):
    SIZES = {'g_005775b8': 0x3b4, 'g_007f0be0': 0x40}

    def scan(self, body):
        return scan_ir(TYPES + body, self.SIZES)

    def test_declared_type_size(self):
        r = self.scan('@g_007f0be0 = external global [21 x %"struct.gowc::be"], align 4\n')
        self.assertEqual(r['g_007f0be0'][0], 0x54)

    def test_store_past_the_storage(self):
        r = self.scan('  store i32 %1, ptr getelementptr inbounds nuw (i8, ptr @g_005775b8, i64 1204), align 4\n')
        self.assertEqual(r['g_005775b8'][1], 1208)

    def test_vector_load_counts_its_whole_size(self):
        r = self.scan('  %2 = load <2 x i32>, ptr getelementptr inbounds nuw (i8, ptr @g_005775b8, i64 948), align 4\n')
        self.assertEqual(r['g_005775b8'][1], 956)

    def test_copy_length_from_the_global(self):
        r = self.scan('  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 16 dereferenceable(84) @g_007f0be0, '
                      'ptr noundef nonnull align 1 dereferenceable(84) %0, i64 84, i1 false)\n')
        self.assertEqual(r['g_007f0be0'][1], 84)

    def test_copy_length_from_an_offset(self):
        r = self.scan('  call void @llvm.memset.p0.i64(ptr noundef nonnull align 4 dereferenceable(8) getelementptr '
                      'inbounds nuw (i8, ptr @g_007f0be0, i64 60), i8 0, i64 8, i1 false)\n')
        self.assertEqual(r['g_007f0be0'][1], 68)

    def test_end_pointer_compare_is_not_an_access(self):
        r = self.scan('  %3 = icmp eq ptr %2, getelementptr inbounds nuw (i8, ptr @g_007f0be0, i64 64)\n')
        self.assertNotIn('g_007f0be0', r)

    def test_negative_offset_counts_as_past_the_storage(self):
        r = self.scan('  %4 = load i32, ptr getelementptr inbounds (i8, ptr @g_007f0be0, i64 -1132), align 4\n')
        self.assertGreater(r['g_007f0be0'][1], 0x40)

    def test_other_globals_are_left_out(self):
        self.assertEqual(dict(self.scan('  %5 = load i32, ptr @g_00999999, align 4\n')), {})


if __name__ == '__main__':
    unittest.main()
