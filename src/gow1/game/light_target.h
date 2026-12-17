#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/render/render_cmd.h"

namespace gowc::mem { struct DoubleArena; }

namespace gowc::game {

struct LightSet {
    engine::Vec4 colour;      // 0x00
    engine::Vec4 vec_10;      // 0x10
    engine::Vec4 vec_20;      // 0x20
    be<u32> depth;            // 0x30
    be<s16> mode;             // 0x34
    u8 _36[2];
    be<u32> word_38;          // 0x38
    be<f32> scroll_u;         // 0x3c
    be<f32> scroll_v;         // 0x40
    be<f32> spin;             // 0x44
    be<u32> scale;            // 0x48
    be<f32> f4c, f50, f54;    // 0x4c
    be<f32> angle;            // 0x58
    be<f32> u[4];             // 0x5c
    be<f32> v[4];             // 0x6c
    bep<void> texture;        // 0x7c
    be<u32> stamp;            // 0x80
    be<u32> flags;            // 0x84
    bep<void> owner;          // 0x88
};
GOWC_SIZE(LightSet, 0x8c);

struct LightTarget : render::RenderCmd {
    engine::Mat4 xform;                   // 0x18
    bep<mem::DoubleArena> arenas[4];      // 0x58
    be<u32> _68;                          // 0x68
    LightSet own;                         // 0x6c
    bep<LightSet> set;                    // 0xf8
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(LightTarget, own, 0x6c);
GOWC_OFFSET(LightTarget, set, 0xf8);
#pragma clang diagnostic pop
GOWC_SIZE(LightTarget, 0xfc);

LightTarget* light_target();
void light_target_create(u8* level);                                            // 0x1434dc
void light_set_colour(LightSet* s, engine::Vec4 colour, u32 word_38, u32 depth, s32 mode);   // 0x142760
void light_set_layers(f32 a, f32 b, f32 c, LightSet* s, engine::Vec4 colour, engine::Vec4 v10,
                      engine::Vec4 v20);                                        // 0x142a20

}
