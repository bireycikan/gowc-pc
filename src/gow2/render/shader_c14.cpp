#include "gow1/render/shader.h"

#include "gow1/render/draw_list.h"
#include "gow1/render/gfx.h"
#include "gow1/render/shader_path.h"

extern "C" {
extern gowc::u8 g_006b6490[];
}

namespace gowc::render {

// @gow2 00180458
void gow_shader_begin_pass2(Shader* self, s32, const DrawEntry* items) {
    if (!u32(items->_08)) return;
    shader_set_vertex_map(self, 0x90000000ull, 0x81);
    auto* path = reinterpret_cast<ShaderPath*>(g_006b6490 + 8);
    if (!g_006b6490[0]) {
        shader_path_construct(path, "$/EngineSupport/Shaders/GOWShader.fx");
        g_006b6490[0] = 1;
    }
    output_state_use_hash(g_gfx->_0bc.get(), path, *reinterpret_cast<const be<u32>*>(g_006b6490 + 0x1048),
                          "[Unknown combination string, disable USE_PRECALCULATED_SHADER_CRCS in CGOWShader.cpp]");
}

}
