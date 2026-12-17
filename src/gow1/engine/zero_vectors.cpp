#include <cstring>

#include "gowc/types.h"

namespace gowc::engine {

struct Vec4 { be<f32> v[4]; };
GOWC_SIZE(Vec4, 16);
struct alignas(8) GuardedVec4 {
    u8 guard;
    u8 _pad[7];
    Vec4 value;
};
struct ZeroVectors {
    GuardedVec4 zero_a;   // 0x8102b0
    GuardedVec4 zero_b;   // 0x8102c8
    Vec4 b[3];            // 0x8102e0
    Vec4 a[3];            // 0x810310
};
GOWC_SIZE(ZeroVectors, 0x90);

}

extern "C" unsigned char g_008102b0[0x90];

namespace gowc::engine {

// @gow1 00272550 @gow2 001937a0
static Vec4 zero_vec4() {
    Vec4 z;
    std::memset(&z, 0, sizeof z);
    return z;
}

// @gow1 002718a8 @gow2 00327590
static void zero_vectors_init_and_destruction(int initialize, int priority) {
    if (initialize != 1 || priority != 0xffff)
        return;
    ZeroVectors& g = *reinterpret_cast<ZeroVectors*>(g_008102b0);
    if (!g.zero_b.guard) {
        g.zero_b.value = zero_vec4();
        g.zero_b.guard = u8(initialize);
    }
    g.b[2] = g.zero_b.value;
    g.b[0] = g.zero_b.value;
    g.b[1] = g.zero_b.value;
    if (!g.zero_a.guard) {
        g.zero_a.value = zero_vec4();
        g.zero_a.guard = u8(initialize);
    }
    g.a[2] = g.zero_a.value;
    g.a[0] = g.zero_a.value;
    g.a[1] = g.zero_a.value;
}
// @gow1 002719d0 @gow2 003276b8
void zero_vectors_static_init() { zero_vectors_init_and_destruction(1, 0xffff); }

}
