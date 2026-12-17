#include "gowc/types.h"

namespace gowc::assets {

struct BoundsRecord {
    be<u32> zero[6];
    be<f32> a_min[3], a_max[3];   // 0x18
    be<f32> b_max[3], b_min[3];   // 0x30
};
GOWC_SIZE(BoundsRecord, 0x48);

}

extern "C" gowc::assets::BoundsRecord g_00810638;

namespace gowc::assets {

// @gow1 002d3134 @gow2 001f5bd4
static void bounds_init_and_destruction(int initialize, int priority) {
    if (initialize != 1 || priority != 0xffff)
        return;
    constexpr f32 big = 3.40282347e+38f;
    BoundsRecord& r = g_00810638;
    for (auto& z : r.zero) z = 0;
    for (int i = 0; i < 3; ++i) {
        r.a_min[i] = big;
        r.a_max[i] = -big;
        r.b_max[i] = -big;
        r.b_min[i] = big;
    }
}
// @gow1 002d31a8 @gow2 001f5c48
void bounds_static_init() { bounds_init_and_destruction(1, 0xffff); }

}
