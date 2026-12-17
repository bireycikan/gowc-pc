#include "gow1/render/gfx.h"
#include "gow1/render/video.h"
#include "gow2/render/effects.h"

extern "C" {
extern gowc::be<gowc::u32> g_008223e4;
}

namespace gowc::render {

struct FilterTint;
u32 filter_tint_from_keys2(FilterTint* out, EffectKey* keys);   // 0x42d3d0
void fog_resolve_draw(u8 layered, s32 mode, void* split_arg, const be<f32>* colors);

namespace {
bool same4(const be<f32>* a, const be<f32>* b) {
    return f32(b[0]) == f32(a[0]) && f32(b[1]) == f32(a[1]) && f32(b[2]) == f32(a[2]) && f32(a[3]) == f32(b[3]);
}
}

// @gow2 002c766c
void camera_filter_apply2(RenderCmd* cmd, View* view) {
    auto* f = static_cast<CameraFilter*>(cmd);
    gfx_clear(g_gfx.get(), 2, 0xff000000u, 1.0f, 0, 0);
    bool dropped = false;
    if (u32(g_008223e4) == 0) {
        render_effect_ramps2(f);
        bool done = false;
        if (u32(f->_30) == u32(g_video.frame)) {
            if (EffectKey* k = f->keys.get()) {
                filter_tint_from_keys2(reinterpret_cast<FilterTint*>(reinterpret_cast<u8*>(f) + 0x40), k);
                f->enabled = 1;
                done = true;
            }
        } else {
            f->_30 = u32(g_video.frame);
        }
        if (!done && f->enabled) {
            for (auto& row : f->tint.color)
                for (auto& c : row) c = 0.0f;
            f->tint._80 = 0.0f;
            f->tint._84 = 0.5f;
            f->tint._88 = 1.0f;
            f->tint._8c = 0;
            f->enabled = 0;
            done = true;
        }
        if (!done) {
            render_effect_keys_clear(f);
            f->flags = u32(f->flags) & ~6u;
            f->vt->pending(f);
            dropped = true;
        }
    }
    if (!dropped) {
        render_effect_keys_clear(f);
        f->flags = u32(f->flags) & ~6u;
    }
    (void)view;
    const be<f32>* c = f->tint.color[0];
    const bool flat = same4(c, f->tint.color[1]) && same4(c, f->tint.color[2]);
    fog_resolve_draw(flat ? 0 : 1, s32(u32(f->tint._8c)), &f->tint._80, c);
}

}
