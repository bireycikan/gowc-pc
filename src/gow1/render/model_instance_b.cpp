#include <cmath>

#include "gow1/render/debug_labels.h"
#include "gow1/render/dinkum_vector.h"
#include "gow1/render/gfx.h"

namespace gowc::render {

namespace {
ps3std::vector<DebugLabel>* labels(u8* owner) { return reinterpret_cast<ps3std::vector<DebugLabel>*>(owner + 0x40); }

struct DebugLine {
    be<u32> w[4];   // 0x00
    be<s32> ttl;    // 0x10
};
static_assert(sizeof(DebugLine) == 0x14);
}

// @gow1 00221220 @gow2 00170f60
void debug_labels_draw(u8* owner) {
    Gfx* g = g_gfx.get();
    DebugLabel* first = labels(owner)->first.get();
    if (!first) return;
    const u32 bytes = addr_of(labels(owner)->last.get()) - addr_of(first);
    if (!(bytes + 0x37 > 0x6e)) return;
    const be<f32>* A = g->matrix_050;
    const be<f32>* B = g->matrix_290;
    f32 M[4][4];
    for (u32 i = 0; i < 4; ++i)
        for (u32 j = 0; j < 4; ++j)
            M[i][j] = std::fmaf(B[i * 4 + 3], A[12 + j],
                                std::fmaf(B[i * 4 + 2], A[8 + j],
                                          std::fmaf(B[i * 4 + 0], A[j], f32(B[i * 4 + 1]) * f32(A[4 + j]))));
    for (DebugLabel* e = first; e != labels(owner)->last.get(); ++e) {
        const f32 py = e->pos[1], px = e->pos[0], pz = e->pos[2];
        const f32 w = M[3][3] + std::fmaf(M[2][3], pz, std::fmaf(M[0][3], px, M[1][3] * py));
        const f32 z = M[3][2] + std::fmaf(M[2][2], pz, std::fmaf(M[0][2], px, M[1][2] * py));
        const f32 inv = 1.0f / w;
        if (z * inv >= 1.0f) continue;
        const f32 y = M[3][1] + std::fmaf(M[2][1], pz, std::fmaf(M[0][1], px, M[1][1] * py));
        const f32 x = M[3][0] + std::fmaf(M[2][0], pz, std::fmaf(M[0][0], px, M[1][0] * py));
        const f32 sx = std::fmaf(x, inv, 1.0f) * 0.5f;
        const f32 sy = (1.0f - y * inv) * 0.5f;
        gfx_draw_text(g, e->text.c_str(), f32(s32(g->surface_width)) * sx, f32(s32(g->surface_height)) * sy, 0,
                      &e->color, 0);
    }
}

namespace {
template <class T>
bool any(const ps3std::vector<T>* v, const T* first) {
    if (!first) return false;
    const u32 bytes = addr_of(v->last.get()) - addr_of(first);
    return bytes + (sizeof(T) - 1) > 2 * (sizeof(T) - 1);
}
}

// @gow1 00221654 @gow2 00171394
void debug_drawer_tick(u8* owner, u32 advance) {
    for (u32 off = 0x20; off <= 0x30; off += 0x10) {
        auto* w = reinterpret_cast<be<u32>*>(owner + off);
        if (u32(w[2]) != u32(w[1])) w[2] = u32(w[1]);
    }
    if (!advance) return;
    for (u32 k = 0; k < 2; ++k) {
        auto* v = reinterpret_cast<ps3std::vector<DebugLine>*>(owner + (k != 0 ? 0x10 : 0));
        DebugLine* const first = v->first.get();
        DebugLine* it = first;
        while (it != v->last.get()) {
            it->ttl = s32(it->ttl) - 1;
            if (s32(it->ttl) > 0) {
                ++it;
                continue;
            }
            DebugLine* last = v->last.get();
            if (it + 1 != last) *it = last[-1];
            if (any(v, first)) v->last = last - 1;
        }
    }
    auto* v = labels(owner);
    DebugLabel* it = v->first.get();
    while (it != v->last.get()) {
        it->ttl = s32(it->ttl) - 1;
        if (s32(it->ttl) >= 1) {
            ++it;
            continue;
        }
        DebugLabel* last = v->last.get();
        if (it + 1 != last) *it = last[-1];
        if (any(v, v->first.get())) {
            v->last.get()[-1].~DebugLabel();
            v->last = v->last.get() - 1;
        }
    }
}

// @gow1 00221b1c @gow2 0017185c
void debug_label_add(u8* owner, const char* text, const be<f32>* pos, f32 size, const be<u32>* color, u32 a,
                     s32 ttl) {
    DebugLabel l;
    l.text = text;
    l.pos[1] = f32(pos[1]);
    l.pos[0] = f32(pos[0]);
    l.pos[2] = f32(pos[2]);
    l.size = size;
    l.color = u32(*color);
    l._30 = a;
    l.ttl = ttl;
    dinkum::push_back(labels(owner), l, label_vec_insert_n);
}

}
