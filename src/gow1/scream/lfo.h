#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

s32 lfo_wave_off(LFOTracker* lfo, s32 phase);
s32 lfo_wave_cosine(LFOTracker* lfo, s32 phase);
s32 lfo_wave_square(LFOTracker* lfo, s32 phase);
s32 lfo_wave_triangle(LFOTracker* lfo, s32 phase);
s32 lfo_wave_saw(LFOTracker* lfo, s32 phase);
s32 lfo_wave_random(LFOTracker* lfo, s32 phase);
s32 lfo_step(LFOTracker* lfo, s32 ticks);
void lfo_remove(LFOTracker* lfo);
void remove_handler_lfos(Handler* h);
s32 lfo_add(LFOTracker* lfo);
void lfo_calc_range(LFOTracker* lfo);
u32 lfo_update(LFOTracker* lfo);
void lfo_run();
void lfo_start(LFOTracker* lfo);

}
