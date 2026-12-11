#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::game { struct WatchedXform; }

namespace gowc::foe {

using game::WatchedXform;

s32 grid_cell_of(const WatchedXform* w, engine::Vec4 p);
void grid_shadow(WatchedXform* w);
u32 grid_cell_blocked(const WatchedXform* w, s32 i);
u32 grid_sites_changed();
void grid_place(WatchedXform* w, const engine::Mat4* joint, engine::Mat4 m);
s32 grid_neighbour(const WatchedXform* w, s32 cell, s32 dir);
s32 grid_random_cell(f32 radius, const WatchedXform* w, const u32* avoid, s32 tries);
s32 grid_any_free_cell(const WatchedXform* w, s32 tries);
s32 grid_free_cell(f32 radius, const WatchedXform* w, s32 cell);
s32 grid_path_next(const WatchedXform* w, s32 from, s32 to);
void grid_free(void* w);
void* grid_alloc(u32 size);

}
