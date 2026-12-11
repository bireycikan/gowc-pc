#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

void grain_debug_name(SoundHandler* h, const char* name);
s32 do_grain(SoundHandler* h);
s32 sound_run_grains(SoundHandler* h);

s32 grain_reverb(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_on_stop_marker(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_wait_for_voices(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_marker(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_test_register(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_stop_sound(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_loop_start(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_control_null(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_xref_num(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_xref_id(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_null(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_invalid(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_play_cycle(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_loop_continue(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_loop_end(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_ducker(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_copy_register(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_add_register(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_goto_marker(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_dec_register(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_inc_register(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_set_register(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_add_pitchbend(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_set_pitchbend(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_stop_child_sound(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_goto_random_marker_ex(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_goto_random_marker(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_set_register_random(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_random_pitchbend(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_delay(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_random_delay(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_random_play_ex(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_random_play(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_stream_volumes_ex(SoundHandler* h, SFX* sfx, Grain* g);
s32 grain_stream_volumes(SoundHandler* h, SFX* sfx, Grain* g);

}
