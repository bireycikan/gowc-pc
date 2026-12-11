#include "gow1//render/shader.h"

#include <initializer_list>

#include "gow1/render/gfx.h"
#include "gow1/render/model_file.h"
#include "gow1/render/model_shader.h"
#include "gow1/render/compiled_shader.h"
#include "gow1/render/draw_list.h"
#include "gow1/render/mesh.h"
#include "gow1/render/shader_hashes.h"
#include "gow1/render/shader_path.h"
#include "sdk/gcm/gcm_inline.h"

extern "C" {
extern gowc::u8 g_007d92e0;
extern gowc::u8 g_007d9468;
extern gowc::u8 g_007d7298[];
}

namespace gowc::render {

namespace {
struct DrawMaterialPass {
    be<u32> flags;             // 0x00
    bep<Texture> texture;      // 0x04
    be<f32> color[4];          // 0x08
    u8 _18[0x20];              // 0x18
    be<u32> blend_mode;        // 0x38
    u8 _3c[0x24];              // 0x3c
};
static_assert(sizeof(DrawMaterialPass) == 0x60);
struct DrawMaterial {
    be<u32> kind;                    // 0x000
    be<u32> _04;                     // 0x004
    be<u32> _08;                     // 0x008
    DrawMaterialPass passes[3];      // 0x00c
    u8 two_sided;                    // 0x12c
    u8 no_alpha_select;              // 0x12d
};
static_assert(offsetof(DrawMaterial, two_sided) == 0x12c);

u32 table_word(u32 off) { return *reinterpret_cast<const be<u32>*>(g_007d7298 + off); }

MeshNode* item_mesh(const DrawEntry* item) { return ptr<MeshNode>(u32(item->node->_10)); }
}

// @gow1 00213e90
void gow_shader_begin_pass(Shader* self, s32, const DrawEntry* items) {
    if (!u32(items->_08)) return;
    shader_set_vertex_map(self, 0x90000000ull, 0x81);
    auto* path = reinterpret_cast<ShaderPath*>(g_007d7298 + 8);
    if (!g_007d7298[0]) {
        shader_path_construct(path, "$/EngineSupport/Shaders/GOWShader.fx");
        g_007d7298[0] = 1;
    }
    output_state_use_hash(g_gfx->_0bc.get(), path, table_word(0x1048),
                          "[Unknown combination string, disable USE_PRECALCULATED_SHADER_CRCS in CGOWShader.cpp]");
}

// @gow1 00212774
void gow_shader_use_combination(u32 b0, u32 b1, u32 b2, u32 b3, u32 b4, u32 b5, u32 b6, u32,
                                u32, u32 b9, u32 b10, u32 b11, u32 b12) {
    auto* path = reinterpret_cast<ShaderPath*>(g_007d7298 + 8);
    if (!g_007d7298[0]) {
        shader_path_construct(path, "$/EngineSupport/Shaders/GOWShader.fx");
        g_007d7298[0] = 1;
    }
    u32 index = b0;
    for (u32 b : {b1, b2, b3, b4, b5, b6, b9, b10, b11, b12}) index = index * 2 + b;
    output_state_use_hash(g_gfx->_0bc.get(), path, table_word(0x28 + 4 * index),
                          "[Unknown combination string, disable USE_PRECALCULATED_SHADER_CRCS in CGOWShader.cpp]");
}

// @gow1 0021406c
void model_shader_begin_pass(Shader* self, s32 pass, const DrawEntry* items) {
    const auto* mat = ptr<const DrawMaterial>(u32(items->_08));
    if (!mat) return;
    const s32 per_record = self->unk_34;
    const s32 rec_i = pass / per_record;
    const MeshNode* mesh = item_mesh(items);
    const u64 key = items->key;
    const auto* rec = reinterpret_cast<const u8*>(&mat->passes[0]) + rec_i * 0x60;
    const u64 flags = (u64(rec[0x5c]) & (key >> 20 & 0xfffffffffffull)) | (key >> 28 & 0x1ff);
    const u32 envmap = (flags & 2) != 0;
    const u32 textured = u32(*reinterpret_cast<const be<u32>*>(rec + 4)) != 0 && !envmap;
    const u32 apply_material = (flags >> 2) & 1, lit = (flags >> 3) & 1, vertex_color = (flags >> 4) & 1;
    const u32 specular = (flags >> 7) & 1;
    const u32 blend = *reinterpret_cast<const be<u32>*>(rec + 0x38);
    const f32 frozen = *reinterpret_cast<const be<f32>*>(rec + 0x58);

    u64 streams = 0;
    u16 mask = 1;
    if (vertex_color) {
        streams = u64(u32(rec_i + 2)) << 12 & 0x00000ffffffff000ull;
        mask = 9;
    }
    if (textured) {
        streams = (streams & ~(0xfull << 32)) | u64(u32(rec_i + 5)) << 32;
        mask |= 0x100;
    }
    streams = (streams & ~(0xfull << 28)) | 0x90000000ull;
    mask |= 0x80;
    if (lit | specular | envmap) {
        streams = (streams & ~(0xfull << 8)) | 0x100;
        mask |= 0x84;
    }
    shader_set_vertex_map(self, streams, mask);

    auto* path = reinterpret_cast<ShaderPath*>(g_007d7298 + 8);
    if (!g_007d7298[0]) {
        shader_path_construct(path, "$/EngineSupport/Shaders/GOWShader.fx");
        g_007d7298[0] = 1;
    }
    u32 combo = textured * 2 + envmap;
    combo = combo * 2 + apply_material;
    combo = combo * 2 + lit;
    combo = combo * 2 + vertex_color;
    combo = combo * 2 + specular;
    combo = combo * 4 + g_007d9468;
    combo = combo * 2 + (blend == 3 ? 1 : 0);
    combo = combo * 2 + (frozen > 0.0f ? 1 : 0);
    output_state_use_hash(g_gfx->_0bc.get(), path, table_word(0x1028 + combo * 4),
                          "[Unknown combination string, disable USE_PRECALCULATED_SHADER_CRCS in CGOWShader.cpp]");

    const bool no_alpha_test = g_007d92e0 != 0;
    u8 depth_mask = no_alpha_test ? 1 : rec[0x5d];
    u8 alpha_sel;
    const f32 fade = mesh->_d4;
    if (mat->no_alpha_select || no_alpha_test) {
        alpha_sel = 0;
        if (!(fade >= 1.0f)) depth_mask = 0;
    } else {
        alpha_sel = depth_mask;
        if (fade < 1.0f) depth_mask = alpha_sel = 0;
    }
    const s32 subpass = per_record > 1 ? pass - rec_i * per_record : -1;
    gcm_set_pass_state(blend, mat->kind, mat->_04, depth_mask, alpha_sel, mat->two_sided ^ 1, subpass);
}
}
