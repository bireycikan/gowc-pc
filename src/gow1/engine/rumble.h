#pragma once
#include "gowc/types.h"

namespace gowc::engine {

enum : u32 {
    kWaveZero = 0,
    kWaveOne = 1,
    kWaveSine = 2,
    kWaveSquare = 3,
    kWaveTriangle = 4,
    kWaveRamp = 5,
    kWaveRampDown = 6,
};

struct RumbleModifier {
    be<u32> targets;           // 0x00
    be<s32> param;             // 0x04
    be<f32> add;               // 0x08
    be<f32> mul;               // 0x0c
    be<u32> replace;           // 0x10
};
GOWC_SIZE(RumbleModifier, 0x14);

struct RumbleEffect {
    be<f32> rate1;             // 0x00
    be<f32> amplitude1;        // 0x04
    be<f32> phase1;            // 0x08
    be<f32> offset1;           // 0x0c
    be<u32> wave1;             // 0x10
    be<f32> rate2;             // 0x14
    be<f32> level2;            // 0x18
    be<f32> phase2;            // 0x1c
    be<f32> offset2;           // 0x20
    be<u32> wave2;             // 0x24
    be<f32> attack;            // 0x28
    be<f32> decay;             // 0x2c
    be<f32> sustain;           // 0x30
    be<f32> release;           // 0x34
    RumbleModifier mods[4];    // 0x38
};
GOWC_SIZE(RumbleEffect, 0x88);

enum : s32 { kRumbleOff = 0, kRumbleAttack = 1, kRumbleDecay = 2, kRumbleSustain = 3, kRumbleRelease = 4 };

struct RumblePlayer {
    bep<u8> pad;                     // 0x00
    bep<const RumbleEffect> effect;  // 0x04
    be<f32> time;                    // 0x08
    be<f32> phase1;                  // 0x0c
    be<f32> phase2;                  // 0x10
    be<f32> params[4];               // 0x14
    u8 held;                         // 0x24
    u8 _25[3];
    be<s32> state;                   // 0x28
};
GOWC_SIZE(RumblePlayer, 0x2c);

extern const RumbleEffect g_rumble_none;   // 0x52b6b0

void rumble_player_construct(RumblePlayer* p, void* pad);               // 0x1c0058
void rumble_player_start(RumblePlayer* p, const RumbleEffect* e);       // 0x1c0084
void rumble_player_set_param(RumblePlayer* p, f32 value, s32 index);    // 0x1c00b0
void rumble_player_release(RumblePlayer* p);                            // 0x1c00c8
f32 rumble_wave(u32 shape, f32 phase);                                  // 0x1c00d4
void rumble_player_update(RumblePlayer* p);                             // 0x1c01a8
void pad_set_actuator(void* pad, u32 which, u32 value);                 // 0x1c05c8

}
