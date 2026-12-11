#pragma once
#include "gow1/engine/object.h"

namespace gowc::rope { struct Creature; }

namespace gowc::game {
struct PlayerCtl;

engine::Vec4* aim_dir_across(engine::Vec4* out, PlayerCtl* p, u32 h, engine::Vec4 from, engine::Vec4 up);
s32 found_collect_any();
be<u32>* player_found(be<u32>* out, PlayerCtl* p, s32 i);
s32 sphere_in_view(engine::Vec4 s);
s32 combo_target_collect();
be<u32>* player_combo_reaim(be<u32>* out, PlayerCtl* p, u32 cur, f32 range);
s32 player_find_around(PlayerCtl* p, f32 radius, u32 kind, rope::Creature* except);
void player_pad_desc_set(PlayerCtl* p, u32 i);

void player_gain(PlayerCtl* p, f32 health, f32 magic, f32 orbs);
s32 player_health_level_up(PlayerCtl* p);
void player_stats_refill(PlayerCtl* p, u32 all);
void player_magic_spend(PlayerCtl* p, f32 amount);
engine::Vec4* player_point_on_screen(engine::Vec4* out, engine::Vec4 p);
void player_item_take(PlayerCtl* p, u32 item, s32 count, u32 arg);
void player_offer_nearest(PlayerCtl* p, u32 id, engine::Vec4 at, u32 arg);
void player_stats_from_game(PlayerCtl* p);
u8 player_stat_get(PlayerCtl* p, u32 stat);
u32 player_stat_max(PlayerCtl* p, u32 stat);
}
