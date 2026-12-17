#pragma once
#include "gowc/types.h"
#include "gow1/engine/collision.h"

namespace gowc::engine {

struct F3 {
    be<f32> x, y, z;
};
GOWC_SIZE(F3, 0x0c);

struct SheetShape : CollShape {
    bep<u8> data;             // 0x08
    bep<u8> p64, p68, p6c;    // 0x0c
    bep<u8> p70, p74, p78;    // 0x18
    bep<u8> tris;             // 0x24
    bep<u8> quads;            // 0x28
    bep<F3> verts;            // 0x2c
    bep<u8> p8c;              // 0x30
    bep<u8> bits;             // 0x34
    be<u32> bit_bytes;        // 0x38
    be<u32> _3c;              // 0x3c
    be<u16> _40;              // 0x40
    be<u16> n70;              // 0x42
    bep<Vec4> tri_planes;     // 0x44
    bep<Vec4> quad_planes;    // 0x48
    be<u32> linked[0x40];     // 0x4c
    be<u64> _150;             // 0x150
    bep<void> world_level;    // 0x158
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(SheetShape, data, 0x08);
GOWC_OFFSET(SheetShape, p78, 0x20);
GOWC_OFFSET(SheetShape, tris, 0x24);
GOWC_OFFSET(SheetShape, verts, 0x2c);
GOWC_OFFSET(SheetShape, _3c, 0x3c);
GOWC_OFFSET(SheetShape, tri_planes, 0x44);
GOWC_OFFSET(SheetShape, world_level, 0x158);
#pragma clang diagnostic pop
GOWC_SIZE(SheetShape, 0x160);

struct P4 {
    f32 x, y, z, w;
};

u32 sheet_face_kind(SheetShape* s, const be<u16>* entry);                              // 0x1a64d0
void sheet_zone_apply(SheetShape* s, u32 ctx, u32 list, u32 view_bits, u32 skip_kinds);   // 0x1a7368
P4 nearest_on_triangle(P4 p, P4 a, P4 b, P4 c);                                         // 0x1a783c
P4 nearest_on_quad(P4 p, P4 v0, P4 v1, P4 v2, P4 v3);                                   // 0x1a7bb4

s32 sheet_hit_sphere(CollShape* s, Vec4 c, f32 r);   // 0x1ab3f0

}
