#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

void print_banner();                       // 0x3d5430
s32 auto_pan_effect(Effect* e, Handler* h);   // 0x3d5508
void auto_pan(u32 handle, s32 pan, s32 dir, s32 time, s32 mode);   // 0x3d5730
s32 set_user_data(u32 index, u32 value);   // 0x3d5ac0
u32 get_user_data(u32 index);              // 0x3d5ae8
f32 get_time_scale();                      // 0x3d5b10
u32 get_time_scale_flags();                // 0x3d5b20
s32 is_sound_system_started();             // 0x3d5b30
u32 get_core_version();                    // 0x3d5b50
s32 stop_sound_system();                   // 0x3d5b58
s32 start_sound_system(u32 flags, s32 tick_priority, s32 synth_arg, s32 lfo_interval);   // 0x3d5c00
void retune_voices();                      // 0x3d5e00
s32 set_time_scale_flags(u32 flags);       // 0x3d6048
s32 set_time_scale(f32 scale);             // 0x3d60a8

}
