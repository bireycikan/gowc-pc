#pragma once
#include "gow1/scream/effects.h"
#include "gow1/scream/next_synth.h"

namespace gowc::spu::pan {

using snd::EffectPlacement;
using snd::nsynth::Panner;

void layout(Panner& p, u32 extra, u32 mode);
void assign(Panner& p, const EffectPlacement& pl, s32 count, be<s32>* out);
void gains(Panner& p, const EffectPlacement& pl, be<f32>* out, f32 level);

}
