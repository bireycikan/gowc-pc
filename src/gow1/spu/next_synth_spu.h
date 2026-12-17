#pragma once
#include "gowc/types.h"
#include "gow1/scream/next_synth.h"

namespace gowc::spu::nsynth {

constexpr u32 kBlockFrames = 256;

struct SynthJob {
    f32* port;
    f32* fx;
    s32 count;
    u32 mode;
    u8* snap[8];
    u8* spu[8];
    u32 mask;
    const snd::nsynth::Panner* panner;
};
void synth_job(const SynthJob& job);   // @spu nsynth 08350

struct MixJob {
    f32* port;
    const u8* params;
    u8* state;
    u32 mask;
    const snd::nsynth::Panner* panner;
};
void mix_job(const MixJob& job);       // @spu nsynth 088b8

}
