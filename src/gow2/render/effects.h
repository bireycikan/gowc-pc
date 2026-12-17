#pragma once
#include "gow1/mem/frame_arena.h"
#include "gow1/render/render_cmd.h"

namespace gowc::engine {
struct C4Obj;
}

namespace gowc::render {

struct EffectKey {
    bep<EffectKey> next;   // 0x00
    bep<EffectKey> prev;   // 0x04
    be<u32> owner;         // 0x08
    be<s32> key;           // 0x0c
    be<f32> value;         // 0x10
};
GOWC_SIZE(EffectKey, 0x14);

struct RenderEffect : RenderCmd {
    bep<const char> name;        // 0x18
    bep<EffectKey> keys;         // 0x1c
    bep<EffectKey> keys_tail;    // 0x20
    be<u32> list2, list2_tail;   // 0x24
    u8 enabled;                  // 0x2c
    u8 _2d[3];
    be<u32> _30;                 // 0x30
};
GOWC_SIZE(RenderEffect, 0x34);

struct BloomParams {
    u8 _00[0x10];
    be<f32> color[3][4];   // 0x10
    be<f32> _40;           // 0x40
    be<f32> _44;           // 0x44
    be<f32> _48;           // 0x48
    be<u32> mode;          // 0x4c
    be<f32> scale_x;       // 0x50
    be<f32> scale_y;       // 0x54
    be<u32> split;         // 0x58
};
GOWC_SIZE(BloomParams, 0x5c);

struct Bloom : RenderEffect {
    u8 _34[0x0c];
    BloomParams params;               // 0x40
    u8 _9c[4];
    be<u32> passes;                   // 0xa0
    be<u32> _a4;                      // 0xa4
    bep<mem::DoubleArena> arena;      // 0xa8
    bep<mem::DoubleArena> arena_big;  // 0xac
};
GOWC_SIZE(Bloom, 0xb0);

struct EffectTint {
    be<f32> color[3][4];   // 0x50
    be<f32> _80;           // 0x80
    be<f32> _84;           // 0x84
    be<f32> _88;           // 0x88
    be<u32> _8c;           // 0x8c
};
GOWC_SIZE(EffectTint, 0x40);

struct CameraFilter : RenderEffect {
    u8 _34[0x1c];
    EffectTint tint;               // 0x50
    bep<mem::DoubleArena> arena;   // 0x90
    u8 _94[0x0c];
};
GOWC_SIZE(CameraFilter, 0xa0);

struct Fog : RenderEffect {
    u8 _34[0x18];
    be<u32> level;                   // 0x4c
    EffectTint tint;                 // 0x50
    be<f32> scroll_rate[3];          // 0x90
    be<f32> strength;                // 0x9c
    char material[0x18];             // 0xa0
    be<s32> mode;                    // 0xb8
    be<s32> light_level;             // 0xbc
    be<s32> layered;                 // 0xc0
    u8 _c4[0x0c];
    be<f32> mtx[16];                 // 0xd0
    be<s32> _110[3];                 // 0x110
    be<f32> _11c;                    // 0x11c
    be<s32> _120;                    // 0x120
    bep<mem::DoubleArena> arenas[3]; // 0x124
    bep<u8> cluts;                   // 0x130
    bep<u8> clut2;                   // 0x134
    be<u32> _138;                    // 0x138
    char material_seen[0x18];        // 0x13c
    be<u32> texture;                 // 0x154
    be<u32> level_seen;              // 0x158
    be<f32> step[4];                 // 0x15c
    be<f32> roll;                    // 0x16c
    be<f32> u[4];                    // 0x170
    be<f32> v[4];                    // 0x180
    be<u32> on;                      // 0x190
    u8 _194[0x0c];
};
GOWC_OFFSET(Fog, level, 0x4c);
GOWC_OFFSET(Fog, material, 0xa0);
GOWC_OFFSET(Fog, mtx, 0xd0);
GOWC_OFFSET(Fog, material_seen, 0x13c);
GOWC_OFFSET(Fog, step, 0x15c);
GOWC_OFFSET(Fog, u, 0x170);
GOWC_OFFSET(Fog, on, 0x190);
GOWC_SIZE(Fog, 0x1a0);

struct WarpBuffers {
    u8 _00[0x10];
    be<s32> rel[10];   // 0x10
    u8 ready;          // 0x38
    u8 _39[3];
    u8* buf(int i) {
        const s32 v = rel[i];
        return v == 0 ? nullptr : ptr<u8>(u32(addr_of(&rel[i]) + u32(v)));
    }
};
GOWC_SIZE(WarpBuffers, 0x3c);
void warp_state_construct(u8* s);         // 0x2c803c
void warp_buffers_reset2(WarpBuffers* w);  // 0x2c80ec

struct WarpCell {
    be<f32> d[4];      // 0x00
    be<u32> color;     // 0x10
};

struct FSWarp : RenderEffect {
    WarpBuffers bufs;                // 0x34
    be<f32> draw_v[5][4];            // 0x70
    be<f32> draw_f;                  // 0xc0
    be<f32> _c4;                     // 0xc4
    be<f32> pos[4];                  // 0xc8
    be<s16> _d8;                     // 0xd8
    be<s16> _da;
    be<s16> _dc;                     // 0xdc
    be<u16> _de;                     // 0xde
    be<s32> cols;                    // 0xe0
    be<s32> rows;                    // 0xe4
    bep<WarpCell> grid;              // 0xe8
    be<u32> _ec;                     // 0xec
    be<u32> _f0;                     // 0xf0
    be<s32> _f4;                     // 0xf4
    be<u64> _f8;                     // 0xf8
    be<u32> _100;                    // 0x100
    bep<mem::DoubleArena> arena;     // 0x104
};
GOWC_SIZE(FSWarp, 0x108);

struct SpareTargetCmd : RenderCmd {
    be<u32> restored;              // 0x18
    be<u32> save;                  // 0x1c
    bep<mem::DoubleArena> arena;   // 0x20
};
GOWC_SIZE(SpareTargetCmd, 0x24);

void render_effect_construct(RenderEffect* e, u32 mask);   // 0x278bfc
void render_effect_keys_clear(RenderEffect* e);            // 0x2782a8
void render_effect_claim(RenderEffect* e, u32 kind);       // 0x278294
EffectKey* render_effect_key_add(RenderEffect* e, s32 key, u32 owner, f32 value);   // 0x2783a0
void render_effect_ramps2(RenderEffect* e);                  // 0x278914
void bloom_construct(void* fx, u32 mask);          // 0x2c6518
void fswarp_construct(void* fx, u32 mask);         // 0x2cd8d8
void spare_target_cmd_construct(void* fx, u32 mask);   // 0x2cdf4c
void camera_filter_construct(void* fx, u32 mask);  // 0x2c74c8
void fog_construct(void* fx, u32 mask);            // 0x2c4da0
void effect_script_activate2(engine::C4Obj* o);    // 0x4257a8
void effect_script_release2(engine::C4Obj* o);     // 0x4257e4
void bloom_script_run2(engine::C4Obj* o);          // 0x425c18
void fswarp_script_run2(engine::C4Obj* o);         // 0x425d20
void camera_filter_script_run2(engine::C4Obj* o);  // 0x425a08
void fog_script_run2(engine::C4Obj* o);            // 0x425b10

}
