#include <cmath>
#include <cstring>

#include "gow1/core/trig.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/view.h"
#include "gow1/render/draw_list.h"
#include "gow1/render/gfx.h"
#include "gow1/render/render_cmd.h"
#include "gow1/render/vif_packet.h"
#include "gow1/render/video.h"
#include "gow2/render/effects.h"
#include "sdk/gcm_inline.h"

extern "C" {
extern gowc::be<gowc::u32> g_008223e4;
}

namespace gowc::render {

extern u8 g_renderer_state[];
void bloom_params_construct(BloomParams* p);   // 0x2c5524
void pass_downsample(f32 sx, f32 sy, u32 src, u32 dst);   // 0x24112c
void pass_copy(u32 src, u32 dst);                         // 0x240fec
void pass_draw_2a8(u32 color, u32 depth);                 // 0x240f6c
void pass_copy_strip(u32 src, u32 dst, void* split_arg, const be<f32>* color);   // 0x240a74
void pass_copy_modulated(u32 src, u32 dst, u32 mode, const be<f32>* mod);        // 0x24107c

namespace {

u32 rs_word(u32 off) { return *reinterpret_cast<const be<u32>*>(g_renderer_state + off); }

bool gcm_room(u32 words) {
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    if (ctx->end.get() < ctx->current.get() + words) return ctx->callback(ctx, words) == 0;
    return true;
}
void method1_room(u32 method, u32 value) {
    if (gcm_room(2)) gcm::method1_unsafe(gCellGcmCurrentContext.get(), method, value);
}
void blend_on(u32 sfactor, u32 dfactor) {
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    if (ctx->end.get() < ctx->current.get() + 5) ctx->callback(ctx, 5);
    be<u32>* p = gcm::cur(ctx);
    p[0] = CELL_GCM_METHOD(CELL_GCM_NV4097_SET_BLEND_ENABLE, 1);
    p[1] = 1;
    p[2] = CELL_GCM_METHOD(CELL_GCM_NV4097_SET_BLEND_FUNC_SFACTOR, 2);
    p[3] = sfactor;
    p[4] = dfactor;
    gcm::advance(ctx, p + 5);
}

void arena_begin(mem::DoubleArena* a) {
    vif::push_arena(a);
    a->vt->swap(a);
    vif::use_arena(a);
}
void dma_call(mem::DoubleArena* a) {
    vif::align16();
    vif::put_word(0x50000000u);
    vif::put_word(addr_of(a->lo.get()));
}

}

// @gow2 00241878
void pass_draw_scaled2(Texture* tex, u32 dst, f32 scale) {
    *reinterpret_cast<be<u32>*>(g_renderer_state + 0x30d0c) = addr_of(tex);
    const s32 w = texture_width(tex);
    const s32 h = texture_height(tex);
    *reinterpret_cast<be<f32>*>(g_renderer_state + 0x30d10) = (1.0f / f32(w)) * scale;
    *reinterpret_cast<be<f32>*>(g_renderer_state + 0x30d14) = (1.0f / f32(h)) * scale;
    RenderTargets t{};
    t.color[0] = ptr<Texture>(dst);
    t.zmin = 0.0f;
    t.zmax = 1.0f;
    gfx_set_targets(g_gfx.get(), &t);
    draw_with_shader(g_draw_context.get(), reinterpret_cast<Shader*>(g_renderer_state + 0x30200));
}

// @gow2 0024198c
void bloom_blur2(u32 a, u32 b) {
    pass_draw_scaled2(ptr<Texture>(a), b, 0.0f);
    pass_draw_scaled2(ptr<Texture>(b), a, 1.0f);
}

// @gow2 00246f38
void bloom_draw2(Bloom* e) {
    BloomParams& p = e->params;
    be<f32> color[12];
    for (int i = 0; i < 12; ++i) color[i] = f32((&p.color[0][0])[i]);
    const s32 mode = s32(u32(p.mode));
    f32 k = 1.0f;
    if (mode == 1) {
        for (int i = 0; i < 3; ++i) color[i * 4 + 3] = f32(color[i * 4 + 3]) / 2.0f;
        k = 2.0f;
    }
    const f32 sx = k * f32(p.scale_x);
    const f32 sy = k * f32(p.scale_y);
    if (sx != sy) pass_draw_2a8(rs_word(0x30768), rs_word(0x3076c));
    pass_downsample(sx, sy, rs_word(0x30768), rs_word(0x30358));
    for (int i = 0; i < 4; ++i) bloom_blur2(rs_word(0x30358), rs_word(0x3035c));
    pass_downsample(1.0f, 1.0f, rs_word(0x30358), rs_word(0x30368));
    for (int i = 0; i < 4; ++i) bloom_blur2(rs_word(0x30368), rs_word(0x3036c));
    method1_room(CELL_GCM_NV4097_SET_BLEND_EQUATION, 0x80068006);
    method1_room(CELL_GCM_NV4097_SET_BLEND_ENABLE, 0);
    pass_copy(rs_word(0x30368), rs_word(0x30360));
    pass_copy(rs_word(0x30360), rs_word(0x30358));
    pass_copy(rs_word(0x30358), rs_word(0x30350));
    if (mode == 1) {
        method1_room(CELL_GCM_NV4097_SET_BLEND_EQUATION, 0x80068006);
        blend_on(0x10001, 0x10001);
    } else if (mode == 2) {
        method1_room(CELL_GCM_NV4097_SET_BLEND_EQUATION, 0x800b800b);
        blend_on(0x10001, 0x10001);
    } else if (mode == 0) {
        method1_room(CELL_GCM_NV4097_SET_BLEND_EQUATION, 0x80068006);
        blend_on(0x10001, 0x3030303);
    }
    if (u32(p.split) != 0) {
        pass_copy_strip(rs_word(0x30350), rs_word(0x30768), &p._40, color);
        return;
    }
    const be<f32> mod[4] = {color[0], color[1], color[2], color[3]};
    pass_copy_modulated(rs_word(0x30350), rs_word(0x30768), 1, mod);
}

// @gow2 0042cf00
void bloom_params_lerp_colors2(f32 t, const BloomParams* a, const BloomParams* b, BloomParams* out) {
    const u32 sa = u32(a->split) != 0 ? 1 : 0;
    const u32 sb = u32(b->split) != 0 ? 1 : 0;
    const be<f32>* fa = &a->_40;
    const be<f32>* fb = &b->_40;
    be<f32>* fo = &out->_40;
    out->split = sa == sb ? sb : 1;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            const f32 x = a->color[i][j];
            out->color[i][j] = std::fma(t, f32(b->color[i][j]) - x, x);
        }
        if (sa == sb) {
            const f32 x = fa[i];
            fo[i] = std::fma(t, f32(fb[i]) - x, x);
        } else {
            fo[i] = f32(sa == 0 ? fb[i] : fa[i]);
        }
    }
}

// @gow2 002c5598
void bloom_params_faded2(f32 f, const BloomParams* src, BloomParams* out) {
    std::memmove(out, src, sizeof(BloomParams));   // @lib gow2 0036ade0 memcpy
    for (int i = 0; i < 3; ++i) {
        const f32 alpha = f * f32(src->color[i][3]);
        for (int j = 0; j < 3; ++j) out->color[i][j] = f32(src->color[i][j]);
        out->color[i][3] = alpha;
    }
}

// @gow2 002c5cf0
void bloom_params_lerp2(f32 t, const BloomParams* a, const BloomParams* b, BloomParams* out) {
    if (u32(a->mode) == u32(b->mode)) {
        bloom_params_lerp_colors2(t, a, b, out);
        const f32 ax = a->scale_x, ay = a->scale_y;
        out->mode = u32(a->mode);
        out->scale_y = std::fma(t, f32(b->scale_y) - ay, ay);
        out->scale_x = std::fma(t, f32(b->scale_x) - ax, ax);
        return;
    }
    if (t < 0.5f) {
        bloom_params_faded2(std::fma(t, -2.0f, 1.0f), a, out);
        return;
    }
    bloom_params_faded2((t + t) - 1.0f, b, out);
}

// @gow2 0042d15c
u32 bloom_params_from_keys2(BloomParams* out, EffectKey* k) {
    BloomParams a, b;
    bloom_params_construct(&a);
    f32 total = 0.0f;
    bloom_params_construct(&b);
    const BloomParams* src = nullptr;
    u32 changed = 0;
    if (k) {
        const BloomParams* acc = nullptr;
        for (;;) {
            const s32 group = k->key;
            src = nullptr;
            f32 sum = 0.0f;
            do {
                const f32 v = k->value;
                sum = sum + v;
                if (src) {
                    changed = 1;
                    bloom_params_lerp2(v / sum, src, ptr<BloomParams>(k->owner), &a);
                    src = &a;
                } else {
                    src = ptr<BloomParams>(k->owner);
                }
                k = k->next.get();
            } while (k && s32(k->key) == group);
            total = total + sum;
            const f32 w = sum <= 1.0f ? sum : 1.0f;
            if (acc) {
                changed = 1;
                bloom_params_lerp2(w, acc, src, &b);
                acc = &b;
                if (!k) {
                    src = &b;
                    break;
                }
            } else {
                if (!k) break;
                std::memcpy(&b, src, sizeof(BloomParams));   // @lib gow2 0036ade0 memcpy
                acc = &b;
            }
        }
        if (!(total <= 0.9999f)) {
            std::memcpy(out, src, sizeof(BloomParams));
            return changed;
        }
    }
    bloom_params_faded2(total, src, out);
    return changed;
}

f32 gfx_aspect_now();   // 0x2b70d4

namespace {

void band_lerp(be<f32>* out, const be<f32>* a, const be<f32>* b, f32 f) {
    for (int i = 0; i < 4; ++i) out[i] = std::fmaf(f32(b[i]) - f32(a[i]), f, f32(a[i]));
}
void band_copy(be<f32>* out, const be<f32>* c) {
    for (int i = 0; i < 4; ++i) out[i] = f32(c[i]);
}

engine::Camera* view_first_camera(View* v) {
    auto* head = reinterpret_cast<ViewLink*>(&v->cameras);
    ViewLink* first = v->cameras.next.get();
    return first != head ? first->camera.get() : nullptr;
}

}

// @gow2 0023922c
s32 sky_bands2(View* view, const be<f32>* color, be<f32>* band_color, const be<f32>* key, be<f32>* band_at) {
    engine::Camera* cam = view_first_camera(view);
    const engine::Mat4* m = &cam->local;
    if (s16(cam->joint) != -1) {
        if (u64(cam->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(cam, engine::g_xform_stamp);
        m = &cam->world;
    }
    const engine::Mat4 world = *m;
    const f32 pitch = std::fabs(math::acos_poly(world.m[9]));
    const f32 aspect = gfx_aspect_now();
    const f32 fov = view_first_camera(view)->fov;
    const f32 half = ((1.0f / aspect) * fov) * 0.5f;
    const f32 top = (half + pitch) / -3.1415920f + 1.0f;
    const f32 bottom = (pitch - half) / -3.1415920f + 1.0f;
    const be<f32>* c0 = color;
    const be<f32>* c1 = color + 4;
    const be<f32>* c2 = color + 8;
    const f32 k0 = key[0];
    band_at[0] = 0.0f;
    s32 n;
    if (!(top >= k0)) {
        band_copy(band_color + 4, c0);
        band_copy(band_color, c0);
        n = 2;
        if (!(bottom < key[0])) {
            const f32 span = bottom - top;
            band_at[1] = (f32(key[0]) - top) / span;
            if (bottom < key[1]) {
                band_lerp(band_color + 8, c0, c1, (bottom - f32(key[0])) / (f32(key[1]) - f32(key[0])));
                n = 3;
            } else {
                band_copy(band_color + 8, c1);
                band_at[2] = (f32(key[1]) - top) / span;
                if (bottom >= key[2]) {
                    band_at[3] = (f32(key[2]) - top) / span;
                    band_copy(band_color + 16, c2);
                    band_copy(band_color + 12, c2);
                    n = 5;
                } else {
                    band_lerp(band_color + 12, c1, c2, (bottom - f32(key[1])) / (f32(key[2]) - f32(key[1])));
                    n = 4;
                }
            }
        }
    } else if (!(bottom > key[2])) {
        const f32 k1 = key[1];
        if (top > k1) {
            band_lerp(band_color, c1, c2, (top - k1) / (f32(key[2]) - k1));
            band_lerp(band_color + 4, c1, c2, (bottom - f32(key[1])) / (f32(key[2]) - f32(key[1])));
            n = 2;
        } else if (bottom >= k1) {
            band_lerp(band_color, c0, c1, (top - k0) / (k1 - k0));
            band_at[1] = (f32(key[1]) - top) / (bottom - top);
            band_copy(band_color + 4, c1);
            band_lerp(band_color + 8, c1, c2, (bottom - f32(key[1])) / (f32(key[2]) - f32(key[1])));
            n = 3;
        } else {
            band_lerp(band_color, c0, c1, (top - k0) / (k1 - k0));
            band_lerp(band_color + 4, c0, c1, (bottom - f32(key[0])) / (f32(key[1]) - f32(key[0])));
            n = 2;
        }
    } else {
        const f32 k1 = key[1];
        const f32 k2 = key[2];
        if (top <= k1) {
            band_lerp(band_color, c0, c1, (top - k0) / (k1 - k0));
            const f32 span = bottom - top;
            band_at[1] = (f32(key[1]) - top) / span;
            band_copy(band_color + 4, c1);
            band_copy(band_color + 12, c2);
            band_copy(band_color + 8, c2);
            band_at[2] = (f32(key[2]) - top) / span;
            n = 4;
        } else if (top <= k2) {
            band_lerp(band_color, c1, c2, (top - k1) / (k2 - k1));
            band_at[1] = (f32(key[2]) - top) / (bottom - top);
            band_copy(band_color + 8, c2);
            band_copy(band_color + 4, c2);
            n = 3;
        } else {
            band_copy(band_color + 4, c2);
            band_copy(band_color, c2);
            n = 2;
        }
    }
    band_at[n - 1] = 1.0f;
    return n;
}

// @gow2 002c566c
void bloom_split_packet2(View* view, be<f32>* color, be<f32>* split, u32 z) {
    const f32 w = f32(s32(u32(g_video.render_w) << 4));
    const f32 h = f32(s32(u32(g_video.render_h) << 4));
    const s32 x0 = s32(w * f32(view->vp_x0));
    const s32 y0 = s32(h * f32(view->vp_y0));
    const s32 x_end = s32(w * f32(view->vp_x1)) - 8;
    const s32 y_end = s32(h * f32(view->vp_y1)) - 8;
    be<f32> band_at[5];
    be<f32> band_color[20];
    const s32 n = sky_bands2(view, color, band_color, split, band_at);
    s32 tv[5];
    s32 y[5];
    y[0] = y0;
    tv[0] = 0;
    tv[n - 1] = 0x1000;
    y[n - 1] = y_end;
    for (s32 i = 1; i < n - 1; ++i) {
        const f32 t = band_at[i];
        y[i] = s32(std::fma(f32(y[n - 1] - y[0]), t, f32(y[0])));
        tv[i] = s32(std::fma(t, f32(tv[n - 1] - tv[0]), f32(tv[0])));
    }
    const s32 columns = (x_end - x0 + 0x1ff) / 0x200;
    vif::put_word(u32(n * columns) | 0x8000);
    vif::put_word(0x51ae4000);
    vif::put_word(0x53531);
    vif::put_word(0);
    u32 r[5], g[5], b[5], a[5];
    for (s32 i = 0; i < n; ++i) {
        const be<f32>* c = &band_color[i * 4];
        a[i] = u32(s32(f32(c[3]) * 128.0f));
        r[i] = u32(s32(f32(c[0]) * 128.0f));
        g[i] = u32(s32(f32(c[1]) * 128.0f));
        b[i] = u32(s32(f32(c[2]) * 128.0f));
    }
    if (columns <= 0) return;
    const s32 du = 0x1000 / columns;
    s32 left = x0, right = x0 + 0x200;
    u32 u0 = 0;
    for (s32 col = 0;;) {
        const u32 u1 = u0 + u32(du);
        for (s32 i = 0; i < n; ++i) {
            const u32 kick = i == 0 ? 0xf000 : 0;
            vif::put_word(r[i]); vif::put_word(g[i]); vif::put_word(b[i]); vif::put_word(a[i]);
            vif::put_word(u0); vif::put_word(u32(tv[i])); vif::put_word(0); vif::put_word(0);
            vif::put_word(u32(left)); vif::put_word(u32(y[i])); vif::put_word(z); vif::put_word(kick);
            vif::put_word(u1); vif::put_word(u32(tv[i])); vif::put_word(0); vif::put_word(0);
            vif::put_word(u32(right)); vif::put_word(u32(y[i])); vif::put_word(z); vif::put_word(kick);
        }
        if (++col == columns) break;
        left += 0x200;
        const s32 next = right + 0x200;
        right = x_end > next ? next : x_end;
        u0 = u1;
    }
}

// @gow2 002c5df8
void bloom_apply2(RenderCmd* cmd, View* view) {
    auto* e = static_cast<Bloom*>(cmd);
    const bool paused = u32(g_008223e4) != 0;
    bool active = e->keys.get() != nullptr || u32(e->list2) != 0;
    if (!active && e->enabled && paused) active = true;
    bool rebuild = true;
    if (!paused) {
        render_effect_ramps2(e);
        bool keyed = false;
        if (u32(e->_30) == u32(g_video.frame)) {
            if (EffectKey* k = e->keys.get()) {
                bloom_params_from_keys2(&e->params, k);
                e->enabled = 1;
                keyed = true;
            }
        } else {
            e->_30 = u32(g_video.frame);
        }
        if (!keyed) {
            rebuild = false;
            if (e->enabled) {
                rebuild = true;
                bloom_params_construct(&e->params);
                e->enabled = 0;
            }
        }
    }
    render_effect_keys_clear(e);
    e->flags = u32(e->flags) & ~6u;
    if (!active) return;
    if (rebuild) {
        arena_begin(e->arena.get());
        vif::align16();
        vif::put_word(0x60000000u);
        vif::put_word(0);
        vif::align16();
        vif::pop_arena();
        if (u32(e->params.split) != 0) {
            arena_begin(e->arena_big.get());
            vif::begin_dma(0x60000000u);
            vif::put_word(0);
            vif::begin_direct();
            bloom_split_packet2(view, &e->params.color[0][0], &e->params._40, 0);
            vif::end_direct();
            vif::end_dma();
            vif::align16();
            vif::pop_arena();
        }
        e->flags = u32(e->flags) | 8;
    }
    if (u32(e->flags) & 8) {
        dma_call(e->arena.get());
        if (u32(e->params.split) != 0) dma_call(e->arena_big.get());
    }
    bloom_draw2(e);
}

}
