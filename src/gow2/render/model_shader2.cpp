#include "gow1/render/shader.h"

#include "gow1/render/draw_list.h"
#include "gow1/render/gfx.h"
#include <initializer_list>

#include "gow1/render/mesh.h"
#include "gow1/render/model_shader.h"
#include "gow1/render/shader_path.h"
#include "sdk/gcm/gcm_inline.h"

extern "C" {
extern gowc::u8 g_006b6490[];
extern gowc::u8 g_006b84d8[];
extern gowc::u8 g_006b8660[];
}

namespace gowc::render {

namespace {

struct DrawMaterialPass2 {
    be<u32> flags;             // 0x00
    be<u32> texture;           // 0x04
    be<f32> color[4];          // 0x08
    u8 _18[0x20];              // 0x18
    be<u32> blend_mode;        // 0x38
    u8 _3c[0x1c];              // 0x3c
    be<f32> frozen;            // 0x58
    u8 options;                // 0x5c
    u8 depth_write;            // 0x5d
    u8 _5e[2];
};
static_assert(sizeof(DrawMaterialPass2) == 0x60);
struct DrawMaterial2 {
    be<u32> kind;                    // 0x000
    be<u32> _04;                     // 0x004
    be<u32> _08;                     // 0x008
    DrawMaterialPass2 passes[2];     // 0x00c
    u8 two_sided;                    // 0x0cc
    u8 no_alpha_select;              // 0x0cd
};
static_assert(offsetof(DrawMaterial2, two_sided) == 0xcc);

u32 table_word2(u32 off) { return *reinterpret_cast<const be<u32>*>(g_006b6490 + off); }

void method1_or_skip2(CellGcmContextData* ctx, u32 method, u32 value) {
    if (ctx->end.get() < ctx->current.get() + 2 && ctx->callback(ctx, 2) != 0) return;
    gcm::method1_unsafe(ctx, method, value);
}

bool alpha_func2(CellGcmContextData* ctx, u32 func, u32 ref) {
    if (ctx->end.get() < ctx->current.get() + 3 && ctx->callback(ctx, 3) != 0) return false;
    cellGcmSetAlphaFuncUnsafe(ctx, func, ref);
    return true;
}

}

// @gow2 00181640
void gcm_set_pass_state2(u32 blend_mode, u32, u32, u32 depth_mask, u32 alpha_sel, u32 separate, u32 depth_test,
                         s32 subpass) {
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    constexpr u16 kAdd = 0x8006, kRevSub = 0x800b, kOne = 1, kOneMinusSrcAlpha = 0x303;
    u16 eq = kAdd;
    u16 dst = kOne;
    if (blend_mode == 2) eq = kRevSub;
    else if (blend_mode != 1) dst = kOneMinusSrcAlpha;
    method1_or_skip2(ctx, CELL_GCM_NV4097_SET_BLEND_EQUATION, u32(eq) | (u32(eq) << 16));
    if (ctx->end.get() < ctx->current.get() + 5) ctx->callback(ctx, 5);
    cellGcmSetBlendEnableUnsafe(ctx, 1);
    if (separate == 0) cellGcmSetBlendFuncUnsafe(ctx, kOne, dst, kOne, dst);
    else cellGcmSetBlendFuncUnsafe(ctx, kOne, dst, 0, 0);

    const u32 test = depth_test & 0xff;
    if (subpass == 0) {
        method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_TEST_ENABLE, test);
        method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_FUNC, 0x203);
        method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_MASK, 1);
        method1_or_skip2(ctx, CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 1);
        alpha_func2(ctx, 0x206, 0xc0);
        return;
    }
    if (subpass == 1) {
        method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_TEST_ENABLE, test);
        method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_FUNC, 0x201);
        method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_MASK, 0);
        method1_or_skip2(ctx, CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 1);
        alpha_func2(ctx, 0x201, 0xc0);
        return;
    }
    if (subpass != -1) return;
    method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_TEST_ENABLE, test);
    method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_FUNC, 0x203);
    method1_or_skip2(ctx, CELL_GCM_NV4097_SET_DEPTH_MASK, depth_mask & 0xff);
    method1_or_skip2(ctx, CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 1);
    alpha_func2(ctx, 0x206, u32((s32((alpha_sel & 0xff) - 1) >> 31) & 0xffffff41u) + 0xc0);
}

// @gow2 0017ed34
void gow_shader_use_combination2(u32 b0, u32 b1, u32 b2, u32 b3, u32 b4, u32 b5, u32 b6, u32, u32, u32 b9,
                                 u32 b10, u32 b11, u32 b12) {
    auto* path = reinterpret_cast<ShaderPath*>(g_006b6490 + 8);
    if (!g_006b6490[0]) {
        shader_path_construct(path, "$/EngineSupport/Shaders/GOWShader.fx");
        g_006b6490[0] = 1;
    }
    u32 index = b0;
    for (u32 b : {b1, b2, b3, b4, b5, b6, b9, b10, b11, b12}) index = index * 2 + b;
    output_state_use_hash(g_gfx->_0bc.get(), path, table_word2(0x28 + 4 * index),
                          "[Unknown combination string, disable USE_PRECALCULATED_SHADER_CRCS in CGOWShader.cpp]");
}

// @gow2 0018065c
void model_shader_begin_pass(Shader* self, s32 pass, const DrawEntry* items) {
    const auto* mat = ptr<const DrawMaterial2>(u32(items->_08));
    if (!mat) return;
    const s32 per_record = self->unk_34;
    const s32 rec_i = pass / per_record;
    const MeshNode* mesh = ptr<MeshNode>(u32(items->node->_10));
    const u64 key = items->key;
    const DrawMaterialPass2& rec = mat->passes[rec_i];
    const u64 flags = (u64(rec.options) & (key >> 20 & 0xfffffffffffull)) | (key >> 28 & 0x1ff);
    const u32 envmap = (flags & 2) != 0;
    const u32 textured = u32(rec.texture) != 0 && !envmap;
    const u32 apply_material = (flags >> 2) & 1, lit = (flags >> 3) & 1, vertex_color = (flags >> 4) & 1;
    const u32 specular = (flags >> 7) & 1;
    const u32 blend = rec.blend_mode;
    const f32 frozen = rec.frozen;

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

    auto* path = reinterpret_cast<ShaderPath*>(g_006b6490 + 8);
    if (!g_006b6490[0]) {
        shader_path_construct(path, "$/EngineSupport/Shaders/GOWShader.fx");
        g_006b6490[0] = 1;
    }
    u32 combo = textured * 2 + envmap;
    combo = combo * 2 + apply_material;
    combo = combo * 2 + lit;
    combo = combo * 2 + vertex_color;
    combo = combo * 2 + specular;
    combo = combo * 4 + g_006b8660[0];
    combo = combo * 2 + (blend == 3 ? 1 : 0);
    combo = combo * 2 + (frozen > 0.0f ? 1 : 0);
    output_state_use_hash(g_gfx->_0bc.get(), path, table_word2(0x1028 + combo * 4),
                          "[Unknown combination string, disable USE_PRECALCULATED_SHADER_CRCS in CGOWShader.cpp]");

    const bool no_alpha_test = g_006b84d8[0] != 0;
    u8 depth_mask = no_alpha_test ? 1 : rec.depth_write;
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
    gcm_set_pass_state2(blend, mat->kind, mat->_04, depth_mask, alpha_sel, mat->two_sided ^ 1, 1, subpass);
}

// @gow2 00180520
void gow_shader_plain_pass2(Shader* self, const DrawEntry* items) {
    const auto* mat = ptr<const DrawMaterial2>(u32(items->_08));
    if (!mat) return;
    self->pass_count = 1;
    self->unk_34 = 1;
    shader_set_vertex_map(self, 0x90000000ull, 0x81);
    auto* path = reinterpret_cast<ShaderPath*>(g_006b6490 + 8);
    if (!g_006b6490[0]) {
        shader_path_construct(path, "$/EngineSupport/Shaders/GOWShader.fx");
        g_006b6490[0] = 1;
    }
    output_state_use_hash(g_gfx->_0bc.get(), path, table_word2(0x1048),
                          "[Unknown combination string, disable USE_PRECALCULATED_SHADER_CRCS in CGOWShader.cpp]");
    const DrawMaterialPass2& rec = mat->passes[0];
    const u8 depth_mask = rec.depth_write;
    const u8 alpha_sel = mat->no_alpha_select ? 0 : depth_mask;
    gcm_set_pass_state2(rec.blend_mode, mat->kind, mat->_04, depth_mask, alpha_sel, mat->two_sided ^ 1, 1, -1);
}

}
