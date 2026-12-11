#pragma once
#include "gowc/types.h"

namespace gowc::spu::mix {

f32 ramp(const f32* src, f32* dst, u32 count, f32 g0, f32 dg);

struct Biquad4 {
    f32 a1[4], a2[4];         // 0x00
    f32 b0[4], b1[4], b2[4];  // 0x20
    f32 x2[4], x1[4];         // 0x50
    f32 y2[4], y1[4];         // 0x70
};
static_assert(sizeof(Biquad4) == 0x90);

void biquad4(const be<s32>* types, Biquad4& q, const f32* in, f32* out, u32 frames);
f32 biquad_lane(Biquad4& q, u32 lane, f32 x);

}
