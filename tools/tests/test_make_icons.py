import os
import struct
import sys
import unittest
import zlib

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

import make_icons


def read_ico(data):
    reserved, kind, count = struct.unpack_from('<HHH', data, 0)
    entries = []
    for i in range(count):
        w, h, _, _, planes, bpp, size, offset = struct.unpack_from('<BBBBHHII', data, 6 + 16 * i)
        entries.append((w or 256, h or 256, planes, bpp, data[offset:offset + size]))
    return reserved, kind, entries


def read_png(data):
    assert data[:8] == b'\x89PNG\r\n\x1a\n'
    pos, idat, width, height = 8, b'', 0, 0
    while pos < len(data):
        length, kind = struct.unpack_from('>I4s', data, pos)
        body = data[pos + 8:pos + 8 + length]
        crc, = struct.unpack_from('>I', data, pos + 8 + length)
        assert crc == zlib.crc32(kind + body) & 0xffffffff
        if kind == b'IHDR':
            width, height, depth, color = struct.unpack_from('>IIBB', body, 0)
            assert (depth, color) == (8, 6)
        elif kind == b'IDAT':
            idat += body
        pos += 12 + length
    raw = zlib.decompress(idat)
    stride = width * 4 + 1
    rows = []
    for y in range(height):
        assert raw[y * stride] == 0
        rows.append(raw[y * stride + 1:(y + 1) * stride])
    return width, height, rows


def pixel(rows, x, y):
    return tuple(rows[y][x * 4:x * 4 + 4])


class Ico(unittest.TestCase):
    def test_holds_one_png_of_each_size(self):
        reserved, kind, entries = read_ico(make_icons.build('gow1', [16, 32, 256]))
        self.assertEqual((reserved, kind), (0, 1))
        self.assertEqual([(w, h) for w, h, *_ in entries], [(16, 16), (32, 32), (256, 256)])
        for w, h, planes, bpp, data in entries:
            self.assertEqual((planes, bpp), (1, 32))
            self.assertEqual(read_png(data)[:2], (w, h))

    def test_drawing_is_the_same_every_time(self):
        self.assertEqual(make_icons.build('gow2', [24]), make_icons.build('gow2', [24]))


class Drawing(unittest.TestCase):
    def draw(self, name, size):
        return read_png(make_icons.png(make_icons.render(name, size), size))[2]

    def test_corners_are_clear_and_the_middle_is_gold(self):
        rows = self.draw('gow1', 64)
        self.assertEqual(pixel(rows, 0, 0)[3], 0)
        self.assertEqual(pixel(rows, 63, 63)[3], 0)
        r, g, b, a = pixel(rows, 32, 32)
        self.assertEqual(a, 255)
        self.assertGreater(r, b + 60)
        self.assertGreater(g, b + 30)

    def test_each_game_has_its_own_background(self):
        sample = {name: pixel(self.draw(name, 32), 3, 16) for name in make_icons.ICONS}
        self.assertEqual(len(set(sample.values())), len(make_icons.ICONS))

    def test_the_second_game_has_two_bars(self):
        row = self.draw('gow2', 64)[32]
        gold = [row[x * 4] > 150 for x in range(14, 50)]
        runs = sum(1 for x in range(1, len(gold)) if gold[x] and not gold[x - 1])
        self.assertEqual(runs, 2)


class Check(unittest.TestCase):
    def test_the_icons_in_res_are_the_drawn_ones(self):
        self.assertEqual(make_icons.main(['--check']), 0)


if __name__ == '__main__':
    unittest.main()
