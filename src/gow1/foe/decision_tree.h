#pragma once
#include "gowc/types.h"

namespace gowc::foe {

struct EnemyAi;

using AiCondition = u32(EnemyAi* a, u8* foe, u32 arg);

u8* dtree_pick(u8* tree, EnemyAi* a, u8* foe);                      // 0x13b78
u8* dtree_walk(u8* tree, u8* node, EnemyAi* a, u8* foe);            // 0x13850
u8* dt_choice_link(u8* choice);                                     // 0xb7594
u8* dt_choice_step(f32 dist, u8* choice, u8* tree, u32 unused, u16 room_a, u16 room_b);   // 0xb7628

u32 ai_foe_azimuth(EnemyAi* a, u8* foe, u32 arg);         // 0x14990
u32 ai_foe_bearing(EnemyAi* a, u8* foe, u32 arg);         // 0x14848
u32 ai_foe_distance(EnemyAi* a, u8* foe, u32 arg);        // 0x1407c
u32 ai_group_poke(EnemyAi* a, u8* foe, u32 arg);          // 0x14034
u32 ai_self_motion(EnemyAi* a, u8* foe, u32 arg);         // 0x1402c
u32 ai_foe_motion(EnemyAi* a, u8* foe, u32 arg);          // 0x1365c
u32 ai_foe_in_front(EnemyAi* a, u8* foe, u32 arg);        // 0x144f4
u32 ai_foe_on_side(EnemyAi* a, u8* foe, u32 arg);         // 0x14558
u32 ai_self_meter(EnemyAi* a, u8* foe, u32 arg);          // 0x13fdc
u32 ai_foe_meter(EnemyAi* a, u8* foe, u32 arg);           // 0x136e4
u32 ai_foe_move_kind1(EnemyAi* a, u8* foe, u32 arg);      // 0x136ec
u32 ai_foe_above(EnemyAi* a, u8* foe, u32 arg);           // 0x13664
u32 ai_foe_side(EnemyAi* a, u8* foe, u32 arg);           // 0x135b0
u32 ai_foe_ahead(EnemyAi* a, u8* foe, u32 arg);           // 0x13548
u32 ai_foe_height(EnemyAi* a, u8* foe, u32 arg);          // 0x140d4
u32 ai_foe_on_top(EnemyAi* a, u8* foe, u32 arg);          // 0x1469c
u32 ai_foe_still(EnemyAi* a, u8* foe, u32 arg);           // 0x13760
u32 ai_foe_attacking(EnemyAi* a, u8* foe, u32 arg);       // 0x137b8
u32 ai_foe_flat_distance(EnemyAi* a, u8* foe, u32 arg);   // 0x147fc
u32 ai_self_bearing_from_foe(EnemyAi* a, u8* foe, u32 arg);   // 0x14a6c
u32 ai_self_state(EnemyAi* a, u8* foe, u32 arg);          // 0x13fc8
u32 ai_self_room(EnemyAi* a, u8* foe, u32 arg);           // 0x13f30
u32 ai_foe_move_id(EnemyAi* a, u8* foe, u32 arg);         // 0x14780
u32 ai_group_free(EnemyAi* a, u8* foe, u32 arg);          // 0x14430
u32 ai_spawner_ready(EnemyAi* a, u8* foe, u32 arg);       // 0x145bc
u32 ai_player_word88(EnemyAi* a, u8* foe, u32 arg);       // 0x14770
u32 ai_player_half66(EnemyAi* a, u8* foe, u32 arg);       // 0x13810

}
