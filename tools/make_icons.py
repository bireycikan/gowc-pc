import argparse
import math
import os
import struct
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIZES = [16, 20, 24, 32, 40, 48, 64, 96, 128, 256]
SAMPLES = 4

GOLD_TOP = (246, 214, 128)
GOLD_BOTTOM = (176, 118, 34)
SHADOW = (0, 0, 0)

ICONS = {
    'gow1': dict(top=(132, 24, 16), bottom=(46, 6, 4), numerals=[0.5]),
    'gow2': dict(top=(38, 60, 98), bottom=(10, 16, 34), numerals=[0.42, 0.58]),
    'collection': dict(top=(54, 46, 38), bottom=(16, 13, 10), numerals=[0.27, 0.58, 0.75]),
}


class RoundedRect:
    def __init__(self, x0, y0, x1, y1, radius):
        self.x0, self.y0, self.x1, self.y1, self.radius = x0, y0, x1, y1, radius

    def bounds(self):
        return self.x0, self.y0, self.x1, self.y1

    def contains(self, x, y):
        if x < self.x0 or x > self.x1 or y < self.y0 or y > self.y1:
            return False
        r = self.radius
        cx = min(max(x, self.x0 + r), self.x1 - r)
        cy = min(max(y, self.y0 + r), self.y1 - r)
        return (x - cx) ** 2 + (y - cy) ** 2 <= r * r

    def coverage(self, px, py, size):
        x0, y0, x1, y1 = (v * size for v in self.bounds())
        r = self.radius * size
        in_corner_x = px + 1 > x0 and px < x0 + r or px + 1 > x1 - r and px < x1
        in_corner_y = py + 1 > y0 and py < y0 + r or py + 1 > y1 - r and py < y1
        if not (in_corner_x and in_corner_y):
            return rect_overlap(px, py, x0, y0, x1, y1)
        hits = 0
        for sy in range(SAMPLES):
            for sx in range(SAMPLES):
                x = (px + (sx + 0.5) / SAMPLES) / size
                y = (py + (sy + 0.5) / SAMPLES) / size
                hits += self.contains(x, y)
        return hits / (SAMPLES * SAMPLES)


class Rect:
    def __init__(self, x0, y0, x1, y1):
        self.x0, self.y0, self.x1, self.y1 = x0, y0, x1, y1

    def bounds(self):
        return self.x0, self.y0, self.x1, self.y1

    def coverage(self, px, py, size):
        return rect_overlap(px, py, self.x0 * size, self.y0 * size, self.x1 * size, self.y1 * size)


def rect_overlap(px, py, x0, y0, x1, y1):
    w = min(px + 1, x1) - max(px, x0)
    h = min(py + 1, y1) - max(py, y0)
    return w * h if w > 0 and h > 0 else 0.0


def shifted(shape, dx, dy):
    if isinstance(shape, RoundedRect):
        return RoundedRect(shape.x0 + dx, shape.y0 + dy, shape.x1 + dx, shape.y1 + dy, shape.radius)
    return Rect(shape.x0 + dx, shape.y0 + dy, shape.x1 + dx, shape.y1 + dy)


def mask(shapes, size):
    out = [0.0] * (size * size)
    for shape in shapes:
        x0, y0, x1, y1 = shape.bounds()
        for py in range(max(0, math.floor(y0 * size)), min(size, math.ceil(y1 * size))):
            row = py * size
            for px in range(max(0, math.floor(x0 * size)), min(size, math.ceil(x1 * size))):
                c = shape.coverage(px, py, size)
                if c:
                    out[row + px] = min(1.0, out[row + px] + c)
    return out


def subtract(a, b):
    return [max(0.0, x - y) for x, y in zip(a, b)]


def blend(pixels, coverage, top, bottom, size, opacity=1.0):
    for py in range(size):
        t = (py + 0.5) / size
        color = [top[i] + (bottom[i] - top[i]) * t for i in range(3)]
        row = py * size
        for px in range(size):
            a = coverage[row + px] * opacity
            if a <= 0:
                continue
            p = pixels[row + px]
            out_a = a + p[3] * (1 - a)
            if out_a <= 0:
                continue
            for i in range(3):
                p[i] = (color[i] * a + p[i] * p[3] * (1 - a)) / out_a
            p[3] = out_a


def key_unit(x, y, w, h, flip):
    t = 0.18
    parts = [(0, 1 - t, 1, 1), (0, 0, t, 1), (0, 0, 1 - t, t), (1 - 2 * t, 0, 1 - t, 1 - 2 * t - 0.1),
             (0.36, 0.46, 1 - t, 0.46 + t), (0.36, 0.3, 0.36 + t, 0.46 + t)]
    rects = []
    for u0, v0, u1, v1 in parts:
        if flip:
            v0, v1 = 1 - v1, 1 - v0
        rects.append(Rect(x + u0 * w, y + v0 * h, x + u1 * w, y + v1 * h))
    return rects


def key_band(y0, y1, flip):
    x0, x1, units = 0.17, 0.83, 5
    w = (x1 - x0) / units
    rects = []
    for i in range(units):
        rects += key_unit(x0 + i * w, y0, w, y1 - y0, flip)
    return rects


def numeral_bars(centers, y0, y1, bold):
    bar, serif, serif_h = (0.12, 0.2, 0.07) if bold else (0.085, 0.165, 0.045)
    shapes = []
    for c in centers:
        shapes.append(Rect(c - bar / 2, y0, c + bar / 2, y1))
        shapes.append(Rect(c - serif / 2, y0, c + serif / 2, y0 + serif_h))
        shapes.append(Rect(c - serif / 2, y1 - serif_h, c + serif / 2, y1))
    return shapes


def render(name, size):
    spec = ICONS[name]
    pixels = [[0.0, 0.0, 0.0, 0.0] for _ in range(size * size)]
    blend(pixels, mask([RoundedRect(0.03, 0.03, 0.97, 0.97, 0.17)], size), spec['top'], spec['bottom'], size)
    gold = []
    if size >= 32:
        outer = mask([RoundedRect(0.075, 0.075, 0.925, 0.925, 0.12)], size)
        inner = mask([RoundedRect(0.11, 0.11, 0.89, 0.89, 0.09)], size)
        frame = subtract(outer, inner)
        blend(pixels, frame, GOLD_TOP, GOLD_BOTTOM, size)
    if size >= 64:
        gold += key_band(0.16, 0.26, False) + key_band(0.74, 0.84, True)
        gold += numeral_bars(spec['numerals'], 0.32, 0.68, False)
    else:
        gold += numeral_bars(spec['numerals'], 0.2 if size >= 32 else 0.14, 0.8 if size >= 32 else 0.86, size < 48)
    if size >= 48:
        offset = 0.012
        blend(pixels, mask([shifted(s, offset, offset) for s in gold], size), SHADOW, SHADOW, size, 0.55)
    blend(pixels, mask(gold, size), GOLD_TOP, GOLD_BOTTOM, size)
    return pixels


def png(pixels, size):
    raw = bytearray()
    for py in range(size):
        raw.append(0)
        for px in range(size):
            r, g, b, a = pixels[py * size + px]
            raw += bytes((round(r), round(g), round(b), round(a * 255)))

    def chunk(kind, data):
        body = kind + data
        return struct.pack('>I', len(data)) + body + struct.pack('>I', zlib.crc32(body) & 0xffffffff)

    header = struct.pack('>IIBBBBB', size, size, 8, 6, 0, 0, 0)
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', header) + chunk(b'IDAT', zlib.compress(bytes(raw), 9)) +
            chunk(b'IEND', b''))


def ico(images):
    out = struct.pack('<HHH', 0, 1, len(images))
    offset = 6 + 16 * len(images)
    body = b''
    for size, data in images:
        dim = 0 if size >= 256 else size
        out += struct.pack('<BBBBHHII', dim, dim, 0, 0, 1, 32, len(data), offset + len(body))
        body += data
    return out + body


def build(name, sizes=SIZES):
    return ico([(size, png(render(name, size), size)) for size in sizes])


def ico_path(name):
    return os.path.join(ROOT, 'res', name + '.ico')


def main(argv):
    parser = argparse.ArgumentParser(description='Draw the port\'s icons into res/.')
    parser.add_argument('--check', action='store_true', help='only report icons in res/ that differ')
    args = parser.parse_args(argv)
    stale = []
    for name in ICONS:
        data = build(name)
        path = ico_path(name)
        if args.check:
            with open(path, 'rb') if os.path.exists(path) else open(os.devnull, 'rb') as f:
                if f.read() != data:
                    stale.append(path)
        else:
            with open(path, 'wb') as f:
                f.write(data)
            print(f'wrote {os.path.relpath(path, ROOT)}')
    for path in stale:
        print(f'differs: {os.path.relpath(path, ROOT)}')
    return 1 if stale else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
