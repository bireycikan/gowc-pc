#pragma once
#include "gowc/types.h"

namespace gowc::core {
struct Reader;
struct Stream;
}

namespace gowc::render {

void read_color32(be<u32>* out, core::Reader* r);                        // 0x2670b8
s32 color_is_opaque(const be<f32>* rgba);                                // 0x267110
be<f32>* color_from_hsv(be<f32>* out, f32 hue, f32 sat, f32 value, f32 alpha);   // 0x26713c
be<u32>* color_pack_logluv(be<u32>* out, const be<f32>* rgb);            // 0x267260
bool color_differs(const be<f32>* a, const be<f32>* b);                  // 0x267538
void write_color(const be<f32>* rgba, core::Stream* s);                  // 0x2675c0

}
