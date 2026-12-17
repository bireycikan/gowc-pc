#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::particle {

struct MotionConfig {
    be<f32> rot_weight;   // 0x00
    be<f32> pos_weight;   // 0x04
};

struct EmitterMotion {
    engine::Mat4 prev;           // 0x00
    engine::Mat4 cur;            // 0x40
    u8 first;                    // 0x80
    u8 _81[3];
    be<f32> dt_prev;             // 0x84
    be<f32> dt;                  // 0x88
    be<f32> dt_acc;              // 0x8c
    bep<const MotionConfig> cfg; // 0x90
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(EmitterMotion, first, 0x80);
GOWC_OFFSET(EmitterMotion, dt_prev, 0x84);
GOWC_OFFSET(EmitterMotion, cfg, 0x90);
#pragma clang diagnostic pop
GOWC_SIZE(EmitterMotion, 0x94);

struct ParticleScratch {
    engine::Mat4 base;   // 0x00
    engine::Mat4 lin;    // 0x40
    engine::Mat4 quad;   // 0x80
#if GOWC_GAME == 2
    engine::Vec4 vel_from;   // 0xc0
    engine::Vec4 vel_to;     // 0xd0
#endif
    engine::Mat4 cur;    // 0xc0
    engine::Mat4 vel;    // 0x100
};
GOWC_SIZE(ParticleScratch, GOWC_PICK(0x140, 0x160));
extern ParticleScratch g_particle_scratch;   // 0x6d173c

void motion_add_time(EmitterMotion* m, f32 dt);                    // 0x14ba34
void motion_reset(EmitterMotion* m);                               // 0x14c494
void motion_init(EmitterMotion* m, const MotionConfig* cfg);       // 0x14c554
EmitterMotion* motion_create();                                    // 0x1ed21c
void motion_push(EmitterMotion* m, const engine::Mat4* now);       // 0x14c56c
bool motion_moved(const EmitterMotion* m);                         // 0x14c290
s32 motion_steps(const EmitterMotion* m);                          // 0x14bfcc
void motion_fit(const EmitterMotion* m);                           // 0x14c930
void motion_eval(f32 t, const EmitterMotion* m, engine::Mat4* out);      // 0x14c0d8
void motion_velocity(engine::Vec4* out, const EmitterMotion* m, f32 t);  // 0x14bf48

}

extern "C" gowc::u8 g_00563a64[];
