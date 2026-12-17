#include "gow1/core/int_format.h"
#include "gow1/render/gs_packet.h"
#include "gow1/render/shader.h"
#include "gow1/render/shader_path.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/model_shader.h"
#include "sdk/gcm_inline.h"

namespace gowc::render {

void gow_shader_use_combination2(u32 b0, u32 b1, u32 b2, u32 b3, u32 b4, u32 b5, u32 b6, u32 b7, u32 b8, u32 b9,
                                 u32 b10, u32 b11, u32 b12);   // 0x17ed34
void gcm_set_pass_state2(u32 blend_mode, u32, u32, u32 depth_mask, u32 alpha_sel, u32 separate, u32 depth_test,
                         s32 subpass);   // 0x181640

u8 g_particle_path_ready2;        // @gow2 0083b380
u8 g_blur_particle_path_ready2;   // @gow2 0083b388
ShaderPath g_blur_particle_path2; // @gow2 0083b390
ShaderPath g_particle_path2;      // @gow2 0083b3b0

void gs_shader_bind2(Shader* self, u32 entry);   // 0x3da720

void gs_packet_draw(RenderNode* self, const u8* vertex_map);
void gs_shader_destruct(Shader* self);
void gs_shader_destroy(Shader* self);
void gs_shader_set_constants(Shader* self, s32 pass, const DrawEntry* item, u32 kind, u32 mode, ConstWriter* w);   // 0x3da57c
u64 gs_shader_sort_key(Shader* self, u32 data, u64 value);
be<f32>* mesh_node_transform(RenderNode* self);
void mesh_node_set_transform(RenderNode* self, const be<f32>* m);

const RenderNodeVt g_gs_packet_vt = {
    gs_packet_node_destruct, gs_packet_node_destroy, gs_packet_draw, mesh_node_transform, mesh_node_set_transform,
    reinterpret_cast<void (*)(RenderNode*)>(node_stamp_frame),
};

const ShaderVt g_gs_shader_vt = {
    gs_shader_destruct, gs_shader_destroy, shader_write_no_parameters, gs_shader_set_constants,
    shader_slot_10_nothing, shader_begin_draw, shader_end_draw, GOWC_SHADER_CAN_BATCH(shader_never_batch) gs_shader_bind2,
    gs_shader_begin_pass, gs_shader_end_pass, shader_draw, gs_shader_sort_key,
};

namespace {

void method_or_skip(CellGcmContextData* ctx, u32 method, u32 value) {
    if (ctx->end.get() < ctx->current.get() + 2 && ctx->callback(ctx, 2) != 0) return;
    gcm::method1_unsafe(ctx, method, value);
}

void blend_on(CellGcmContextData* ctx, u16 sfactor, u16 dfactor) {
    if (ctx->end.get() < ctx->current.get() + 5) ctx->callback(ctx, 5);
    cellGcmSetBlendEnableUnsafe(ctx, 1);
    cellGcmSetBlendFuncUnsafe(ctx, sfactor, dfactor, sfactor, dfactor);
}

constexpr u32 kFuncAdd = 0x80068006, kFuncReverseSubtract = 0x800b800b;
constexpr u16 kOne = 1, kSrcAlpha = 0x302, kOneMinusSrcAlpha = 0x303;

void particle_bind2(GsPacketShader* sh, ShaderPath* path, u8* ready, const char* fx, u16 over_src, u16 add_src,
                    u16 add_dst) {
    if (!*ready) {
        shader_path_construct(path, fx);
        *ready = 1;
    }
    shader_use_technique(sh, path,
                         core::int_format("TEXTURE=%d;TCC=%d;TFX=%d", u32(sh->extra_ptr) != 0 ? 1 : 0,
                                          s32(u32(sh->bit10)), s32(u32(sh->bit2))));
    shader_set_vertex_map(sh, u64(2) << 12 | u64(5) << 32, 0x109);
    switch (s32(u32(sh->pass_kind))) {
    case 0:
        method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_BLEND_EQUATION, kFuncAdd);
        blend_on(gCellGcmCurrentContext.get(), over_src, kOneMinusSrcAlpha);
        break;
    case 1:
        method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_BLEND_EQUATION, kFuncAdd);
        blend_on(gCellGcmCurrentContext.get(), add_src, add_dst);
        break;
    case 2:
        method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_BLEND_EQUATION, kFuncReverseSubtract);
        blend_on(gCellGcmCurrentContext.get(), add_src, add_dst);
        break;
    default:
        break;
    }
    method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_DEPTH_MASK, 0);
    method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 1);
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    if (ctx->end.get() < ctx->current.get() + 3 && ctx->callback(ctx, 3) != 0) return;
    cellGcmSetAlphaFuncUnsafe(ctx, 0x204 , 0);
}

}

// @gow2 003da720
void gs_shader_bind2(Shader* self, u32) {
    auto* sh = static_cast<GsPacketShader*>(self);
    switch (u32(sh->kind)) {
    case 0: {
        gow_shader_use_combination2(0, u32(sh->extra_ptr) != 0 ? 1 : 0, 0, 1, 0, 1, 0, sh->flag_108, sh->flag_109, 0, 0,
                                    u32(sh->pass_kind) == 3 ? 1 : 0, 0);
        shader_set_vertex_map(sh, u64(1) << 8 | u64(2) << 12 | u64(5) << 32, 0x10d);
        const u32 first = s32(u32(sh->slot)) == 0 ? 1 : 0;
        gcm_set_pass_state2(sh->pass_kind, sh->pass, sh->slot, first, first, 0, 1, -1);
        break;
    }
    case 1:
        particle_bind2(sh, &g_particle_path2, &g_particle_path_ready2, "$/EngineSupport/Shaders/Particle.fx", kOne, kOne,
                       kOne);
        break;
    case 2:
        particle_bind2(sh, &g_blur_particle_path2, &g_blur_particle_path_ready2,
                       "$/EngineSupport/Shaders/BlurParticle.fx", kSrcAlpha, kSrcAlpha, kOne);
        break;
    default:
        break;
    }
}

}
