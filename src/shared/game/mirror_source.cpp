#include <cmath>

#include "sdk/libc/cxxrt.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_006a0fec[];
}

namespace gowc::engine { struct C13Part; }

namespace gowc::game {

struct GameView;
struct ViewSource;
struct MirrorState;

namespace {
struct ViewSourceVt {
    void (*camera)(engine::Mat4* out, ViewSource* self, engine::Mat4 eye, f32* near_plane);   // 0x00
};
struct Source {
    bep<const ViewSourceVt> vt;       // 0x00
    engine::Vec4 facing;              // 0x04
    engine::Vec4 toward;              // 0x14
    bep<engine::C13Part> node;        // 0x24
    be<u32> fade;                     // 0x28
    be<u32> keep_bit7;                // 0x2c
};
GOWC_SIZE(Source, 0x30);
struct SourceLink {
    bep<SourceLink> next;   // 0x00
    bep<SourceLink> prev;   // 0x04
    bep<Source> source;     // 0x08
};
struct Mirror {
    be<u32> fade;                    // 0x00
    be<u32> keep_bit7;               // 0x04
    bep<engine::C13Part> model;      // 0x08
    bep<Source> sources[2];          // 0x0c
};
GOWC_SIZE(Mirror, 0x14);

bep<GameView>* game_views() { return reinterpret_cast<bep<GameView>*>(g_006a0fec); }

// @gow1 00144a20 @gow2 00236cf0
void mirror_camera(engine::Mat4* out, ViewSource* self_, engine::Mat4 eye, f32*) {
    const Source* self = reinterpret_cast<const Source*>(self_);
    const f32 nx = self->facing.x, ny = self->facing.y, nz = self->facing.z, w = self->facing.w;
    auto reflect = [&](f32 px, f32 py, f32 pz, f32& rx, f32& ry, f32& rz) {
        const f32 t = (std::fmaf(nz, pz, std::fmaf(nx, px, ny * py)) - w) * -2.0f;
        ry = std::fmaf(ny, t, py);
        rx = std::fmaf(nx, t, px);
        rz = std::fmaf(nz, t, pz);
    };
    auto unit = [](f32& x, f32& y, f32& z) {
        const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            z = z * inv;
            y = y * inv;
            x = x * inv;
        }
    };
    const f32 ex = eye.m[12], ey = eye.m[13], ez = eye.m[14];
    f32 rx, ry, rz;
    reflect(ex, ey, ez, rx, ry, rz);
    f32 ax, ay, az;
    reflect(ex - f32(eye.m[8]), ey - f32(eye.m[9]), ez - f32(eye.m[10]), ax, ay, az);
    ax = ax - rx;
    ay = ay - ry;
    az = az - rz;
    unit(ax, ay, az);
    f32 bx, by, bz;
    reflect(ex - f32(eye.m[0]), ey - f32(eye.m[1]), ez - f32(eye.m[2]), bx, by, bz);
    bx = bx - rx;
    by = by - ry;
    bz = bz - rz;
    unit(bx, by, bz);
    f32 cx, cy, cz;
    reflect(ex + f32(eye.m[4]), ey + f32(eye.m[5]), ez + f32(eye.m[6]), cx, cy, cz);
    cx = cx - rx;
    cy = cy - ry;
    cz = cz - rz;
    unit(cx, cy, cz);
    out->m[4] = cx;
    out->m[5] = cy;
    out->m[6] = cz;
    *reinterpret_cast<be<u32>*>(&out->m[7]) = 0u;
    out->m[11] = -0.0f;
    out->m[12] = rx;
    out->m[13] = ry;
    out->m[14] = rz;
    out->m[0] = -bx;
    out->m[1] = -by;
    out->m[2] = -bz;
    out->m[8] = -ax;
    out->m[9] = -ay;
    out->m[10] = -az;
    out->m[15] = 1.0f;
    out->m[3] = -0.0f;
}

void view_source_pure(engine::Mat4*, ViewSource*, engine::Mat4, f32*) { gowc::sdk::pure_virtual_called(); }
const ViewSourceVt k_view_source_vt = {view_source_pure};   // @gow1 004d49d0 @gow2 00515690
const ViewSourceVt k_mirror_source_vt = {mirror_camera};    // @gow1 004d49c0 @gow2 00515680
}

// @gow1 00144898 @gow2 00236b68
ViewSource* game_view_add_mirror(GameView* g, engine::C13Part* node, u32 fade, u32 keep_bit7) {
    auto* src = static_cast<Source*>(mem::heap_alloc(mem::heap_current(), 0x30, 0x10));
    src->vt = &k_view_source_vt;
    src->node = node;
    src->fade = fade;
    src->keep_bit7 = keep_bit7;
    src->vt = &k_mirror_source_vt;
    auto* l = static_cast<SourceLink*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    l->next = nullptr;
    l->source = src;
    auto* ring = reinterpret_cast<SourceLink*>(reinterpret_cast<u8*>(g) + 0x1c);
    SourceLink* first = ring->next.get();
    l->prev = ring;
    ring->next = l;
    l->next = first;
    first->prev = l;
    return reinterpret_cast<ViewSource*>(src);
}

// @gow1 0014415c @gow2 00236484
void game_view_remove_source(GameView* g, ViewSource* src_) {
    auto* src = reinterpret_cast<Source*>(src_);
    auto* ring = reinterpret_cast<SourceLink*>(reinterpret_cast<u8*>(g) + 0x1c);
    SourceLink* l = ring->next.get();
    if (l == ring) return;
    while (l->source.get() != src) {
        l = l->next.get();
        if (l == ring) return;
    }
    SourceLink* prev = l->prev.get();
    prev->next = l->next.get();
    SourceLink* next = l->next.get();
    l->next = nullptr;
    next->prev = prev;
    l->prev = nullptr;
    mem::pool_free(mem::g_heaps.pool_12.get(), l);
    mem::free(src);
}

// @gow1 00144974 @gow2 00236c44
void mirror_update(MirrorState* m_) {
    auto* m = reinterpret_cast<Mirror*>(m_);
    for (u32 i = 0; i < 2; ++i) {
        GameView* g = game_views()[i].get();
        if (g && !m->sources[i])
            m->sources[i] = reinterpret_cast<Source*>(game_view_add_mirror(g, m->model.get(), u32(m->fade), u32(m->keep_bit7)));
    }
}

}
