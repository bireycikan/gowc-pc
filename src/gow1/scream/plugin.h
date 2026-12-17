#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

s32 synth_update_callback();               // 0x3d4e50
s32 synth_tick_callback();                 // 0x3d4e90
Plugin* find_plugin(u32 id);               // 0x3d4ef8
s32 scale_1524_741(s32 v);                 // 0x3d4f48
u32 get_scream_version();                  // 0x3d4f70
void set_error_callback(void (*cb)(s32, u32, u32, u32, u32));   // 0x3d4f80
void set_sound_callbacks(SoundCallbacks* cb);   // 0x3d4f90
s32 plugin_call(u32 id, s32 func, u32 a, u32 b);   // 0x3d5050
s32 plugin_call5(u32 id, s32 func, u32 a, u32 b, u32 c, u32 d, u32 e);   // 0x3d5150
s32 unregister_plugin(Plugin* p);          // 0x3d5280
s32 register_plugin(Plugin* p);            // 0x3d5370

}
