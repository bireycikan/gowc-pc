#pragma once
#include "gow1/engine/heap_array.h"
#include "gow1/engine/object.h"

namespace gowc::render {
struct View;
}

namespace gowc::engine {

struct ObjClass;
struct Model;

struct BoundSphere {
    be<s16> index;     // 0x00
    be<u16> _2;        // 0x02
    be<f32> r;         // 0x04
    be<f32> x, y, z;   // 0x08
};
GOWC_SIZE(BoundSphere, 0x14);

constexpr u64 kModelMaskBillboard = 0x0080000000000000ull;
constexpr u64 kModelMaskScaleOnly = 0x0100000000000000ull;
constexpr u64 kModelMaskAtCamera = 0x4000000000000000ull;
constexpr u64 kModelMaskWorld = 0x0010000000000000ull;
constexpr u64 kModelMaskFresh = 0x0040000000000000ull;
constexpr u64 kModelMaskAlways = 0x10;

struct ModelObj : WorldNode {
    be<f32> color[4];          // 0x0b0
    be<u64> bits_c0;           // 0x0c0
    be<u64> bits_c8;           // 0x0c8
    bep<HeapArray> class8;     // 0x0d0
    be<u32> _d4;               // 0x0d4
    be<u32> mask;              // 0x0d8
    bep<u8> draw_state;        // 0x0dc
    HeapArray parts;           // 0x0e0
    Vec4 light_dir;            // 0x0f8
    be<u32> _108;              // 0x108
    be<f32> fade_depth;        // 0x10c
    be<f32> max_depth;         // 0x110
    be<u32> flags;             // 0x114
    be<s16> lod;               // 0x118
    be<s16> tree_slot;         // 0x11a
    be<u32> _11c, _120;        // 0x11c
    BoundSphere spheres[2];    // 0x124
    be<u32> _14c;              // 0x14c
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(ModelObj, bits_c0, 0xc0);
GOWC_OFFSET(ModelObj, parts, 0xe0);
GOWC_OFFSET(ModelObj, lod, 0x118);
GOWC_OFFSET(ModelObj, spheres, 0x124);
#pragma clang diagnostic pop
GOWC_SIZE(ModelObj, 0x150);

struct ModelDrawRec {
    bep<be<u32>> packet;       // 0x00
    be<u32> lights;            // 0x04
    bep<Mat4> joints;          // 0x08
    bep<Mat4> blended;         // 0x0c
    Mat4 projection;           // 0x10
    bep<ModelObj> obj;         // 0x50
};
GOWC_SIZE(ModelDrawRec, 0x54);

void model_obj_draw(ObjClass* c, ModelObj* o, u32 inside);   // 0x1946f8
Mat4* model_matrix_fix(Mat4* m, u64 bits);                   // 0x192fb0
u32 sphere_in_view(f32 x, f32 y, f32 z, f32 r, const render::View* view);   // 0x1a21e8
Mat4* mat4_orthonormalize(Mat4* out, const Mat4* in);        // 0x1cc4f0

u32 mesh_handle(ModelObj* o, s32 part, s32 group, s32 level, s32 entry);   // 0x18db10

u8* model_obj_level(ModelObj* o);                            // 0x18d850
void model_obj_material_set(ModelObj* o, u32 n);             // 0x18da14
void model_obj_material_drop(ModelObj* o);                   // 0x18d97c
void model_obj_reset_color(ModelObj* o);                     // 0x18d9e8

}
