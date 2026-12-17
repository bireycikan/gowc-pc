#include <cmath>

#include "gow1/render/shader.h"
#include "sdk/gcm_inline.h"

namespace gowc::render {

extern u8 g_renderer_state[0x134980];   // 0x563a78
void resolve_strip(Shader* shader, u32 split, const be<f32>* u, const be<f32>* v, void* split_arg,
                   const be<f32>* color, f32 z);   // 0x14ddbc
#if GOWC_GAME == 2
void resolve_strip2(Shader* shader, u32 split, const be<f32>* u, const be<f32>* v, const be<f32>* split_arg,
                    const be<f32>* color, f32 z);
#endif

namespace {

bool room(CellGcmContextData* ctx, u32 words) {
    if (ctx->end.get() < ctx->current.get() + words) return ctx->callback(ctx, words) == 0;
    return true;
}

void blend(u32 equation, u32 sfactor, u32 dfactor) {
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    if (room(ctx, 2)) gcm::method1_unsafe(ctx, CELL_GCM_NV4097_SET_BLEND_EQUATION, equation);
    ctx = gCellGcmCurrentContext.get();
    if (ctx->end.get() < ctx->current.get() + 5) ctx->callback(ctx, 5);
    be<u32>* p = gcm::cur(ctx);
    p[0] = CELL_GCM_METHOD(CELL_GCM_NV4097_SET_BLEND_ENABLE, 1);
    p[1] = 1;
    gcm::advance(ctx, p + 2);
    ctx = gCellGcmCurrentContext.get();
    p = gcm::cur(ctx);
    p[0] = CELL_GCM_METHOD(CELL_GCM_NV4097_SET_BLEND_FUNC_SFACTOR, 2);
    p[1] = sfactor;
    p[2] = dfactor;
    gcm::advance(ctx, p + 3);
}

constexpr f32 kAlphaEps = 1.1920929e-07f;   // 0x34000000

}

// @gow1 00152168 @gow2 0024463c
void fog_resolve_draw(u8 layered, s32 mode, void* split_arg, const be<f32>* colors) {
    if (!layered) {
        if (std::fabs(f32(colors[3])) < kAlphaEps) return;
    } else if (std::fabs(f32(colors[3])) < kAlphaEps && std::fabs(f32(colors[7])) < kAlphaEps &&
               std::fabs(f32(colors[11])) < kAlphaEps) {
        return;
    }
    if (mode == 1) blend(0x80068006, 0x302, 1);
    else if (mode == 2) blend(0x800b800b, 0x302, 1);
    else if (mode == 0) blend(0x80068006, 0x302, 0x303);
    be<f32> zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
#if GOWC_GAME == 2
    resolve_strip2(reinterpret_cast<Shader*>(g_renderer_state + 0x304c0), layered, zero, zero,
                   static_cast<const be<f32>*>(layered ? split_arg : nullptr), colors, 0.0f);
#else
    resolve_strip(reinterpret_cast<Shader*>(g_renderer_state + 0x304c0), layered, zero, zero,
                  layered ? split_arg : nullptr, colors, 0.0f);
#endif
}

}
