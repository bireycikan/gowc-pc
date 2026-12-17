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

extern const GameHandleVt g_arrow_handle_vt;   // 0x4d2400
extern bep<mem::Pool> g_arrow_pool;   // 0x53b610

void arrow_emitter_free(void* p);                  // 0xaa1d0
void arrow_free(void* p);                          // 0xaa200
void arrow_handle_free(void* p);                   // 0xaa230
void arrow_handle_dtor(ArrowHandle* h);            // 0xaa260
void arrow_pool_destroy();                         // 0xaa3bc
void arrow_pool_create();                          // 0xaa3f8
void* arrow_handle_alloc();                        // 0xaa468
s32 arrow_hit_filter(ArrowHandle* a);              // 0xaa4d8
s32 arrow_hit_report();                            // 0xaa6f0
void arrow_play_sound(ArrowHandle* a, const char* name);   // 0xaa6fc
void arrow_handle_destroy(ArrowHandle* h);         // 0xab298

be<f32>* arrow_aim(be<f32>* out, engine::Vec4 from, engine::Vec4 to, f32 speed, f32 gravity);   // 0xab30c
void arrow_move(ArrowHandle* h, engine::Mat4* m, f32 step);        // 0xab528
void arrow_hit_effect(ArrowHandle* h, const engine::Mat4* m, engine::Instance* hit, s32 joint);   // 0xab7b8
void arrow_construct(ArrowHandle* h, ArrowTemplate* t, u32 owner, engine::Vec4 pos, engine::Vec4 dir,
                     f32 gravity, u32 target, engine::Vec4 aim);   // 0xabd70
void arrow_emitter_fire(ArrowEmitterTemplate* em, engine::ObjClass* level, engine::Instance* from,
                        engine::Instance* target, engine::Vec4 aim, engine::Vec4 lead, s32 joint);   // 0xac1dc
void arrow_concuss(ArrowHandle* h);                // 0xacf48
void arrow_hit(ArrowHandle* h);                    // 0xad208
void arrow_update(ArrowHandle* h);                 // 0xae594

}
