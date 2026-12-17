#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct View;
struct DrawSystem;

struct RenderCmd;
struct RenderCmdVt {
    void (*dtor)(RenderCmd* self);              // 0x00
    void (*destroy)(RenderCmd* self);           // 0x04
    void (*apply)(RenderCmd* self, View* view); // 0x08
    u32 (*pending)(RenderCmd* self);            // 0x0c
};

struct RenderCmd {
    bep<const RenderCmdVt> vt;   // 0x00
    bep<RenderCmd> next;         // 0x04
    bep<RenderCmd> prev;         // 0x08
    be<u32> mask;                // 0x0c
    be<u32> flags;               // 0x10
    be<s32> priority;            // 0x14
};
GOWC_SIZE(RenderCmd, 0x18);

struct RenderStateCmd : RenderCmd {
    be<u64> _18;          // 0x18
    be<u32> _20;          // 0x20
    be<u32> _24;          // 0x24
    be<u32> keep_color;   // 0x28
    be<u32> keep_depth;   // 0x2c
};
GOWC_SIZE(RenderStateCmd, 0x30);

extern const RenderCmdVt g_render_cmd_vt;   // 0x4d1f20
u32 render_cmd_pending(RenderCmd* c);       // 0x356bf4
void render_cmd_dtor(RenderCmd* c);         // 0x356cfc
void render_cmd_destroy(RenderCmd* c);      // 0x356ccc
void render_cmd_apply_nop(RenderCmd* c, View* view);   // 0x356bf0

void render_state_cmd_construct(RenderStateCmd* c, u32 mask, u32 a, u32 b, u32 keep_color, u64 e, u32 keep_depth);   // 0x1425e0
void render_value_cmd_construct(RenderCmd* c, u32 mask);                                                     // 0x142580
void draw_link(DrawSystem* s, u32 group, u32 slot, s32 priority, RenderCmd* c);                             // 0x19abec
void fog_layer_draw(void* texture, u32 layered, s32 mode, const be<f32>* u, const be<f32>* v,
                    const be<f32>* layers, const void* light_set);                                            // 0x151c84
void draw_unlink(DrawSystem* s, u32 group, u32 slot, RenderCmd* c);                                         // 0x19ac7c
void frame_tables_construct(u8* t);   // 0x1e5554
void empty_construct(void*);          // 0x1d8438

}
