#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct CreatureAura;

CreatureAura* aura_alloc(u32 size);                    // 0xbddc4
void aura_construct(CreatureAura* a, u8* owner);       // 0xbdec4
void aura_reset(CreatureAura* a);                      // 0xbd65c
void aura_hide(CreatureAura* a, s32 slot);             // 0xbde34
void aura_show(CreatureAura* a, s32 slot);             // 0xbde48
void aura_release(CreatureAura* a);                    // 0xbd9f0
void aura_slot_release(CreatureAura* a, s32 slot);     // 0xbd91c
u32 aura_put_away(const CreatureAura* a);              // 0xbde5c
void aura_put_away_all(CreatureAura* a);               // 0xbde6c

void effect_mark_running(u8* e);                       // 0xc1654
void effect_set_grounded(u8* e, s32 on);               // 0xc1664
void effect_halt(u8* e);                               // 0xc20e0
void effect_stop(u8* e);                               // 0xc22d4
void blade_fx_frame(void* effect);                     // 0xc7d0c

void effect_destruct(u8* e);   // 0xc22e8
}
