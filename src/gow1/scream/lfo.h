#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

s32 lfo_wave_off(LFOTracker* lfo, s32 phase);        // 0x3d6128
s32 lfo_wave_cosine(LFOTracker* lfo, s32 phase);     // 0x3d6130
s32 lfo_wave_square(LFOTracker* lfo, s32 phase);     // 0x3d61d0
s32 lfo_wave_triangle(LFOTracker* lfo, s32 phase);   // 0x3d61f8
s32 lfo_wave_saw(LFOTracker* lfo, s32 phase);        // 0x3d6268
s32 lfo_wave_random(LFOTracker* lfo, s32 phase);     // 0x3d6918
s32 lfo_step(LFOTracker* lfo, s32 ticks);            // 0x3d62c0
void lfo_remove(LFOTracker* lfo);                    // 0x3d6360
void remove_handler_lfos(Handler* h);                // 0x3d63f8
s32 lfo_add(LFOTracker* lfo);                        // 0x3d6450
void lfo_calc_range(LFOTracker* lfo);                // 0x3d64d8
u32 lfo_update(LFOTracker* lfo);                     // 0x3d65f8
void lfo_run();                                      // 0x3d6838
void lfo_start(LFOTracker* lfo);                     // 0x3d6a08

}
