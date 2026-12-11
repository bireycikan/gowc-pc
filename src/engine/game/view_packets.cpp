#include "engine/game/view_packets.h"

#include "gow1/mem/heap.h"
#include "gow1/render/vif_packet.h"

namespace gowc::game {

using render::g_video;

namespace gsp {

be<u32>* cursor() { return g_0069e1d0.get(); }
void set_cursor(be<u32>* p) { g_0069e1d0 = p; }

void put4(u32 a, u32 b, u32 c, u32 d) {
    be<u32>* q = cursor();
    q[0] = a;
    q[1] = b;
    q[2] = c;
    q[3] = d;
    set_cursor(q + 4);
}

void gif_tag(u32 nloop, u32 prim_word, u32 regs) { put4(nloop, prim_word, regs, 0u); }

s32 strips_of(s32 span) { return (span + 0x1ff) / 512; }

s32 frame_w16() { return s32(u32(g_video.render_w) << 4); }
s32 frame_h16() { return s32(u32(g_video.render_h) << 4); }

u64 zbuf_masked() { return u64(u32(g_video.color_fmt)) << 24 | u64(u32(g_video.offsets[1])) | 1ull << 32; }


void dma_call(mem::Arena* a) {
    const u32 target = addr_of(a->lo.get());
    be<u32>* p = cursor();
    while (addr_of(p) & 0xf) *p++ = 0u;
    p[1] = target;
    p[0] = 0x50000000u;
    set_cursor(p + 2);
}

mem::Arena* packet_arena_make(u32 size, u32 hi) {
    auto* a = static_cast<mem::Arena*>(mem::alloc(0x658));
    a->flags = 0;
    a->vt = &mem::g_arena_vt;
    for (auto& m : a->marks) m = -1;
    a->_648 = 0;
    a->_650 = 0;
    u8* buf = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), size, 0x40));
    a->hi = buf + hi;
    a->flags = u32(a->flags) | mem::kArenaOwnsBuffer;
    a->base = buf;
    a->lo_start = buf;
    a->lo = buf;
    return a;
}

}

using namespace gsp;

// @gow1 00145fb4 @gow2 00238684
void gs_context2_state(u64 alpha, u64 test, u64 frame, u64 zbuf, u64 rgba) {
    be<u32>* t = cursor();
    t[0] = 7u;
    t[3] = 0u;
    t[2] = 0xeu;
    t[1] = 0x10000000u;
    auto* d = reinterpret_cast<be<u64>*>(t + 4);
    d[0] = zbuf;
    d[1] = 0x4f;
    d[2] = test;
    d[3] = 0x48;
    d[4] = 0;
    d[5] = 0x19;
    d[6] = ((u64(u32(g_video.render_w)) - 1) << 16 & 0xffffffff0000ull) | (u64(u32(g_video.render_h)) - 1) << 48;
    d[7] = 0x41;
    d[8] = alpha;
    d[9] = 0x43;
    d[10] = rgba | 0x3f80000000000000ull;
    d[11] = 1;
    d[12] = frame;
    d[13] = 0x4d;
    set_cursor(t + 0x20);
}

// @gow1 00146110 @gow2 002387e0
void strips_shrink(s32 src_w, s32 src_h, s32 dst_w, s32 dst_h, u32 u0, u32 v0) {
    const s32 n = strips_of(src_w);
    const s32 step = n != 0 ? dst_w / n : 0;
    gif_tag(u32(n), kSpriteBlend, kUvXyzUvXyz);
    if (n <= 0) return;
    u32 u = u0;
    u32 x = 0;
    for (s32 i = 0; i < n; ++i) {
        put4(u, v0, 0u, 0u);
        u += 0x200;
        put4(x, 0u, 0u, 0u);
        x += u32(step);
        put4(u, v0 + u32(src_h), 0u, 0u);
        put4(x, u32(dst_h), 0u, 0u);
    }
}

// @gow1 00146200 @gow2 002388d0
void strips_grow(s32 src_w, s32 src_h, s32 dst_w, s32 dst_h, u32 u0, u32 v0) {
    const s32 n = strips_of(dst_w);
    const s32 step = n != 0 ? src_w / n : 0;
    gif_tag(u32(n) | 0x8000u, kSpriteBlend, kUvXyzUvXyz);
    if (n <= 0) return;
    u32 u = u0;
    u32 x = 0;
    for (s32 i = 0; i < n; ++i) {
        put4(u, v0, 0u, 0u);
        u += u32(step);
        put4(x, 0u, 0u, 0u);
        x += 0x200;
        put4(u, v0 + u32(src_h), 0u, 0u);
        put4(x, u32(dst_h), 0u, 0u);
    }
}

// @gow1 001462fc @gow2 002389cc
void strips_square(u32 size, u32 base) {
    const u32 s16 = size << 4;
    const s32 n = strips_of(s32(s16));
    gif_tag(u32(n) | 0x8000u, kSpriteBlend, kUvXyzUvXyz);
    if (n <= 0) return;
    u32 x = 0;
    for (s32 i = 0; i < n; ++i) {
        put4(base + x, base, 0u, 0u);
        put4(x, 0u, 0u, 0u);
        x += 0x200;
        put4(base + x, s16 + base, 0u, 0u);
        put4(x, s16, 0u, 0u);
    }
}

// @gow1 001463f4 @gow2 00238ac4
void strips_flat(s32 x0, s32 y0, s32 x1, s32 y1, u32 z) {
    const s32 n = strips_of(x1 - x0);
    gif_tag(u32(n) | 0x8000u, 0x21234000u, 0x55u);
    if (n <= 0) return;
    s32 x = x0;
    s32 xe = x0 + 0x200;
    for (s32 i = 0; i < n; ++i) {
        const s32 next = xe + 0x200;
        put4(u32(x), u32(y0), z, 0u);
        x += 0x200;
        put4(u32(xe), u32(y1), z, 0u);
        xe = x1 <= next ? x1 : next;
    }
}

// @gow1 001464bc @gow2 00238b8c
void frame_flat(u32 z) { strips_flat(0, 0, frame_w16(), frame_h16(), z); }

// @gow1 001464e8 @gow2 00238bb8
void strips_textured(s32 x0, s32 y0, s32 x1, s32 y1, u32 z) {
    const s32 n = strips_of(x1 - x0);
    gif_tag(u32(n) | 0x8000u, kSpriteBlend, kUvXyzUvXyz);
    if (n <= 0) return;
    s32 x = x0;
    s32 xe = x0 + 0x200;
    for (s32 i = 0; i < n; ++i) {
        const s32 next = xe + 0x200;
        put4(u32(x + 8), u32(y0 + 8), 0u, 0u);
        put4(u32(x), u32(y0), z, 0u);
        x += 0x200;
        put4(u32(xe + 8), u32(y1 + 8), 0u, 0u);
        put4(u32(xe), u32(y1), z, 0u);
        xe = x1 <= next ? x1 : next;
    }
}

// @gow1 00146630 @gow2 00238d00
void frame_textured(u32 z) { strips_textured(0, 0, frame_w16(), frame_h16(), z); }

// @gow1 0014665c @gow2 00238d2c
void frame_half_copy(u32 src, u64 dst) {
    be<u32>* t = cursor();
    t[0] = 10u;
    t[3] = 0u;
    t[2] = 0xeu;
    t[1] = 0x10000000u;
    auto* d = reinterpret_cast<be<u64>*>(t + 4);
    const u32 w = g_video.render_w;
    d[0] = zbuf_masked();
    d[1] = 0x4f;
    d[2] = 0x30000;
    d[3] = 0x48;
    d[4] = 0;
    d[5] = 0x19;
    d[6] = ((u64(w) - 1) << 16 & 0xffffffff0000ull) | (u64(u32(u32(g_video.render_h) << 1)) - 1) << 48;
    d[7] = 0x41;
    d[8] = 0x3f80000080808080ull;
    d[9] = 1;
    d[10] = 0x8000000000ull;
    d[11] = 0x3b;
    d[12] = 0;
    d[13] = 0x3f;
    d[14] = 0;
    d[15] = 0x15;
    d[16] = u64(u32(src << 5)) | u64(u32(g_video.render_w) >> 6) << 14 | 0xea8200000ull;
    d[17] = 7;
    d[18] = dst | u64(u32(g_video.render_w) >> 6) << 16 | 0x3fff02000000ull;
    d[19] = 0x4d;
    set_cursor(t + 0x2c);

    const u32 h = g_video.render_h;
    const s32 w16 = s32(u32(g_video.render_w) << 4);
    const s32 n = (w16 + 0xff) / 256;
    gif_tag(u32(n) | 0x8000u, 0x418b4000u, kUvXyzUvXyz);
    if (n <= 0) return;
    const u32 v1 = (h << 5) - 1;
    const u32 y1 = (h << 5) - 9;
    u32 u = 8;
    s32 xe = 0x80;
    for (s32 i = 0; i < n; ++i) {
        const s32 next = xe + 0x100;
        put4(u, 8u, 0u, 0u);
        put4(u + 0x78, 0u, 0u, 0u);
        u += 0x100;
        put4(u32(xe + 8), v1, 0u, 0u);
        put4(u32(xe + 0x80), y1, 0u, 0u);
        xe = w16 <= next ? w16 : next;
    }
}

}
