#include <cmath>
#include <cstdint>
#include <cstring>

#include "shared/game/watched_xform.h"
#include "gow1/engine/util_rng.h"
#include "gow1/foe/fight_grid.h"

namespace gowc::foe {

namespace {
const be<u32>* taken_of(const WatchedXform* w) { return &w->_44; }

bool bit(const be<u32>* m, s32 i) { return (u32(m[i >> 5]) >> (i & 31)) & 1u; }
bool bit(const u32* m, s32 i) { return (m[i >> 5] >> (i & 31)) & 1u; }
void set_bit(u32* m, s32 i) { m[i >> 5] |= 1u << (i & 31); }

bool cell_free(const WatchedXform* w, s32 c) {
    return !bit(taken_of(w), c) && !bit(w->cells, c) && !bit(w->hidden, c);
}

bool touches(const u32* reach, s32 i) {
    const s32 col = i % 11;
    if (col > 1 && bit(reach, i - 1)) return true;
    if (col <= 9 && bit(reach, i + 1)) return true;
    if (i > 10 && bit(reach, i - 11)) return true;
    if (i <= 0x6d && bit(reach, i + 11)) return true;
    return false;
}

}

// @gow1 003606ec @gow2 003a6c94
s32 grid_any_free_cell(const WatchedXform* w, s32 tries) {
    for (; tries < 5; ++tries) {
        const s32 c = engine::rng_below(&engine::g_rng, 121);
        if (cell_free(w, c)) return c;
    }
    return -1;
}

// @gow1 000d9864 @gow2 000f1fa8
s32 grid_random_cell(f32 radius, const WatchedXform* w, const u32* avoid, s32 tries) {
    const be<f32>* m = w->m.m;
    for (; tries <= 4; ++tries) {
        const f32 r1 = engine::rng_next(&engine::g_rng);
        const f32 a = (r1 + r1) - 1.0f;
        const f32 r2 = engine::rng_next(&engine::g_rng);
        const f32 b = (r2 + r2) - 1.0f;
        f32 x = std::fmaf(a, m[0], b * f32(m[8]));
        f32 y = std::fmaf(a, m[1], b * f32(m[9]));
        f32 z = std::fmaf(a, m[2], b * f32(m[10]));
        const f32 dw = std::fmaf(a, m[3], b * f32(m[11]));
        const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            z *= inv;
            y *= inv;
            x *= inv;
        }
        engine::Vec4 p;
        p.x = std::fmaf(radius, x, m[12]);
        p.y = std::fmaf(y, radius, m[13]);
        p.z = std::fmaf(z, radius, m[14]);
        p.w = std::fmaf(dw, radius, m[15]);
        const s32 c = grid_cell_of(w, p);
        if (c != -1 && !bit(avoid, c)) return c;
    }
    s32 c = engine::rng_below(&engine::g_rng, 121);
    if (!cell_free(w, c)) c = grid_any_free_cell(w, 1);
    return c;
}

// @gow1 000d9b08 @gow2 000f224c
s32 grid_free_cell(f32 radius, const WatchedXform* w, s32 cell) {
    const be<u32>* taken = taken_of(w);
    u32 avoid[4];
    for (int k = 0; k < 4; ++k) avoid[k] = u32(w->cells[k]) | u32(taken[k]) | u32(w->hidden[k]);
    if (u32(cell) <= 120) {
        u32 reach[4] = {0, 0, 0, 0};
        set_bit(reach, cell);
        for (s32 i = 0; i <= 120; ++i) {
            if (bit(w->cells, i) || bit(taken, i)) continue;
            if (touches(reach, i)) set_bit(reach, i);
        }
        for (s32 i = 120; i >= 0; --i) {
            if (bit(reach, i) || bit(w->cells, i) || bit(taken, i)) continue;
            if (touches(reach, i)) set_bit(reach, i);
        }
        for (int k = 0; k < 4; ++k) avoid[k] |= ~reach[k];
    }
    return grid_random_cell(radius, w, avoid, 0);
}

}
