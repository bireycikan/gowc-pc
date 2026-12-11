#pragma once
#include "gow1/orb/effect_handle.h"
#include "gow1/vfs/tweak_template.h"

namespace gowc::mem { struct Pool; }

namespace gowc::orb {

enum : u32 {
    kArrowGravity = 0x01,
    kArrowDeflect = 0x02,
    kArrowBlockDown = 0x04,
    kArrowStraightBack = 0x08,
    kArrowIgnoreInvulnerable = 0x10,
    kArrowAttachHitEffect = 0x20,
};

struct ArrowTemplate : vfs::TemplateInstance {
    be<f32> life_span;          // 0x14
    be<f32> stuck_time;         // 0x18
    be<f32> impulse;            // 0x1c
    be<s32> context;            // 0x20
    be<f32> velocity;           // 0x24
    be<f32> homing;             // 0x28
    be<f32> gravity;            // 0x2c
    be<u32> flags;              // 0x30
    be<s16> concussion;         // 0x34
    be<s16> damage;             // 0x36
    char go_name[0x18];         // 0x38
    char trail_name[0x18];      // 0x50
    char uw_trail_name[0x18];   // 0x68
    char hit_sounds[7][0x18];   // 0x80
    char hit_effect[0x18];      // 0x128
    char block_sound[0x18];     // 0x140
    be<s32> bright_filter;      // 0x158
    be<s32> dark_filter;        // 0x15c
    be<s32> fog_template;       // 0x160
    be<s32> flash_freq;         // 0x164
    be<f32> fog_flash_time;     // 0x168
    be<u16> impulses[6];        // 0x16c
    u8 _178[0xa];
    be<s16> mfx_template;       // 0x182
    u8 _184[0xc];
};
GOWC_SIZE(ArrowTemplate, 0x190);

struct ArrowEmitterTemplate : vfs::TemplateInstance {
    be<s32> arrow_template;     // 0x14
    be<s32> count;              // 0x18
    be<f32> accuracy_radius;    // 0x1c
    be<f32> spread_angle;       // 0x20
    be<f32> muzzle_radius;      // 0x24
    u8 _28[4];
    char aim_joint[0x18];       // 0x2c
};
GOWC_SIZE(ArrowEmitterTemplate, 0x44);

enum : u32 {
    kArrowStuck = 0x1,
    kArrowUnderwater = 0x2,
    kArrowDropped = 0x4,
    kArrowConcussed = 0x8,
};

struct ArrowHandle : GameHandle {
    engine::Vec4 vel;                  // 0x0c
    engine::Vec4 aim;                  // 0x1c
    be<u32> target;                    // 0x2c
    be<u32> owner;                     // 0x30
    be<u32> team;                      // 0x34
    bep<engine::Instance> instance;    // 0x38
    be<f32> time;                      // 0x3c
    be<f32> gravity;                   // 0x40
    be<u32> trail;                     // 0x44
    bep<ArrowTemplate> tmpl;           // 0x48
    u8 _4c[4];
};
GOWC_SIZE(ArrowHandle, 0x50);

extern const GameHandleVt g_arrow_handle_vt;
extern bep<mem::Pool> g_arrow_pool;

void arrow_emitter_free(void* p);
void arrow_free(void* p);
void arrow_handle_free(void* p);
void arrow_handle_dtor(ArrowHandle* h);
void arrow_pool_destroy();
void arrow_pool_create();
void* arrow_handle_alloc();
s32 arrow_hit_filter(ArrowHandle* a);
s32 arrow_hit_report();
void arrow_play_sound(ArrowHandle* a, const char* name);
void arrow_handle_destroy(ArrowHandle* h);

be<f32>* arrow_aim(be<f32>* out, engine::Vec4 from, engine::Vec4 to, f32 speed, f32 gravity);
void arrow_move(ArrowHandle* h, engine::Mat4* m, f32 step);
void arrow_hit_effect(ArrowHandle* h, const engine::Mat4* m, engine::Instance* hit, s32 joint);
void arrow_construct(ArrowHandle* h, ArrowTemplate* t, u32 owner, engine::Vec4 pos, engine::Vec4 dir,
                     f32 gravity, u32 target, engine::Vec4 aim);
void arrow_emitter_fire(ArrowEmitterTemplate* em, engine::ObjClass* level, engine::Instance* from,
                        engine::Instance* target, engine::Vec4 aim, engine::Vec4 lead, s32 joint);
void arrow_concuss(ArrowHandle* h);
void arrow_hit(ArrowHandle* h);
void arrow_update(ArrowHandle* h);

}
