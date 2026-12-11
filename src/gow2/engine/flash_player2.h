#pragma once

#include "gow1/engine/flash_player.h"

namespace gowc::engine {

struct FlashPlayer2 {
    Mat4 m0;                       // 0x000
    be<u16> cx[4];                 // 0x040
    u8 stack[0xc08];               // 0x048
    bep<u8> movie;                 // 0xc50
    bep<void> root;                // 0xc54
    bep<void> actions;             // 0xc58
    bep<void> actions_tail;        // 0xc5c
    bep<void> sources;             // 0xc60
    bep<Obj> model;                // 0xc64
    bep<void> view;                // 0xc68
    be<u32> start_ms;              // 0xc6c
    be<u32> _c70;                  // 0xc70
    be<u32> _c74;                  // 0xc74
    be<u32> same_frame;            // 0xc78
    be<u32> redraw;                // 0xc7c
    be<s32> frame;                 // 0xc80
    be<u32> ticks;                 // 0xc84
    be<s32> start;                 // 0xc88
    be<u32> pad[2];                // 0xc8c
    be<u32> pressed0, released0;   // 0xc94
    be<u32> pressed1, released1;   // 0xc9c
    u8 _ca4[0x10];                 // 0xca4
    be<u32> _cb4;                  // 0xcb4
    be<u32> _cb8;                  // 0xcb8
};
GOWC_OFFSET(FlashPlayer2, movie, 0xc50);
GOWC_OFFSET(FlashPlayer2, model, 0xc64);
GOWC_OFFSET(FlashPlayer2, start_ms, 0xc6c);
GOWC_OFFSET(FlashPlayer2, _cb8, 0xcb8);
GOWC_SIZE(FlashPlayer2, 0xcbc);

void* flash_alloc2(u32 size);
void flash_free2(void* p);
u32 sprite_of2(u32 o);
void flash_run_action2(u32 code, u32 obj);
f32 value_float2(u32 type, const void* v);
s32 value_bool2(u32 type, const void* v);
s32 get_variable2(u32 s, const char* name, u32* type, const void** val);
s32 set_variable2(u32 s, const char* name, u32 type, const void* v);
u32 sprite_new2(u32 parent, u32 name, u32 def, u32 p);
s32 flash_inst_remove_sprite2(u32 inst, u32 s);
u32 flash_inst_add_sprite2(u32 inst, u32 def);
void edit_release2(u32 o);
void place_matrix2(Mat4* out, u32 rec, const Mat4* m);
void flash_shape_draw2(u32 shape, u32 parent, u32 depth, const Mat4* m, const be<u16>* cx, s32 list, u32 extra);
void flash_sprite_update2(u32 def, u32 s, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag);
u32 flash_sprite_find2(u32 player, const char* name, u32 sprite);
void text_update2(u32 def, u32 o, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag);
void edit_update2(u32 def, u32 o, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag);

inline FlashPlayer2* player2(FlashInst* f) { return reinterpret_cast<FlashPlayer2*>(f->player.get()); }

}
