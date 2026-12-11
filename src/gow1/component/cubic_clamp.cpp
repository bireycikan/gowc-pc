#include "gowc/types.h"

#include <cmath>

namespace gowc::component {

// @gow1 002eaf30 @gow2 001fe950
void cubic_clamp_pair(f32* a, f32* b) {
    constexpr f32 kEps = 1.1920929e-07f;
    constexpr f32 kThresh = 1.3333334f;
    f32 x = *a;
    if (!(x + kEps < kThresh)) {
        *a = 1.333333f;
        *b = 0.333333f;
        return;
    }
    f32 d1 = x - 1.0f;
    f32 d2 = x - 2.0f;
    f32 q = d2 * d2 + d1 * d1 * -4.0f;
    f32 s = f32(std::sqrt(f64(q)));
    f32 lo = (s - d2) * 0.5f;
    if (*b + kEps > lo) {
        *b = lo - kEps;
        return;
    }
    f32 hi = (-d2 - s) * 0.5f + kEps;
    if (*b < hi) *b = hi;
}

}
