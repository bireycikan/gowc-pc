#pragma once
#include "gowc/types.h"

namespace gowc::engine { struct C4Obj; struct Instance; struct ObjClass; struct Mat4; struct Vec4; }
namespace gowc::game { struct Game; }

namespace gowc::foe {

u8* handle_obj(u32 h);
u8* cmd_obj(engine::C4Obj* o);
u8* cmd_data(engine::C4Obj* o);
f32 cmd_half(engine::C4Obj* o, u32 off);

void scr_archer_shoot(engine::C4Obj* o);     // 0xe0ac8
void archer_shoot_run(engine::C4Obj* o);     // 0xe0bf4

void enemy_meter_set(game::Game* g, s32 i, u32 v);
void regen_bar_free(void* p);                // 0xe12bc
void* regen_bar_alloc();                     // 0xe12ec
void scr_teleport(engine::C4Obj* o);         // 0xe16c0
void scr_regen_health_bar(engine::C4Obj* o); // 0xe18b8

void balance_meter_defaults(u8* t);          // 0xe2634
void balance_meter_free(void* p);            // 0xe2a50
void* balance_meter_alloc();                 // 0xe2a80
void scr_balance_meter_right(engine::C4Obj* o);   // 0xe2bb4
void scr_balance_meter(engine::C4Obj* o);    // 0xe2c04

void grow_state_free(void* p);               // 0xe30f8
void grow_char_free(void* p);                // 0xe3128
void grow_pool_destroy();                    // 0xe31d4
void grow_pool_create();                     // 0xe3210
void* grow_state_alloc();                    // 0xe3280
void grow_tell_gone(engine::C4Obj* o);       // 0xe32f0
void scr_grow_timer(engine::C4Obj* o);       // 0xe33f4

void concussion_state_free(void* p);         // 0xe4ac4
void concussion_tmpl_free(void* p);          // 0xe4af4
void concussion_pool_destroy();              // 0xe4ba0
void concussion_pool_create();               // 0xe4bdc
void* concussion_state_alloc();              // 0xe4c4c
engine::Instance* concussion_burst(f32 damage, u32 target, engine::ObjClass* inner, engine::ObjClass* level,
                                   const void* tmpl, const engine::Mat4* at);
void scr_concussion_burst(engine::C4Obj* o); // 0xe54c4
void concussion_blocked(void* creature, const void* tmpl, engine::Vec4 dir);   // 0xe49e0
f32 concussion_hit(void* creature, const void* state, const void* tmpl, engine::Vec4 dir);   // 0xe5eec

u32 stick_zone(const u8* pad);               // 0xe6e88
void timed_press_fail(engine::C4Obj* o);     // 0xe6ef0
void press_sound(const void* tmpl, const char* name, void* actor);   // 0xe7120
void timed_press_tmpl_free(void* p);         // 0xe726c
void repeat_press_tmpl_free(void* p);        // 0xe729c
void scr_reset_hud(engine::C4Obj* o);        // 0xe74c0
void scr_timed_press(engine::C4Obj* o);      // 0xe7a54
void scr_repeat_press(engine::C4Obj* o);     // 0xe8094

void sub_track_tmpl_free(void* p);           // 0xe8bdc
void scr_sub_track(engine::C4Obj* o);        // 0xe8c88

}
