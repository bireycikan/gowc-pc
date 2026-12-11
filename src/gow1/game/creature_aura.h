#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct CreatureAura;

CreatureAura* aura_alloc(u32 size);
void aura_construct(CreatureAura* a, u8* owner);
void aura_reset(CreatureAura* a);
void aura_hide(CreatureAura* a, s32 slot);
void aura_show(CreatureAura* a, s32 slot);
void aura_release(CreatureAura* a);
void aura_slot_release(CreatureAura* a, s32 slot);
u32 aura_put_away(const CreatureAura* a);
void aura_put_away_all(CreatureAura* a);

void effect_mark_running(u8* e);
void effect_set_grounded(u8* e, s32 on);
void effect_halt(u8* e);
void effect_stop(u8* e);
void blade_fx_frame(void* effect);

void effect_destruct(u8* e);
}
