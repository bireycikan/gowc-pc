#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

void print_banner();
s32 auto_pan_effect(Effect* e, Handler* h);
void auto_pan(u32 handle, s32 pan, s32 dir, s32 time, s32 mode);
s32 set_user_data(u32 index, u32 value);
u32 get_user_data(u32 index);
f32 get_time_scale();
u32 get_time_scale_flags();
s32 is_sound_system_started();
u32 get_core_version();
s32 stop_sound_system();
s32 start_sound_system(u32 flags, s32 tick_priority, s32 synth_arg, s32 lfo_interval);
void retune_voices();
s32 set_time_scale_flags(u32 flags);
s32 set_time_scale(f32 scale);

}
