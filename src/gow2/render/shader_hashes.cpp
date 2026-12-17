#include "gowc/types.h"
#include "gow1/core/crc32.h"
#include "gow1/render/shader_hashes.h"

extern "C" {
extern gowc::render::CommonParamHashes g_0060e3a8;
extern gowc::render::ColorShaderHashes g_00612440;
extern gowc::u8 g_006b6490[0x21d0];
}

namespace gowc::render {

// @gow2 001651d0
static void common_hashes_init_and_destruction(int initialize, int priority) {
    if (initialize == 1 && priority == 0xffff) common_param_hashes_construct(&g_0060e3a8);
}
// @gow2 001651f0
void common_hashes_static_init() { common_hashes_init_and_destruction(1, 0xffff); }

// @gow2 00167edc
static void color_hashes_init_and_destruction(int initialize, int priority) {
    if (initialize != 1 || priority != 0xffff) return;
    g_00612440.color_texture = crc::crc32_name("g_ColorTexture");
    g_00612440.color = crc::crc32_name("g_Color");
}
// @gow2 00167f50
void color_hashes_static_init() { color_hashes_init_and_destruction(1, 0xffff); }

}
