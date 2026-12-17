// PC: me rate a frame is shorter than the PS3's 1/60 s
#pragma once

#include <cmath>

#include "gowc/types.h"

namespace gowc::engine {

extern f32 g_pc_frames2;

inline f32 pc_ease2(f32 k) {
    const f32 n = g_pc_frames2;
    if (n == 1.0f) return k;
    return 1.0f - std::pow(1.0f - k, n);
}

inline f32 pc_decay2(f32 d) {
    const f32 n = g_pc_frames2;
    if (n == 1.0f) return d;
    return std::pow(d, n);
}

inline f32 pc_share2(f32 k, f32 r) {
    if (g_pc_frames2 == 1.0f || !(r < 1.0f) || !(r > 0.0f)) return r * k;
    if (!(k < 1.0f)) return 1.0f;
    if (!(k > 0.0f)) return 0.0f;
    return 1.0f - std::pow(1.0f - k, r);
}

inline f32 pc_grow2(f32 g, f32 r) {
    if (g_pc_frames2 == 1.0f || !(r < 1.0f) || !(r > 0.0f) || !(g > 0.0f)) return std::fmaf(r, g - 1.0f, 1.0f);
    return std::pow(g, r);
}

}
