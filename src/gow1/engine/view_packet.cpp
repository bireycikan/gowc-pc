#include <cmath>
#include "gow1/render/video.h"
#include <cstring>

#include "gow1/engine/view_packet.h"
#include "gow1/render/view.h"
#include "gow1/render/vif_packet.h"
#include "gow1/mem/frame_arena.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::be<gowc::u32> g_006a24b0;
extern gowc::be<gowc::u32> g_006a24b4[2];
}

namespace gowc::engine {

using render::View;

namespace {

void view_refresh(View* v) {
    auto* head = reinterpret_cast<render::ViewLink*>(&v->cameras);
    render::ViewLink* l = v->cameras.next.get();
    Camera* cam = l != head ? l->camera.get() : nullptr;
    if (u32(v->dirty) != 0 || (cam && (u32(cam->dirty) | u32(cam->attached)) != 0)) render::view_update(v);
}

s32 clamp_index(s32 v, s32 n) {
    if (v < 0) v = 0;
    return v < n ? v : n - 1;
}

mem::DoubleArena g_unpack_arena;
mem::DoubleArena g_gif_arena;

void arena_over(mem::DoubleArena* a, u8* buf, u32 bytes) {
    a->vt = &mem::g_arena_vt;
    a->flags = 0;
    for (auto& m : a->marks) m = -1;
    a->_648 = 0;
    a->_650 = 0;
    a->vt = &mem::g_double_arena_vt;
    a->half_words = bytes >> 2;
    a->half = 1;
    a->free_words = 0;
    a->max_free_words = 0;
    a->lo = buf;
    a->lo_start = buf;
    a->hi = buf + bytes;
    a->base = buf;
}

void arena_done(mem::DoubleArena* a) {
    a->vt = &mem::g_double_arena_vt;
    a->vt = &mem::g_arena_vt;
    if (u32(a->flags) & mem::kArenaOwnsBuffer) mem::free(a->base.get());
}

void put_scissor_xyoffset(const ViewPacket* p) {
    *g_0069e1d0.get() = u32(u64(p->scissor));
    render::vif::put32(u32(u64(p->scissor) >> 32));
    render::vif::put32(0x40);
    render::vif::put32(0);
    render::vif::put32(u32(u64(p->xyoffset)));
    render::vif::put32(u32(u64(p->xyoffset) >> 32));
    render::vif::put32(0x18);
    render::vif::put32(0);
    g_0069e1d0 = g_0069e1d0.get() + 1;
}

u32 next_vu_buffer() {
    const u32 t = 1 - u32(g_006a24b0);
    g_006a24b0 = t;
    return g_006a24b4[t];
}

}

// @gow1 001a4f5c
void view_packet_build(ViewPacket* p, View* v) {
    view_refresh(v);
    view_packet_set_offset(p, v->screen_offset);
    view_refresh(v);
    view_packet_set_scale(p, v->screen_scale);
    view_refresh(v);
    view_packet_set_proj(p, v->proj);
    view_refresh(v);
    view_refresh(v);
    view_packet_set_cull(p, &v->tan_x, v->screen_scale);

    const u32 w = render::g_video.render_w, h = render::g_video.render_h;
    const f32 fw = f32(w), fh = f32(h);
    const s32 x0 = s32(fw * f32(v->vp_x0));
    const s32 x1 = s32(fw * f32(v->vp_x1));
    const s32 y0 = s32(fh * f32(v->vp_y0));
    const s32 y1 = s32(fh * f32(v->vp_y1));
    const u32 ox = u32(0x800 - ((x0 + 1 + (x1 - 1)) >> 1)) << 4;
    const s64 oy = s64(0x800 - ((y1 + y0) >> 1));
    p->xyoffset = u64(ox) | (u64(oy) << 36);
    s32 sx0, sx1, sy0, sy1;
    if (u32(v->_3a4) != 0) {
        sx0 = 0;
        sx1 = s32(w) - 1;
        sy0 = 0;
        sy1 = s32(h) - 1;
    } else {
        sx0 = clamp_index(x0, s32(w));
        sx1 = clamp_index(x1 - 1, s32(w));
        sy0 = clamp_index(y0, s32(h));
        sy1 = clamp_index(y1 - 1, s32(h));
    }
    p->scissor = u64(u32(sx0)) | (u64(u32(sx1)) << 16) | (u64(u32(sy0)) << 32) | (u64(u32(sy1)) << 48);

    g_006a24b4[0] = 0x24b;
    g_006a24b4[1] = 0xf6;
    g_006a24b0 = 0;
    arena_over(&g_unpack_arena, p->unpack_area, 0x60);
    render::vif::push_arena(&g_unpack_arena);
    render::vif::begin_unpack(next_vu_buffer() + 1, 0x6c000000, 0);
    put_scissor_xyoffset(p);
    render::vif::end_unpack();
    render::vif::align16();
    std::memcpy(p->unpack, g_0069e1d8.get(), addr_of(g_0069e1d0.get()) - addr_of(g_0069e1d8.get()));   // @lib gow1 0031c028 memcpy
    render::vif::align16();
    render::vif::pop_arena();
    p->unpack_data = p->unpack;
    p->unpack_head = p->unpack_area;
    *reinterpret_cast<be<u16>*>(p->unpack_area) = u16(u32(g_006a24b4[1 - u32(g_006a24b0)]) + 1);

    g_006a24b4[0] = 0x24b;
    g_006a24b4[1] = 0xf6;
    g_006a24b0 = 0;
    arena_over(&g_gif_arena, p->gif_area, 0x80);
    render::vif::push_arena(&g_gif_arena);
    render::vif::begin_unpack(next_vu_buffer(), 0x6c000000, 0);
    be<u32>* tag = g_0069e1d0.get();
    g_0069e1e4 = 0x10;
    g_0069e1e0 = tag;
    tag[0] = 0x8000u;
    tag[1] = 0x10000000u;
    tag[2] = 0xeu;
    tag[3] = 0u;
    g_0069e1d0 = tag + 4;
    put_scissor_xyoffset(p);
    render::vif::end_gif();
    render::vif::end_unpack();
    render::vif::align16();
    std::memcpy(p->gif, g_0069e1d8.get(), addr_of(g_0069e1d0.get()) - addr_of(g_0069e1d8.get()));   // @lib gow1 0031c028 memcpy
    render::vif::align16();
    render::vif::pop_arena();
    p->gif_data = p->gif;
    p->gif_head = p->gif_area;
    *reinterpret_cast<be<u16>*>(p->gif_area) = u16(next_vu_buffer());

    arena_done(&g_gif_arena);
    arena_done(&g_unpack_arena);
}

// @gow1 001a5afc
u32 view_packet_new(View* v) {
    view_refresh(v);
    mem::Arena* a = render::g_video.arena.get();
    auto* p = reinterpret_cast<ViewPacket*>(a->hi.get() - sizeof(ViewPacket));
    a->hi = reinterpret_cast<u8*>(p);
    view_packet_build(p, v);
    return addr_of(p);
}

}
