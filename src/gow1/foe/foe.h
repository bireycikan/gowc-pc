#pragma once
#include "gowc/types.h"

namespace gowc::engine { struct C4Obj; struct Instance; struct ObjClass; struct Mat4; struct Vec4; }
namespace gowc::game { struct Game; }

namespace gowc::foe {

u8* handle_obj(u32 h);
u8* cmd_obj(engine::C4Obj* o);
u8* cmd_data(engine::C4Obj* o);
f32 cmd_half(engine::C4Obj* o, u32 off);

void scr_archer_shoot(engine::C4Obj* o);
void archer_shoot_run(engine::C4Obj* o);

void enemy_meter_set(game::Game* g, s32 i, u32 v);
void regen_bar_free(void* p);
void* regen_bar_alloc();
void scr_teleport(engine::C4Obj* o);
void scr_regen_health_bar(engine::C4Obj* o);

void balance_meter_defaults(u8* t);
void balance_meter_free(void* p);
void* balance_meter_alloc();
void scr_balance_meter_right(engine::C4Obj* o);
void scr_balance_meter(engine::C4Obj* o);

void grow_state_free(void* p);
void grow_char_free(void* p);
void grow_pool_destroy();
void grow_pool_create();
void* grow_state_alloc();
void grow_tell_gone(engine::C4Obj* o);
void scr_grow_timer(engine::C4Obj* o);

void concussion_state_free(void* p);
void concussion_tmpl_free(void* p);
void concussion_pool_destroy();
void concussion_pool_create();
void* concussion_state_alloc();
engine::Instance* concussion_burst(f32 damage, u32 target, engine::ObjClass* inner, engine::ObjClass* level,
                                   const void* tmpl, const engine::Mat4* at);
void scr_concussion_burst(engine::C4Obj* o);
void concussion_blocked(void* creature, const void* tmpl, engine::Vec4 dir);
f32 concussion_hit(void* creature, const void* state, const void* tmpl, engine::Vec4 dir);

u32 stick_zone(const u8* pad);
void timed_press_fail(engine::C4Obj* o);
void press_sound(const void* tmpl, const char* name, void* actor);
void timed_press_tmpl_free(void* p);
void repeat_press_tmpl_free(void* p);
void scr_reset_hud(engine::C4Obj* o);
void scr_timed_press(engine::C4Obj* o);
void scr_repeat_press(engine::C4Obj* o);

void sub_track_tmpl_free(void* p);
void scr_sub_track(engine::C4Obj* o);

}
