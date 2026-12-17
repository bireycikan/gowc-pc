#include "engine/render/draw_passes_shared.h"

#include <climits>
#include <cmath>

#include "gowc/game.h"
#include "gow1/core/trig.h"
#include "gow1/engine/material_pages.h"
#include "gow1/render/video.h"
#include "gow1/render/vif_packet.h"

extern "C" {
extern gowc::be<gowc::u32> g_006a2498;
extern gowc::be<gowc::u64> g_006a24e0[5];
extern gowc::be<gowc::u32> g_006d0a24;
extern gowc::be<gowc::u32> g_006a249c, g_006a24a0;
}

namespace gowc::engine {
// @gow1 0019fac8 @gow2 002973e8
void part_shader_hook(u32) {}
}

namespace gowc::render {

namespace {
u32 word(u32 addr, u32 off) { return *ptr<be<u32>>(addr + off); }
void put(u32 v) {
    *g_0069e1d0.get() = v;
    g_0069e1d0 = g_0069e1d0.get() + 1;
}
u32 pages_band_word(u32 i) { return u32(engine::g_material_pages.bands[i / 8].w[i % 8]); }
}

// @gow1 0019ada8 @gow2 00291870
void vu_upload_ref(u32 from, u32 to) {
    g_006a2498 = from;
    vif::align16();
    be<u32>* p = g_0069e1d0.get();
    p[1] = from;
    p[0] = ((to - from + 0xf) >> 4) | 0x30000000u;
    g_0069e1d0 = p + 2;
}

// @gow1 0019ae0c @gow2 002918d4
void vu_upload_ref_base(u32 from, u32 to, u32 base, u32 offset) {
    g_006a2498 = from;
    vif::align16();
    be<u32>* p = g_0069e1d0.get();
    g_0069e1d0 = p + 2;
    p[1] = from;
    p[0] = ((to - from + 0xf) >> 4) | 0x30000000u;
    put(base | 0x03000000u);
    put(offset | 0x02000000u);
}

// @gow1 001d843c @gow2 002d1310
void pass_obj_begin(void*) {}
// @gow1 001d8440 @gow2 002d1314
void pass_obj_end(void*, s32) {}

// @gow1 001a12d8 @gow2 002be838
void pass_list_hook_parts(PassListView* p, u32 group, u32 kind) {
    const s32 first = s32(u32(pages_band_word(kind * 8)));
    const s32 end = s32(u32(pages_band_word(kind * 8 + 7)));
    const s32 from = first + 2;
    if (from == end) return;
    for (u32 half = 0; half < 2; ++half) {
        if (from >= end) continue;
        be<u32>* words = ptr<be<u32>>(u32(p->tables[group][half].words));
        for (s32 i = from; i < end; ++i) {
            const u32 node = words[i];
            if (!node) continue;
            if (const u32 shader = word(word(node, 0xc), GOWC_PICK(0x38, 0x44))) engine::part_shader_hook(shader);
        }
    }
}

// @gow1 001a13ec @gow2 002be94c
u32 pass_list_chain_empty(PassListView* p, u32 group, u32 slot) {
    const s32 v = s32(u32(ptr<be<u32>>(u32(p->tables[group][0].words))[slot]));
    const u32 mag = u32(v < 0 ? -v : v);
    return (mag - 1) >> 31;
}

// @gow1 001a142c @gow2 002be98c
void pass_run(void* , u32 group, s32* kind, s32 pass, s32* from, s32* to) {
    auto r = [group](u32 i) { return s32(u32(pages_band_word(group * 8 + i - 1))); };
    if (pass == 0) {
        switch (*kind) {
        case 0:
            *from = r(1) + 2;
            *to = r(8);
            return;
        case 1:
            *from = r(1) + 2;
            *to = r(5);
            return;
        case 2:
            *from = r(5);
            *to = r(6);
            *kind = 1;
            return;
        case 3:
            *from = r(6);
            *to = r(7);
            *kind = 1;
            return;
        case 4:
            *from = r(7);
            *to = r(8);
            *kind = 1;
            return;
        default:
            return;
        }
    }
    if (pass == 1) {
        *from = r(1) + 2;
        *to = r(3);
        return;
    }
    *from = r(3);
    *to = *kind == 0 ? r(8) : r(5);
}

namespace {
s32 vram_block(const GsTexture* t) {
    const u8* slot = t->vram.get();
    if (slot && *reinterpret_cast<const be<u32>*>(slot + 4) == addr_of(t))
        return s16(u16(*reinterpret_cast<const be<u16>*>(slot)));
    return -1;
}
}

// @gow1 0019fac0 @gow1 0019fac4 @gow1 0019fad0 @gow1 0019fad4 @gow1 0019fe10 @gow2 002973e0 @gow2 002973e4 @gow2 002973ec @gow2 002973f0 @gow2 002973f4 @gow2 002973f8
void draw_empty_slot() {}

// @gow1 0019fad8 @gow2 00297904
void tex_layer_gs(TexLayer* l, MaterialLayer* , u64 mode, u8* regs) {
    auto* out = reinterpret_cast<be<u64>*>(regs + 0xa0);
    u64 clut = 0, clut_fmt = 0;
    if (GsTexture* c = l->clut.get()) {
        clut = u64(s64(vram_block(c))) << 37;
        clut_fmt = u64(u16(c->psm)) << 51 | 0x2000000000000000ull;
    }
    const u64 tfx = ((mode & 4) != 0 && (mode & 2) == 0) ? 0x1800000000ull : 0;
    const u64 mag = (mode >> 16) & 1;
    const GsTexture* t = l->texture.get();
    out[0] = u64(t->log2_w) << 26 | u64(u32(vram_block(t))) | 0x400000000ull | u64(t->tbw) << 14 |
             u64(u16(t->psm)) << 20 | u64(t->log2_h) << 30 | tfx | clut | clut_fmt;
    const u64 wrap = ((mode >> 20) & 3) | ((u32(mode) >> 20) & 0xc);
    TexLayer* m = l->next.get();
    if (!m) {
        out[4] = mag << 5 | 0x40;
        out[2] = wrap;
        return;
    }
    u32 mip[8][2] = {};
    s32 n = 0;
    do {
        const GsTexture* mt = m->texture.get();
        const u32 w = u32(u16(mt->w)) >> 6;
        mip[n][1] = w != 0 ? w : 1;
        mip[n][0] = u32(vram_block(mt));
        ++n;
        m = m->next.get();
    } while (m);
    auto miptbp = [&](int i) {
        return u64(mip[i][0]) | u64(mip[i][1]) << 14 | u64(mip[i + 1][0]) << 20 | u64(mip[i + 1][1]) << 34 |
               u64(mip[i + 2][0]) << 40 | u64(mip[i + 2][1]) << 54;
    };
    out[6] = miptbp(0);
    if (n > 3) out[8] = miptbp(3);
    out[4] = mag << 5 | ((mode & 0x8000) != 0 ? 0x140 : 0x100) | (u64(s64(n)) << 2 & 0x3fffffffcull) |
             u64(u32(l->lod_k)) << 32;
    out[2] = wrap;
}

// @gow1 0019fe14 @gow2 002973fc
u64 tex_layer_state(TexLayer* l, u32* regs, u64 bits, u64 mask) {
    const u64 m = (u64(l->mode) & mask) | bits;
    if ((m & 0x18004) != (u64(l->mode_default) & 0x18004)) {
        *regs = addr_of(&g_006a24e0[0]);
        return m;
    }
    const s32 used = l->used_stamp;
    if (s32(l->stamp) != used) l->used_stamp = used + 1;
    *regs = addr_of(&l->regs[0]);
    return m;
}

// @gow1 0019fe7c @gow2 00297464
void tex_layer_touch(TexLayer* l) {
    const s32 used = l->used_stamp;
    if (s32(l->stamp) == used) return;
    l->used_stamp = used + 1;
}

namespace {
s32 trunc_s32(f32 v) {
    if (std::isnan(v)) return INT32_MIN;
    if (v >= 2147483648.0f) return INT32_MAX;
    if (v < -2147483648.0f) return INT32_MIN;
    return s32(v);
}
}

// @gow1 0018e1a4 @gow2 002837a4
void part_uv_animate(u32 rec, u32 index, u32 part) {
    auto* r = ptr<be<u32>>(rec);
    r[0] = u32(g_video.frame);
    const u32 flags = word(part, GOWC_PICK(0x54, 0x3c));
    const u32 first = r[6 + index * 2];
    const u32 end = r[7 + index * 2];
    auto run = [&](u32 i, auto&& pair) {
        const u32 at = (first + i) * 4;
        const u32 n = word(u32(r[5]), at);
        be<s32>* src = ptr<be<s32>>(word(u32(r[4]), at));
        be<s32>* dst = ptr<be<s32>>(word(u32(r[2 + u32(g_006d0a24)]), at));
        if (n <= 1) return;
        for (u32 e = 1; e < n; ++e) pair(src + e * 2, dst + e * 2);
    };
    if (flags & 2) {
        const f32 angle = *ptr<be<f32>>(part + 0x28);
        const f32 c = math::sin_cos(angle, 1);
        const f32 s = math::sin_cos(angle, 0);
        if (end <= first) return;
        const f32 su = *ptr<be<f32>>(part + 0x2c), sv = *ptr<be<f32>>(part + 0x30);
        for (u32 i = 0; i < end - first; ++i)
            run(i, [&](be<s32>* sp, be<s32>* dp) {
                const f32 dv = f32(s32(sp[1])) - 2048.0f;
                const f32 du = f32(s32(sp[0])) - 2048.0f;
                const f32 u = su * std::fmaf(c, du, -(s * dv));
                const f32 v = sv * std::fmaf(s, du, c * dv);
                dp[0] = trunc_s32(u) + 0x800;
                dp[1] = trunc_s32(v) + 0x800;
            });
        return;
    }
    if ((flags & 0xc) == 0) return;
    const s32 su = trunc_s32(f32(*ptr<be<f32>>(part + 0x2c)) * 4096.0f);
    const s32 sv = trunc_s32(f32(*ptr<be<f32>>(part + 0x30)) * 4096.0f);
    if (end <= first) return;
    for (u32 i = 0; i < end - first; ++i)
        run(i, [&](be<s32>* sp, be<s32>* dp) {
            dp[1] = (s32(u32(sv) * u32(s32(sp[1]) - 0x800)) >> 12) + 0x800;
            dp[0] = (s32(u32(su) * u32(s32(sp[0]) - 0x800)) >> 12) + 0x800;
        });
}

PassListView* list_a() { return ptr<PassListView>(u32(g_006a249c)); }
PassListView* list_b() { return ptr<PassListView>(u32(g_006a24a0)); }

u64 gs_frame(u64 mask) {
    return u64(u32(g_video.offsets[0])) | u64((u32(g_video.render_w) >> 6) & 0x3ffffff) << 16 |
           u64(u32(g_video.fmt_18)) << 24 | mask << 32;
}

void gs_regs(u32 n, const u64* pairs) {
    vif::begin_dma(0x10000000);
    put(0x10000000);
    vif::begin_direct();
    be<u32>* p = g_0069e1d0.get();
    p[0] = 0x8000 | n;
    p[1] = 0x10000000;
    p[2] = 0xe;
    p[3] = 0;
    auto* q = reinterpret_cast<be<u64>*>(p + 4);
    for (u32 i = 0; i < n * 2; ++i) q[i] = pairs[i];
    g_0069e1d0 = p + 4 + n * 4;
    vif::end_direct();
    vif::end_dma();
}

// @gow1 0019bcdc @gow2 002921c4
void pass_lists_group1(void* , u32, u32 masked, u32 hooks) {
    if (hooks) {
        pass_list_hook_parts(list_b(), 1, 0);
        pass_list_hook_parts(list_a(), 1, 0);
    }
    if (masked) {
        const u64 regs[4] = {gs_frame(0xffffffffull), 0x4c, gs_frame(0xffffffffull), 0x4d};
        gs_regs(2, regs);
    }
    for (u32 row = 0; row < 5; ++row) {
        if (u32(list_b()->used[1][row]) != 0) list_b()->vt->note(list_b(), 1, 0, row, 0);
        if (u32(list_a()->used[1][row]) != 0) list_a()->vt->note(list_a(), 1, 0, row, 0);
    }
    if (masked) {
        const u64 regs[4] = {gs_frame(0), 0x4c, gs_frame(0), 0x4d};
        gs_regs(2, regs);
    }
}

}
