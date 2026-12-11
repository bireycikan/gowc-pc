#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine { struct C4Obj; }

namespace gowc::magic {

void scream_tweak_48_init(u8* t);
engine::Vec4 scream_axis(const u8* tweak, const engine::Mat4* m);
void scream_free_48(void* p);
void scream_free_44(void* p);
void scream_free_50(void* p);
void* scream_alloc_48();
void* scream_alloc_44();
void* scream_alloc_50();
void follow_shock_run(engine::C4Obj* o);
void scr_spawn(engine::C4Obj* o);
s32 scream_report();
void scr_follow_player(engine::C4Obj* o);
void scr_sonic_scream(engine::C4Obj* o);

}
