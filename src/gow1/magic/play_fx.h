#pragma once
#include "gowc/types.h"

namespace gowc::engine { struct C4Obj; }

namespace gowc::magic {

void driven_anim_reset(engine::C4Obj* o);
void play_fx_free(void* p);
void scr_switch_nav_banks(engine::C4Obj* o);
void driven_anim_follow(engine::C4Obj* o);
void scr_send_break_event(engine::C4Obj* o);
void play_fx_release(engine::C4Obj* o);
void play_fx_frame(engine::C4Obj* o);
void play_fx_run(engine::C4Obj* o);
void scr_play_effect(engine::C4Obj* o);

}
