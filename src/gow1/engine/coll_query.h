#pragma once
#include "gowc/types.h"
#include "gow1/engine/collision.h"

namespace gowc::engine {

struct ObjClass;

void level_query_begin(ObjClass* level, Vec4 at, f32 r);
void level_query_end(ObjClass* level);
s32 level_hit_segment(ObjClass* level, Vec4 from, Vec4 to);
s32 level_touch_bounds(ObjClass* level, Vec4 center, f32 radius);
s32 level_touch_spheres(ObjClass* level, Vec4 center, f32 radius);
s32 level_hit_swept_sphere(ObjClass* level, Vec4 from, Vec4 move);
s32 level_hit_sphere(ObjClass* level, Vec4 center, f32 radius);
void level_toggle_bit(ObjClass* level, u32 bit);
void level_listed_slot34(ObjClass* level);
void level_listed_slot40(ObjClass* level, u32 arg);
void level_listed_slot48(ObjClass* level, u32 of);
s32 level_listed_extent(ObjClass* level, Vec4* min, Vec4* max);

f32 segment_closest_points(Vec4 a0, Vec4 a1, Vec4 b0, Vec4 b1, f32* s, f32* t, Vec4* on_a, Vec4* on_b);

}
