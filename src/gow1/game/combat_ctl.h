#pragma once
#include "gowc/types.h"

namespace gowc::foe { struct CombatLink; }
namespace gowc::game {

struct CombatCtl;

CombatCtl* combat_ctl_alloc(u32 size);
void combat_ctl_construct(CombatCtl* c, u8* creature);
void combat_ctl_set_file(CombatCtl* c, s32 n);
void combat_ctl_stop(CombatCtl* c);
void combat_ctl_set_move(CombatCtl* c, s16 move);
s32 combat_move_has_script(CombatCtl* c, const char* name);
u8* stance_play_clip(f32 speed, f32 start, void* stance, u32 clip);
const foe::CombatLink* combat_file_link(const u8* file, u16 move);
void combat_ctl_reset(CombatCtl* c);

}
