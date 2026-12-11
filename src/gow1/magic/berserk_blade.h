#pragma once
#include "gowc/types.h"

namespace gowc::engine { struct C4Obj; struct ObjClass; struct Instance; }

namespace gowc::magic {

extern be<u32> g_berserk_blade_kept;
extern bep<engine::Instance> g_berserk_blade;
extern be<u32> g_berserk_blade_hidden;

void flash_sprite_release(engine::C4Obj* o);
engine::ObjClass* berserk_level();
void berserk_blade_keep(u32 keep);
void berserk_blade_free(void* p);
void* berserk_blade_alloc();
void scr_flash_sprite(engine::C4Obj* o);
void scr_hide_attachments(engine::C4Obj* o);
void scr_first_time_msg(engine::C4Obj* o);
void scr_detach_from_wall(engine::C4Obj* o);
void hide_blade_release(engine::C4Obj* o);
void scr_hide_berserk_blade(engine::C4Obj* o);
void scr_show_attachments(engine::C4Obj* o);
void scr_commend(engine::C4Obj* o);
void scr_clear_radius(engine::C4Obj* o);
void scr_add_item(engine::C4Obj* o);
void scr_berserk_blade_fx(engine::C4Obj* o);
void scr_deduct_item(engine::C4Obj* o);
void berserk_blade_enable(u32 on);
void scr_disable_berserk_blade(engine::C4Obj* o);
void scr_enable_berserk_blade(engine::C4Obj* o);

}
