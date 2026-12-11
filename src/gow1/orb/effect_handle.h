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

extern const GameHandleVt g_game_handle_vt;

void handle_set_construct(HandleSet* s, void* level);
void handle_set_clear(HandleSet* s, u32 kind);
void handle_set_add(HandleSet* s, GameHandle* h);
void handle_set_destruct(HandleSet* s);
void handle_set_update(HandleSet* s);
void handles_clear_kind(u32 kind);
void handle_register(GameHandle* h);
void handles_update();
void handles_release_level(void* level);

void game_handle_destruct(GameHandle* h);
void spawn_handle_destruct(SpawnHandle* h);

void effect_spawn_def(SpawnHandle* h, const void* def, engine::Mat4 m, engine::Instance* parent, s32 joint);
void effect_spawn_named(SpawnHandle* h, const char* name, engine::Mat4 m, engine::Instance* parent, s32 joint);
void effect_construct_named(EffectHandle* h, const char* name, engine::Mat4 m, engine::Instance* parent, s32 joint);
void effect_construct_def(EffectHandle* h, const void* def, engine::Mat4 m, engine::Instance* parent, s32 joint);
void effect_construct_named_up(EffectHandle* h, const char* name, engine::Vec4 pos, engine::Vec4 up,
                               engine::Instance* parent, s32 joint);
void effect_construct_def_up(EffectHandle* h, const void* def, engine::Vec4 pos, engine::Vec4 up,
                             engine::Instance* parent, s32 joint);
void effect_construct_def_identity(EffectHandle* h, const void* def);
void effect_construct_named_identity(EffectHandle* h, const char* name);
void anim_effect_construct_named(AnimEffectHandle* h, const char* name, engine::Mat4 m, engine::Instance* parent,
                                 s32 joint);
void anim_effect_construct_def(AnimEffectHandle* h, const void* def, engine::Mat4 m, engine::Instance* parent,
                               s32 joint);
void anim_effect_construct_named_up(AnimEffectHandle* h, const char* name, engine::Vec4 pos, engine::Vec4 up,
                                    engine::Instance* parent, s32 joint);
void anim_effect_construct_def_up(AnimEffectHandle* h, const void* def, engine::Vec4 pos, engine::Vec4 up,
                                  engine::Instance* parent, s32 joint);
void anim_effect_construct_def_identity(AnimEffectHandle* h, const void* def);
void anim_effect_construct_named_identity(AnimEffectHandle* h, const char* name);

EffectHandle* effect_handle_alloc();
AnimEffectHandle* anim_effect_handle_alloc();
void effect_handle_free(void* p);
void anim_effect_handle_free(void* p);

void effect_set_rate(EffectHandle* h, f32 scale);
void effect_set_velocity(EffectHandle* h, engine::Vec4 v);
void effect_set_target(EffectHandle* h, void* target);
void* effect_target(EffectHandle* h);
void* effect_emitter(EffectHandle* h, s32 i);
void effect_reset_translates(EffectHandle* h, engine::Vec4 pos);

void model_bone_weights(engine::Model* m, BoneWeights* out);

}
