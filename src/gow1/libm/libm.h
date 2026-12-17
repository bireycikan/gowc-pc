#pragma once
#include "gowc/types.h"

namespace gowc::libm {

inline constexpr u32 kInvalid = 0x20000000;
inline constexpr u32 kDivByZero = 0x04000000;
inline constexpr u32 kOverflow = 0x10000000;
inline constexpr u32 kUnderflow = 0x08000000;

inline constexpr s16 kFinite = -1, kZero = 0, kInf = 1, kNan = 2;

f32 acosf(f32 x);                // 0x232bc8
f32 atan2f(f32 y, f32 x);        // 0x232ca8
f32 powf(f32 x, f32 y);          // 0x232e20
f32 sqrtf(f32 x);                // 0x23343c
f32 fmodf(f32 x, f32 y);         // 0x233ef4
f32 log_base(f32 x, s32 base);   // 0x2339bc

f32 atan_octant(f32 x, u32 idx);          // 0x23357c
s16 classify(const f32* x);               // 0x233730
s16 drop_fraction(f32* x, s16 xexp);      // 0x23361c
s16 exp_scaled(f32* x, f32 y, s16 eoff);  // 0x23384c
void raise(u32 except);                   // 0x23379c

}
