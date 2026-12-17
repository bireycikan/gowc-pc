#pragma once
#include "gowc/types.h"
#include "sdk/ps3std/vector.h"

namespace gowc::render {

struct DebugVertex {
    be<f32> x, y, z;    // 0x00
    be<u32> color;      // 0x0c
    be<s32> mode;       // 0x10
};
static_assert(sizeof(DebugVertex) == 0x14);

struct DebugLines {
    ps3std::vector<DebugVertex> lists[5];   // 0x00
};
static_assert(sizeof(DebugLines) == 0x50);

extern bep<DebugLines> g_debug_lines;   // 0x7fd4e8

void debug_lines_construct(DebugLines* d);   // 0x22208c
void debug_line(DebugLines* d, const be<f32>* a, const be<f32>* b, const be<u32>* color, u32 flag,
                s32 mode);   // 0x2220e8
void debug_axes(DebugLines* d, const be<f32>* m, f32 length, const be<u32>* color_x, const be<u32>* color_y,
                const be<u32>* color_z, u32 flag, s32 mode);   // 0x2235bc
void debug_grid(DebugLines* d, s32 extent, const be<u32>* color_tens, const be<u32>* color_units,
                const be<u32>* color_axis);   // 0x223724

void debug_arc(DebugLines* d, const be<f32>* m, f32 start, f32 end, f32 radius, s32 segments,
               const be<u32>* color, u32 flag, s32 mode);   // 0x222888
void debug_circle(DebugLines* d, const be<f32>* center, const be<f32>* axis, f32 radius, s32 segments,
                  const be<u32>* color, u32 flag, s32 mode);   // 0x222ac0
void debug_sphere_axes(DebugLines* d, const be<f32>* m, f32 radius, u32 flag, s32 mode);   // 0x222d8c
void debug_cone_rings(DebugLines* d, const be<f32>* base, const be<f32>* axis, f32 length, f32 r0, f32 r1,
                      s32 rings, s32 segments, const be<u32>* color, u32 flag, s32 mode);   // 0x222ed8
void debug_square(DebugLines* d, const be<f32>* m, const be<u32>* color, u32 flag, s32 mode);   // 0x2231b8
void debug_sphere(DebugLines* d, s32 slices, s32 stacks, const be<f32>* m, f32 radius, const be<u32>* color,
                  u32 flag, s32 mode);   // 0x22393c
void debug_capsule(DebugLines* d, f32 length, f32 radius, s32 rings, s32 segments, const be<f32>* m,
                   const be<u32>* color, u32 flag, s32 mode);   // 0x223cd8
void debug_box(DebugLines* d, const be<f32>* box, const be<f32>* m, const be<u32>* color, u32 flag,
               s32 mode);   // 0x223f64
void debug_cube(DebugLines* d, const be<f32>* m, f32 size, const be<u32>* color, u32 flag, s32 mode);   // 0x2243f0
void debug_box_world(DebugLines* d, const be<f32>* box, const be<u32>* color, u32 flag, s32 mode);   // 0x224440

}
