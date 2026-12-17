#pragma once
#include "gowc/types.h"

namespace gowc::foe { struct CombatLink; }
namespace gowc::game {

struct CombatCtl;   // 0x208

CombatCtl* combat_ctl_alloc(u32 size);                    // 0xca9c4
void combat_ctl_construct(CombatCtl* c, u8* creature);    // 0xcd02c
void combat_ctl_set_file(CombatCtl* c, s32 n);            // 0xca3c8
void combat_ctl_stop(CombatCtl* c);                       // 0xccc44
void combat_ctl_set_move(CombatCtl* c, s16 move);         // 0xcae14
s32 combat_move_has_script(CombatCtl* c, const char* name);   // 0xcaa34
u8* stance_play_clip(f32 speed, f32 start, void* stance, u32 clip);   // 0xbbae8
const foe::CombatLink* combat_file_link(const u8* file, u16 move);
void combat_ctl_reset(CombatCtl* c);                      // 0xccf50

}
