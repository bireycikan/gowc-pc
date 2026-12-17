#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine { struct C4Obj; }

namespace gowc::magic {

struct LightningStage {
    be<f32> damage_per_second;   // 0x00
    be<f32> magic_drain;         // 0x04
    be<f32> duration;            // 0x08
    be<f32> reach;               // 0x0c
    be<f32> mash_damage_scale;   // 0x10
    be<f32> mash_reach_scale;    // 0x14
    be<f32> mashometer_drain;    // 0x18
    be<f32> mashometer_max;      // 0x1c
    be<u32> allow_mashing;       // 0x20
    be<f32> tint[3];             // 0x24
    be<s16> bright_filter;       // 0x30
    be<s16> dark_filter;         // 0x32
    be<s16> flash_freq;          // 0x34
    be<s16> fog_template;        // 0x36
};
GOWC_SIZE(LightningStage, 0x38);

struct LightningTuning {
    be<s16> damage_freq;         // 0x00
    u8 _02[2];
    be<f32> mash_max_spin;       // 0x04
    be<f32> movement_speed;      // 0x08
    be<s16> from_above_bolt_freq;   // 0x0c
    u8 _0e[2];
    char hit_sound[0x18];        // 0x10
    be<s32> hit_context;         // 0x28
};
GOWC_SIZE(LightningTuning, 0x2c);

struct LightningBeam {
    bep<engine::Instance> bolt;  // 0x00
    be<u32> target;              // 0x04
    be<f32> timer;               // 0x08
};
GOWC_SIZE(LightningBeam, 0x0c);
extern LightningBeam g_lightning_beams[5];   // 0x561fc8

struct LightningStrikes {
    bep<engine::Instance> strike[4];   // 0x00
    bep<engine::Instance> radius;      // 0x10
};
GOWC_SIZE(LightningStrikes, 0x14);
extern LightningStrikes g_lightning_strikes;   // 0x562004

struct LightningRun {
    be<s32> users;               // 0x00
    be<f32> strike_timer;        // 0x04
    be<s16> next_strike;         // 0x08
    u8 _0a[2];
    be<f32> mash;                // 0x0c
    be<f32> time;                // 0x10
    be<f32> radius_scale;        // 0x14
};
GOWC_SIZE(LightningRun, 0x18);
extern LightningRun g_lightning_run;   // 0x5620d4

bool lightning_active();                                                  // 0xe9d9c
void lightning_flash_start(s16 fog, s16 on, s16 off, s16 rate, f32 time);   // 0xe9eac
void lightning_beam_hit_object(LightningBeam* b, engine::Instance* in, u32 handle, f32 damage);   // 0xe9fd4
void lightning_beam_free(LightningBeam* b);                               // 0xea1ac
void lightning_stop();                                                    // 0xea1f4
void lightning_set_cancel(u32 on);                                        // 0xea394
engine::ObjClass* lightning_level();                                      // 0xea3a8
LightningBeam* lightning_beam(u32 i);                                     // 0xea424
void lightning_release(engine::C4Obj* o);                                 // 0xeac64
void lightning_beam_hit_creature(LightningBeam* b, void* target, u32 handle, f32 damage);   // 0xead48
void lightning_beam_update(LightningBeam* b);                             // 0xeb118
void scr_lightning(engine::C4Obj* o);                                     // 0xeb644

}
