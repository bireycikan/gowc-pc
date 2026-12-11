#include "gowc/game.h"
#include "gow1/mem/heap.h"
#include "gow1/core/trig.h"

extern "C" {
extern gowc::u8 g_00563770[4];
}

namespace gowc::engine {

// @gow1 00135cf4 @gow2 002283bc
void sine_table_init() {
    auto* t = static_cast<be<f32>*>(mem::heap_alloc(mem::heap_current(), 0x4000, 0x40));
    *reinterpret_cast<bep<be<f32>>*>(g_00563770) = t;
    const f32 step = GOWC_PICK(0.000383495120f, 0.000383495208f);
    for (u32 i = 0; i < 0x1000; ++i) t[i] = math::sin_cos(f32(i) * step, 0);
}

}
