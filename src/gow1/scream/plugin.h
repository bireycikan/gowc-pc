#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

s32 synth_update_callback();
s32 synth_tick_callback();
Plugin* find_plugin(u32 id);
s32 scale_1524_741(s32 v);
u32 get_scream_version();
void set_error_callback(void (*cb)(s32, u32, u32, u32, u32));
void set_sound_callbacks(SoundCallbacks* cb);
s32 plugin_call(u32 id, s32 func, u32 a, u32 b);
s32 plugin_call5(u32 id, s32 func, u32 a, u32 b, u32 c, u32 d, u32 e);
s32 unregister_plugin(Plugin* p);
s32 register_plugin(Plugin* p);

}
