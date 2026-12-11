#include "gowc/types.h"
#include "gow1/core/crc32.h"
#include "gow1/render/shader_hashes.h"

extern "C" {
extern gowc::render::ColorShaderHashes g_007d94a0;
}

namespace gowc::render {

static void color_hashes(ColorShaderHashes& h) {
    h.color_texture = crc::crc32_name("g_ColorTexture");
    h.color = crc::crc32_name("g_Color");
}
// @gow1 0021556c @gow2 00320314
static void color_b_init_and_destruction(int initialize, int priority) {
    if (initialize == 1 && priority == 0xffff) color_hashes(g_007d94a0);
}
// @gow1 002155e0 @gow2 00320388
void color_shader_b_static_init() { color_b_init_and_destruction(1, 0xffff); }

}
