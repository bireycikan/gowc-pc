#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::game { struct WatchedXform; }

namespace gowc::foe {

using game::WatchedXform;

s32 grid_cell_of(const WatchedXform* w, engine::Vec4 p);                         // 0xd8e8c
void grid_shadow(WatchedXform* w);                                                // 0xd921c
u32 grid_cell_blocked(const WatchedXform* w, s32 i);                              // 0xda998
u32 grid_sites_changed();
void grid_place(WatchedXform* w, const engine::Mat4* joint, engine::Mat4 m);     // 0xdac14
s32 grid_neighbour(const WatchedXform* w, s32 cell, s32 dir);                     // 0xd9658
s32 grid_random_cell(f32 radius, const WatchedXform* w, const u32* avoid, s32 tries);   // 0xd9864
s32 grid_any_free_cell(const WatchedXform* w, s32 tries);                         // 0x3606ec
s32 grid_free_cell(f32 radius, const WatchedXform* w, s32 cell);                  // 0xd9b08
s32 grid_path_next(const WatchedXform* w, s32 from, s32 to);                      // 0xda214
void grid_free(void* w);                                                          // 0xd906c
void* grid_alloc(u32 size);                                                       // 0xd90f4

}
