#pragma once
#include "gowc/types.h"

namespace gowc::foe {

struct EnemyAi;

using AiCondition = u32(EnemyAi* a, u8* foe, u32 arg);

u8* dtree_pick(u8* tree, EnemyAi* a, u8* foe);
u8* dtree_walk(u8* tree, u8* node, EnemyAi* a, u8* foe);
u8* dt_choice_link(u8* choice);
u8* dt_choice_step(f32 dist, u8* choice, u8* tree, u32 unused, u16 room_a, u16 room_b);

u32 ai_foe_azimuth(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_bearing(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_distance(EnemyAi* a, u8* foe, u32 arg);
u32 ai_group_poke(EnemyAi* a, u8* foe, u32 arg);
u32 ai_self_motion(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_motion(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_in_front(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_on_side(EnemyAi* a, u8* foe, u32 arg);
u32 ai_self_meter(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_meter(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_move_kind1(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_above(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_side(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_ahead(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_height(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_on_top(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_still(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_attacking(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_flat_distance(EnemyAi* a, u8* foe, u32 arg);
u32 ai_self_bearing_from_foe(EnemyAi* a, u8* foe, u32 arg);
u32 ai_self_state(EnemyAi* a, u8* foe, u32 arg);
u32 ai_self_room(EnemyAi* a, u8* foe, u32 arg);
u32 ai_foe_move_id(EnemyAi* a, u8* foe, u32 arg);
u32 ai_group_free(EnemyAi* a, u8* foe, u32 arg);
u32 ai_spawner_ready(EnemyAi* a, u8* foe, u32 arg);
u32 ai_player_word88(EnemyAi* a, u8* foe, u32 arg);
u32 ai_player_half66(EnemyAi* a, u8* foe, u32 arg);

}
