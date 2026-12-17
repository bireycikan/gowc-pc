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

extern Rng g_rng;          // 0x69df70

void rng_init(Rng* r, u32 ij, u32 kl);     // 0x16e3d4
void rng_seed(Rng* r, u32 seed);           // 0x16e578
s32 rng_seed_from_frame(Rng* r);           // 0x16e5c4
f32 rng_next(Rng* r);                      // 0x16e608
s32 rng_below(Rng* r, u32 n);              // 0x16e6bc
bool rng_self_test(Rng* r);                // 0x16e710
void rng_static_init();                    // 0x16e854

}
