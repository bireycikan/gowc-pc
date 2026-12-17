#include <cmath>
#include <cstdio>
#include <initializer_list>

#include "gowc/types.h"
#include "gow1/core/log.h"
#include "gow1/core/trig.h"
#include "sdk/ps3_api.h"
#include "gow1/platform/pad_state.h"

extern "C" gowc::be<gowc::u32> g_0052b738;

namespace gowc::media {

// @gow1 001c0870
static void pads_init_and_destruction(int initialize, int priority) {
    if (initialize != 1 || priority != 0xffff) return;
    for (PadState& p : pads().pad) pad_reset(&p);
}
// @gow1 001c08e8
void pads_static_init() { pads_init_and_destruction(1, 0xffff); }

// @gow1 001c06ac
u32 pads_held(u32 b) { return (1u << b) & u32(pads().held_any); }
// @gow1 001c06c8
u32 pads_not_held(u32 b) { return (1u << b) & ~u32(pads().held_any); }
// @gow1 001c06e4
u32 pads_pressed(u32 b) { return u32(pads().held_any) & ~u32(pads().held_any_prev) & (1u << b); }

// @gow1 001c0708
u32 pads_released(u32 b) {
    const u32 held = pads().held_any;
    return ((u32(pads().held_any_prev) ^ held) & ~held) & (1u << b);
}
// @gow1 001c0730
u32 pad_axis_dead_zone(u32 axis) { return axis - 0x10 <= 3 ? u32(g_0052b738) : 0u; }

}
