#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

void grain_debug_name(SoundHandler* h, const char* name);   // 0x3e2468
s32 do_grain(SoundHandler* h);                              // 0x3e27f8
s32 sound_run_grains(SoundHandler* h);                      // 0x3e29b0

s32 grain_reverb(SoundHandler* h, SFX* sfx, Grain* g);                 // 0x3e24b8
s32 grain_on_stop_marker(SoundHandler* h, SFX* sfx, Grain* g);         // 0x3e24e0
s32 grain_wait_for_voices(SoundHandler* h, SFX* sfx, Grain* g);        // 0x3e2530
s32 grain_marker(SoundHandler* h, SFX* sfx, Grain* g);                 // 0x3e25a8
s32 grain_test_register(SoundHandler* h, SFX* sfx, Grain* g);          // 0x3e25d0
s32 grain_stop_sound(SoundHandler* h, SFX* sfx, Grain* g);             // 0x3e2708
s32 grain_loop_start(SoundHandler* h, SFX* sfx, Grain* g);             // 0x3e2730
s32 grain_control_null(SoundHandler* h, SFX* sfx, Grain* g);           // 0x3e2758
s32 grain_xref_num(SoundHandler* h, SFX* sfx, Grain* g);               // 0x3e2780
s32 grain_xref_id(SoundHandler* h, SFX* sfx, Grain* g);                // 0x3e27a8
s32 grain_null(SoundHandler* h, SFX* sfx, Grain* g);                   // 0x3e27d0
s32 grain_invalid(SoundHandler* h, SFX* sfx, Grain* g);                // 0x3e2af0
s32 grain_play_cycle(SoundHandler* h, SFX* sfx, Grain* g);             // 0x3e2b30
s32 grain_loop_continue(SoundHandler* h, SFX* sfx, Grain* g);          // 0x3e2c28
s32 grain_loop_end(SoundHandler* h, SFX* sfx, Grain* g);               // 0x3e2d28
s32 grain_ducker(SoundHandler* h, SFX* sfx, Grain* g);                 // 0x3e2e30
s32 grain_copy_register(SoundHandler* h, SFX* sfx, Grain* g);          // 0x3e2ed0
s32 grain_add_register(SoundHandler* h, SFX* sfx, Grain* g);           // 0x3e3030
s32 grain_goto_marker(SoundHandler* h, SFX* sfx, Grain* g);            // 0x3e3170
s32 grain_dec_register(SoundHandler* h, SFX* sfx, Grain* g);           // 0x3e32e8
s32 grain_inc_register(SoundHandler* h, SFX* sfx, Grain* g);           // 0x3e33f8
s32 grain_set_register(SoundHandler* h, SFX* sfx, Grain* g);           // 0x3e3508
s32 grain_add_pitchbend(SoundHandler* h, SFX* sfx, Grain* g);          // 0x3e35d0
s32 grain_set_pitchbend(SoundHandler* h, SFX* sfx, Grain* g);          // 0x3e36c0
s32 grain_stop_child_sound(SoundHandler* h, SFX* sfx, Grain* g);       // 0x3e3758
s32 grain_goto_random_marker_ex(SoundHandler* h, SFX* sfx, Grain* g);  // 0x3e38d8
s32 grain_goto_random_marker(SoundHandler* h, SFX* sfx, Grain* g);     // 0x3e3e30
s32 grain_set_register_random(SoundHandler* h, SFX* sfx, Grain* g);    // 0x3e3ff0
s32 grain_random_pitchbend(SoundHandler* h, SFX* sfx, Grain* g);       // 0x3e40f8
s32 grain_delay(SoundHandler* h, SFX* sfx, Grain* g);                  // 0x3e41f8
s32 grain_random_delay(SoundHandler* h, SFX* sfx, Grain* g);           // 0x3e43f8
s32 grain_random_play_ex(SoundHandler* h, SFX* sfx, Grain* g);         // 0x3e4470
s32 grain_random_play(SoundHandler* h, SFX* sfx, Grain* g);            // 0x3e4948
s32 grain_stream_volumes_ex(SoundHandler* h, SFX* sfx, Grain* g);      // 0x3e4ac8
s32 grain_stream_volumes(SoundHandler* h, SFX* sfx, Grain* g);         // 0x3e4be8

}
