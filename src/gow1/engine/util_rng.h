#pragma once
#include "gowc/types.h"

namespace gowc::engine {

struct Rng {
    be<s32> i97;           // 0x00
    be<s32> j97;           // 0x04
    be<f32> c;             // 0x08
    be<f32> cd;            // 0x0c
    be<f32> cm;            // 0x10
    be<f32> u[98];         // 0x14
};
GOWC_SIZE(Rng, 0x19c);

extern Rng g_rng;

void rng_init(Rng* r, u32 ij, u32 kl);
void rng_seed(Rng* r, u32 seed);
s32 rng_seed_from_frame(Rng* r);
f32 rng_next(Rng* r);
s32 rng_below(Rng* r, u32 n);
bool rng_self_test(Rng* r);
void rng_static_init();

}
