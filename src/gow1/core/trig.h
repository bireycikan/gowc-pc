#pragma once
#include "gowc/types.h"

namespace gowc::math {

f32 sin_cos(f32 angle, u32 which);   // 0x233bb8
f32 sign_unit(f32 x);                // 0x1cb30c
f32 atan_poly(f32 x);                // 0x1cb344
f32 atan2_xy(f32 x, f32 y);          // 0x1cb3e0
f32 asin_poly(f32 x);                // 0x1cb56c
f32 acos_poly(f32 x);                // 0x1cb49c

}
