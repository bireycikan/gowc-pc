#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine { struct C4Obj; }

namespace gowc::magic {

void scream_tweak_48_init(u8* t);   // 0xf8588
engine::Vec4 scream_axis(const u8* tweak, const engine::Mat4* m);   // 0xf841c
void scream_free_48(void* p);       // 0xf861c
void scream_free_44(void* p);       // 0xf864c
void scream_free_50(void* p);       // 0xf867c
void* scream_alloc_48();            // 0xf86ac
void* scream_alloc_44();            // 0xf8728
void* scream_alloc_50();            // 0xf87a4
void follow_shock_run(engine::C4Obj* o);    // 0xf8820
void scr_spawn(engine::C4Obj* o);           // 0xf8bb8
s32 scream_report();                        // 0xf9084
void scr_follow_player(engine::C4Obj* o);   // 0xf94c0
void scr_sonic_scream(engine::C4Obj* o);    // 0xf9940

}
