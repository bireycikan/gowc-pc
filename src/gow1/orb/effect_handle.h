#pragma once
#include "gowc/types.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"

namespace gowc::engine { struct SkipMap; struct Model; }

namespace gowc::orb {

enum : u32 {
    kHandleStop = 0x1,
    kHandleAttached = 0x2,
    kHandleDead = 0x80000000,
};

struct GameHandle;
struct GameHandleVt {
    void (*dtor)(GameHandle* self);          // 0x00
    void (*destroy)(GameHandle* self);       // 0x04
    s32 (*kind)(GameHandle* self);           // 0x08
    void (*update)(GameHandle* self);        // 0x0c
    void (*stop)(GameHandle* self);          // 0x10
};

struct GameHandle {
    bep<const GameHandleVt> vt;   // 0x00
    be<u32> flags;                // 0x04
    be<u32> handle;               // 0x08
};
GOWC_SIZE(GameHandle, 0x0c);

struct SpawnHandle : GameHandle {
    bep<engine::Instance> instance;   // 0x0c
};
GOWC_SIZE(SpawnHandle, 0x10);

using EffectHandle = SpawnHandle;

struct AnimEffectHandle;
struct AnimListenerVt {
    void (*clip_done)(void* self, u8* eval);   // 0x00
};
struct AnimEffectHandle : SpawnHandle {
    bep<const AnimListenerVt> listener;            // 0x10
    bfn<void(AnimEffectHandle*)> on_end;           // 0x14
    be<u16> clips_left;                            // 0x18
    u8 _1a[2];
};
GOWC_SIZE(AnimEffectHandle, 0x1c);

struct HandleSet {
    bep<engine::DList> lists[3];   // 0x00
    bep<void> level;               // 0x0c
};
GOWC_SIZE(HandleSet, 0x10);

struct BoneWeights {
    be<f32> length[32];   // 0x00
    u8 joint[32];         // 0x80
};
GOWC_SIZE(BoneWeights, 0xa0);

extern const GameHandleVt g_game_handle_vt;      // 0x4d2420

void handle_set_construct(HandleSet* s, void* level);   // 0xaee5c
void handle_set_clear(HandleSet* s, u32 kind);          // 0xaed60
void handle_set_add(HandleSet* s, GameHandle* h);       // 0xaef2c
void handle_set_destruct(HandleSet* s);                 // 0xaf15c
void handle_set_update(HandleSet* s);                   // 0xaf290
void handles_clear_kind(u32 kind);                      // 0xaefd4
void handle_register(GameHandle* h);                    // 0xaf044
void handles_update();                                  // 0xaf3cc
void handles_release_level(void* level);                // 0xaf504

void game_handle_destruct(GameHandle* h);               // 0x35b644
void spawn_handle_destruct(SpawnHandle* h);             // 0xb3ed4

void effect_spawn_def(SpawnHandle* h, const void* def, engine::Mat4 m, engine::Instance* parent, s32 joint);   // 0xb2fc8
void effect_spawn_named(SpawnHandle* h, const char* name, engine::Mat4 m, engine::Instance* parent, s32 joint);   // 0xb32c8
void effect_construct_named(EffectHandle* h, const char* name, engine::Mat4 m, engine::Instance* parent, s32 joint);   // 0xb3558
void effect_construct_def(EffectHandle* h, const void* def, engine::Mat4 m, engine::Instance* parent, s32 joint);   // 0xb39d8
void effect_construct_named_up(EffectHandle* h, const char* name, engine::Vec4 pos, engine::Vec4 up,
                               engine::Instance* parent, s32 joint);   // 0xb3f38
void effect_construct_def_up(EffectHandle* h, const void* def, engine::Vec4 pos, engine::Vec4 up,
                             engine::Instance* parent, s32 joint);     // 0xb4368
void effect_construct_def_identity(EffectHandle* h, const void* def);          // 0xb4d58
void effect_construct_named_identity(EffectHandle* h, const char* name);       // 0xb5038
void anim_effect_construct_named(AnimEffectHandle* h, const char* name, engine::Mat4 m, engine::Instance* parent,
                                 s32 joint);   // 0xb3870
void anim_effect_construct_def(AnimEffectHandle* h, const void* def, engine::Mat4 m, engine::Instance* parent,
                               s32 joint);     // 0xb3cf0
void anim_effect_construct_named_up(AnimEffectHandle* h, const char* name, engine::Vec4 pos, engine::Vec4 up,
                                    engine::Instance* parent, s32 joint);   // 0xb4218
void anim_effect_construct_def_up(AnimEffectHandle* h, const void* def, engine::Vec4 pos, engine::Vec4 up,
                                  engine::Instance* parent, s32 joint);     // 0xb4928
void anim_effect_construct_def_identity(AnimEffectHandle* h, const void* def);      // 0xb4fa8
void anim_effect_construct_named_identity(AnimEffectHandle* h, const char* name);   // 0xb5288

EffectHandle* effect_handle_alloc();             // 0xb2728
AnimEffectHandle* anim_effect_handle_alloc();    // 0xb26b8
void effect_handle_free(void* p);                // 0xb25fc
void anim_effect_handle_free(void* p);           // 0xb25cc

void effect_set_rate(EffectHandle* h, f32 scale);             // 0xb28a4
void effect_set_velocity(EffectHandle* h, engine::Vec4 v);    // 0xb291c
void effect_set_target(EffectHandle* h, void* target);        // 0xb29c0
void* effect_target(EffectHandle* h);                         // 0xb2798
void* effect_emitter(EffectHandle* h, s32 i);                 // 0xb281c
void effect_reset_translates(EffectHandle* h, engine::Vec4 pos);   // 0xb33c8

void model_bone_weights(engine::Model* m, BoneWeights* out);   // 0xb2c84

}
