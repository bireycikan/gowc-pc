#pragma once
#include "gowc/types.h"

namespace gowc::spu::filter {

struct Coefs {
    f32 b0, b1, b2, a1, a2;
};

void design(s32 type, f32 a, f32 b, f32 c, f32 inv_rate, Coefs& out);

}
