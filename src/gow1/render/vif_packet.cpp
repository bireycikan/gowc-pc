#include "gow1/render/vif_packet.h"
#include "gow1/render/video.h"
#include "gow1/render/gs_texture.h"
#include "gow1/render/screen_fade.h"

extern "C" {
extern gowc::u8 g_006d2120[0x14];
extern gowc::be<gowc::u32> g_0052b878;
extern gowc::be<gowc::u32> g_006d0a18;
extern gowc::u8 g_0052b264[0x28];
extern gowc::be<gowc::u32> g_0052b280;
}

namespace gowc::boot {
void frame_finish_hook();
void lock_print(const char* name);
}

namespace gowc::render::vif {

namespace {
bep<mem::Arena>* arenas() { return reinterpret_cast<bep<mem::Arena>*>(g_0069e1f4); }
}

}

namespace gowc::render {

namespace {
FadeOutput& fade_out() { return *reinterpret_cast<FadeOutput*>(g_0052b264); }

void gs_ad(be<u64>* p, u64 data, u64 reg) {
    p[0] = data;
    p[1] = reg;
}
}

namespace {
void restart_top_arena() {
    mem::Arena* a = vif::arenas()[u32(g_0069e1dc)].get();
    g_0052b280 = 1u;
    a->lo_start = a->lo.get();
    for (u32 i = 0; i < 99; ++i) a->marks[i] = -1;
    vif::use_arena(vif::arenas()[u32(g_0069e1dc)].get());
}

be<u64>* begin_ad_list(u32 n) {
    vif::begin_dma(0x10000000u);
    *g_0069e1d0.get() = 0u;
    g_0069e1d0 = g_0069e1d0.get() + 1;
    vif::begin_direct();
    be<u32>* tag = g_0069e1d0.get();
    tag[3] = 0u;
    tag[0] = 0x8000u | n;
    tag[1] = 0x10000000u;
    tag[2] = 0xeu;
    return reinterpret_cast<be<u64>*>(tag + 4);
}

void end_list(be<u64>* end) {
    g_0069e1d0 = reinterpret_cast<be<u32>*>(end);
    vif::end_direct();
    vif::end_dma();
}

u64 frame_reg(u32 fbp, u32 psm, u32 width) { return u64(fbp) | u64(psm) << 24 | u64((width << 10) & 0x3f0000); }

void sprite_packet(u32 w, u32 h) {
    vif::begin_dma(0x10000000u);
    *g_0069e1d0.get() = 0u;
    g_0069e1d0 = g_0069e1d0.get() + 1;
    vif::begin_direct();
    be<u32>* p = g_0069e1d0.get();
    p[0] = 0x8001u;
    p[1] = 0x21034000u;
    p[2] = 0x55u;
    p[3] = 0u;
    p += 4;
    for (u32 i = 0; i < 4; ++i) p[i] = 0u;
    p += 4;
    p[0] = w << 4;
    p[1] = h << 4;
    p[2] = 0u;
    p[3] = 0u;
    g_0069e1d0 = p + 4;
    vif::end_direct();
    vif::end_dma();
}
}

// @gow1 00173444 @gow2 00268388
void gs_black_screen_packets() {
    restart_top_arena();
    be<u64>* p = begin_ad_list(11);
    const u32 ow = g_video.display_w, oh = g_video.display_h;
    gs_ad(p + 0, frame_reg(g_video.offsets[2], g_video.fmt_14, ow), 0x4d);
    gs_ad(p + 2, u64(u32(g_video.offsets[1])) | 1ull << 32 | u64(u32(g_video.color_fmt)) << 24, 0x4f);
    gs_ad(p + 4, 0, 0x19);
    gs_ad(p + 6, (u64(ow - 1) << 16 & 0xffffffff0000ull) | u64(oh - 1) << 48, 0x41);
    gs_ad(p + 8, 0x30000, 0x48);
    gs_ad(p + 10, 0x8000008080ull, 0x3b);
    gs_ad(p + 12, 1, 0x1a);
    gs_ad(p + 14, 1, 0x46);
    gs_ad(p + 16, 0, 0x45);
    gs_ad(p + 18, 0x44, 0x43);
    gs_ad(p + 20, 0x3f80000080000000ull, 0x01);
    end_list(p + 22);
    sprite_packet(ow, oh);

    const u32 w = g_video.render_w, h = g_video.render_h;
    p = begin_ad_list(2);
    gs_ad(p + 0, frame_reg(g_video.offsets[0], g_video.fmt_18, w), 0x4d);
    gs_ad(p + 2, u64(u32(g_video.offsets[1])) | u64(u32(g_video.color_fmt)) << 24, 0x4f);
    end_list(p + 4);
    sprite_packet(w, h);

    gs_finish_packet();
    vif::end_packet();
}

// @gow1 00172fb0
void gs_mpeg_end_copy_packets() {
    restart_top_arena();
    vif::begin_dma(0x10000000u);
    *g_0069e1d0.get() = 0u;
    g_0069e1d0 = g_0069e1d0.get() + 1;
    vif::begin_direct();
    be<u32>* tag = g_0069e1d0.get();
    tag[0] = 0xau;
    tag[3] = 0u;
    tag[1] = 0x10000000u;
    tag[2] = 0xeu;
    be<u64>* p = reinterpret_cast<be<u64>*>(tag + 4);
    const u32 ow = g_video.display_w, oh = g_video.display_h;
    gs_ad(p + 0, u64(u32(g_video.color_fmt)) << 24 | u64(u32(g_video.offsets[1])) | 1ull << 32, 0x4f);
    gs_ad(p + 2, 0x31001, 0x48);
    gs_ad(p + 4, 0, 0x19);
    gs_ad(p + 6, (u64(ow - 1) << 16 & 0xffffffff0000ull) | u64(oh - 1) << 48, 0x41);
    gs_ad(p + 8, 0, 0x3f);
    gs_ad(p + 10, 0x8000000064ull, 0x43);
    gs_ad(p + 12, 0x3f80000080808080ull, 0x01);
    gs_ad(p + 14, 0x60, 0x15);
    gs_ad(p + 16, u64(u32(g_video.offsets[2])) | u64(ow >> 6) << 16 | u64(u32(g_video.fmt_14)) << 24 | 0xff00000000000000ull,
          0x4d);
    gs_ad(p + 18, u64(u32(g_video.fmt_18)) << 20 | u64(u32(g_video.offsets[1])) << 5 | 0x6a8028000ull, 0x07);
    be<u32>* q = reinterpret_cast<be<u32>*>(p + 20);
    q[0] = 0x8002u;
    q[3] = 0u;
    q[1] = 0x41ab4000u;
    q[2] = 0x5353u;
    q += 4;
    const u32 x = ow << 4;
    const u32 h = oh << 4;
    const u32 half = u32(s32(h) >> 1);
    const u32 words[8][2] = {{8, 0xe08}, {0, half}, {0x2808, 0x1c08}, {x, h},
                             {8, 8},     {0, 0},    {0x2808, 0xe08},  {x, half}};
    for (const auto& w : words) {
        q[0] = w[0];
        q[1] = w[1];
        q[2] = 0u;
        q[3] = 0u;
        q += 4;
    }
    g_0069e1d0 = q;
    vif::end_direct();
    vif::end_dma();
    gs_finish_packet();
    vif::end_packet();
}

namespace {
be<u64>* begin_ad_open(u32 n) {
    vif::begin_dma(0x10000000u);
    *g_0069e1d0.get() = 0u;
    g_0069e1d0 = g_0069e1d0.get() + 1;
    vif::begin_direct();
    be<u32>* tag = g_0069e1d0.get();
    tag[0] = n;
    tag[3] = 0u;
    tag[1] = 0x10000000u;
    tag[2] = 0xeu;
    return reinterpret_cast<be<u64>*>(tag + 4);
}

void sprite_tag(u32 nloop_eop, u32 prim_word) {
    be<u32>* q = g_0069e1d0.get();
    q[3] = 0u;
    q[1] = prim_word;
    q[2] = 0x5353u;
    q[0] = nloop_eop;
    g_0069e1d0 = q + 4;
}

be<u64>* one_reg_tag() {
    be<u32>* t = g_0069e1d0.get();
    t[0] = 1u;
    t[3] = 0u;
    t[2] = 0xeu;
    t[1] = 0x10000000u;
    return reinterpret_cast<be<u64>*>(t + 4);
}

void put_qword(u32 a, u32 b) {
    be<u32>* q = g_0069e1d0.get();
    q[0] = a;
    q[3] = 0u;
    q[1] = b;
    q[2] = 0u;
    g_0069e1d0 = q + 4;
}

u64 frame_reg_rgb(u32 fbp, u32 psm, u32 width) {
    return u64(psm) << 24 | u64(fbp) | u64(width >> 6) << 16 | 0xff00000000000000ull;
}

u64 frame_tex0(u32 fbp, u32 psm, u32 width) {
    return u64(psm) << 20 | u64(u32(fbp << 5)) | u64(width >> 6) << 14 | 0x6a8000000ull;
}

s32 strip_count(u32 width) { return s32(width * 16u + 0x1ffu) / 512; }

s32 strip_step(s32 total, s32 n) { return n > 0 ? total / n : 0; }

be<u64>* copy_state(be<u64>* p, u32 w, u32 h) {
    gs_ad(p + 0, u64(u32(g_video.color_fmt)) << 24 | u64(u32(g_video.offsets[1])) | 1ull << 32, 0x4f);
    gs_ad(p + 2, 0x31001, 0x48);
    gs_ad(p + 4, 0, 0x19);
    gs_ad(p + 6, (u64(w - 1) << 16 & 0xffffffff0000ull) | u64(h - 1) << 48, 0x41);
    gs_ad(p + 8, 0, 0x3f);
    return p + 10;
}

constexpr u32 kSpriteBlend = 0x41ab4000u;
constexpr u32 kSpriteCopy = 0x418b4000u;
}

// @gow1 00171f58
void gs_frame_copy_blend(u32 alpha) {
    be<u64>* p = begin_ad_open(10);
    const u32 ow = g_video.display_w, oh = g_video.display_h;
    p = copy_state(p, ow, oh);
    gs_ad(p + 0, u64(alpha) << 32 | 100, 0x43);
    gs_ad(p + 2, 0x3f80000080808080ull, 0x01);
    gs_ad(p + 4, 0x60, 0x15);
    gs_ad(p + 6, frame_reg_rgb(g_video.offsets[2], g_video.fmt_14, ow), 0x4d);
    gs_ad(p + 8, frame_tex0(g_video.offsets[0], g_video.fmt_18, g_video.render_w), 0x07);
    g_0069e1d0 = reinterpret_cast<be<u32>*>(p + 10);

    const u32 w = g_video.render_w, h = g_video.render_h;
    const s32 n = strip_count(w);
    sprite_tag(u32(n) | 0x8000u, kSpriteBlend);
    const s32 step = strip_step(s32(ow << 4), n);
    u32 u = 8, x = 0;
    for (s32 i = 0; i < n; ++i) {
        put_qword(u, 8);
        u += 0x200;
        put_qword(x, 0);
        x += u32(step);
        put_qword(u, h * 16 + 8);
        put_qword(x, oh << 4);
    }
    vif::end_direct();
    vif::end_dma();
}

// @gow1 00172334
void gs_frame_copy_filtered() {
    be<u64>* p = begin_ad_open(10);
    const u32 ow = g_video.display_w, oh = g_video.display_h;
    p = copy_state(p, ow, oh);
    gs_ad(p + 0, 0x3f80000080808080ull, 0x01);
    gs_ad(p + 2, 0x60, 0x15);
    gs_ad(p + 4, frame_reg_rgb(g_video.offsets[0], g_video.fmt_18, g_video.render_w), 0x4d);
    gs_ad(p + 6, frame_tex0(g_video.offsets[0], g_video.fmt_18, g_video.render_w), 0x07);
    gs_ad(p + 8, 5, 0x09);
    g_0069e1d0 = reinterpret_cast<be<u32>*>(p + 10);

    const u32 w = g_video.render_w;
    const u32 h16 = u32(g_video.render_h) << 4;
    const s32 n = strip_count(w);
    sprite_tag(u32(n), kSpriteCopy);
    s32 step = strip_step(s32(w * 16), n);
    u32 x = 0;
    for (s32 i = 0; i < n; ++i) {
        const u32 u = u32(i) << 9;
        put_qword(u, 0);
        put_qword(x, 0);
        x += u32(step);
        put_qword(u + 0x200, h16);
        put_qword(x, h16);
    }

    p = one_reg_tag();
    gs_ad(p, frame_reg_rgb(g_video.offsets[2], g_video.fmt_14, ow), 0x4d);
    g_0069e1d0 = reinterpret_cast<be<u32>*>(p + 2);
    sprite_tag(u32(n), kSpriteCopy);
    step = strip_step(s32(ow << 4), n);
    x = 0;
    for (s32 i = 0; i < n; ++i) {
        const u32 u = u32(i) << 9;
        put_qword(u, 0);
        put_qword(x, 8);
        x += u32(step);
        put_qword(u + 0x200, h16);
        put_qword(x, oh * 16 + 8);
    }

    p = one_reg_tag();
    gs_ad(p, 0x3f80000000000000ull, 0x01);
    be<u32>* t = reinterpret_cast<be<u32>*>(p + 2);
    t[0] = 0x8002u;
    t[2] = 5u;
    t[1] = 0x1100c000u;
    t[3] = 0u;
    g_0069e1d0 = t + 4;
    put_qword(0, 0);
    put_qword(ow << 4, 0);
    vif::end_direct();
    vif::end_dma();
}

// @gow1 00172b58
void gs_frame_zoom_copy(s32 plain) {
    const FadeOutput& fade = fade_out();
    be<u64>* p = begin_ad_open(10);
    const u32 w = g_video.render_w, h = g_video.render_h;
    gs_ad(p + 0, u64(u32(g_video.color_fmt)) << 24 | u64(u32(g_video.offsets[1])) | 1ull << 32, 0x4f);
    gs_ad(p + 2, 0x30000, 0x48);
    gs_ad(p + 4, 0, 0x19);
    gs_ad(p + 6, (u64(w - 1) << 16 & 0xffffffff0000ull) | u64(h - 1) << 48, 0x41);
    gs_ad(p + 8, u64(u32(s32(fade.alpha))) << 32 | 0x21, 0x43);
    gs_ad(p + 10, 0, 0x3f);
    gs_ad(p + 12, u64(u32(s32(fade.blue))) << 16 | u64(u32(s32(fade.red))) | u64(u32(s32(fade.green))) << 8 |
                      0x3f80000080000000ull, 0x01);
    gs_ad(p + 14, 0x60, 0x15);
    gs_ad(p + 16, frame_reg_rgb(g_video.offsets[0], g_video.fmt_18, w), 0x4d);
    gs_ad(p + 18, frame_tex0(g_video.offsets[2], g_video.fmt_14, g_video.display_w), 0x07);
    g_0069e1d0 = reinterpret_cast<be<u32>*>(p + 20);

    const s32 value = fade.value;
    s32 u0 = value;
    s32 v0 = value;
    s32 u1 = s32(u32(g_video.display_w) << 4) - value;
    s32 v1 = s32(u32(g_video.display_h) << 4) - value;
    if (plain == 0) {
        u0 += 0x10;
        u1 += 0x10;
        v0 += 0x18;
        v1 += 0x18;
    }
    const s32 n = strip_count(w);
    sprite_tag(u32(n) | 0x8000u, kSpriteBlend);
    const s32 step = strip_step(s32(w * 16), n);
    if (n > 0) {
        const s32 ustep = strip_step(u1 - u0, n);
        u32 ua = u32(u0 + 8), ub = u32(u0 + ustep + 8), x = 0;
        for (s32 i = 0; i < n; ++i) {
            put_qword(ua, u32(v0 + 8));
            ua += u32(ustep);
            put_qword(x, 0);
            x += u32(step);
            put_qword(ub, u32(v1 + 8));
            ub += u32(ustep);
            put_qword(x, h << 4);
        }
    }
    vif::end_direct();
    vif::end_dma();
    if (plain == 0)
        gs_frame_copy_filtered();
    else
        gs_frame_copy_blend(0x80);
}

// @gow1 001dd860 @gow2 002d65cc
void gs_black_screen_kick() {
    vif::push_arena(reinterpret_cast<bep<mem::Arena>*>(g_006d2120 + 0x10)->get());
    gs_black_screen_packets();
    g_006d0a18 = 1u;
    vif::packet_marker(1, 0);
    boot::lock_print("Black Screen Kick");
    vif::align16();
    vif::pop_arena();
}

// @gow1 001de1cc
void gs_mpeg_end_copy_kick() {
    vif::push_arena(reinterpret_cast<bep<mem::Arena>*>(g_006d2120 + 0x10)->get());
    gs_mpeg_end_copy_packets();
    g_006d0a18 = 1u;
    vif::packet_marker(1, 0);
    boot::lock_print("MPEG End Copy Kick");
    vif::align16();
    vif::pop_arena();
}

}

#define GOW1_FN(name) fn_##name
extern "C" void GOW1_FN(001ddb98)() { gowc::render::vif::frame_arena_swap(); }
extern "C" void GOW1_FN(001dde0c)() { gowc::render::vif::frame_arena_callbacks(); }
extern "C" void GOW1_FN(001dd068)() { gowc::render::gs_frame_state_packet(); }
extern "C" void GOW1_FN(001dd410)() { gowc::render::gs_frame_end_packet(); }
