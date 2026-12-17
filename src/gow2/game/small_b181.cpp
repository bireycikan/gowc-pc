#include "gowc/types.h"
#include "gow1/engine/c4_object.h"
#include "gow2/game/c4_handle2.h"

#include <bit>
#include <cmath>

namespace gowc::game {
void scr_sky_state_first_run_c13(engine::C4Obj* obj);   // 0x3a6b9c

// @gow2 000e1514
void sky_state_handle_spawn2() { c4_handle_spawn2(0xffff, reinterpret_cast<void*>(scr_sky_state_first_run_c13)); }

// @gow2 000998c0
void flags_3e8_set2(u8* o, s32 on, s32 n) {
    u8 b = o[0x3e8];
    b = on ? u8(b | 2) : u8(b & ~3u);
    o[0x3e8] = u8((b & 0xf) | (u32(n) << 4));
}

// @gow2 000de62c
void color_saturation_scale2(f32 t, u8* r, u8* g, u8* b) {
    const f32 fr = f32(*r), fg = f32(*g), fb = f32(*b);
    const f32 l = std::sqrt(fb * fb * std::bit_cast<f32>(0x3d8b4396u) +
                            (fr * fr * std::bit_cast<f32>(0x3e76c8b4u) + fg * fg * std::bit_cast<f32>(0x3f30e560u)));
    *r = u8(s32((fr - l) * t + l));
    *g = u8(s32((fg - l) * t + l));
    *b = u8(s32((fb - l) * t + l));
}

}
