#pragma once
#include "gowc/types.h"

namespace gowc::engine { struct C4Obj; struct ObjClass; struct Instance; }

namespace gowc::magic {

extern bep<engine::Instance> g_thunderbolt_bolt;
extern bep<engine::Instance> g_thunderbolt_charge;
extern u8 g_thunderbolt_triggers;
extern be<s16> g_thunderbolt_clips[7];
extern s8 g_thunderbolt_charging;
extern s8 g_thunderbolt_showing;
extern be<u32> g_thunderbolt_kept;
extern s8 g_thunderbolt_state;
extern s8 g_thunderbolt_count;
extern be<f32> g_thunderbolt_time;

struct ThunderboltStage {
    be<s32> arrow_emitter;       // 0x00
    be<f32> magic_drain;         // 0x04
    be<f32> playback_speed;      // 0x08
    be<f32> charge_time;         // 0x0c
    be<u32> allow_charging;      // 0x10
    struct Charge {
        be<s32> arrow_emitter;
        be<f32> threshold;
        be<f32> magic_drain;
    } charge[2];
};
GOWC_SIZE(ThunderboltStage, 0x2c);

s32 thunderbolt_shown();
void thunderbolt_trigger_release(engine::C4Obj* o);
void thunderbolt_clip_play(s32 clip, f32 weight);
void thunderbolt_clips_reset();
void thunderbolt_charge_release(engine::C4Obj* o);
void thunderbolt_clip_set(s32 clip, f32 weight, f32 phase);
void thunderbolt_remove();
void thunderbolt_show_release(engine::C4Obj* o);
engine::ObjClass* thunderbolt_level();
void thunderbolt_spawn();
void thunderbolt_keep(u32 keep);
void scr_playback_thunderbolt(engine::C4Obj* o);
void scr_trigger_thunderbolt(engine::C4Obj* o);
void scr_throw_thunderbolt(engine::C4Obj* o);
void scr_show_thunderbolt(engine::C4Obj* o);
void thunderbolt_find_clips();
void scr_charge_thunderbolt(engine::C4Obj* o);

}
