#include <cmath>

#include "gow1/foe/enemy_ai.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/touch_slots.h"
#include "gow1/mem/heap.h"
#include "gowc/game.h"

#if GOWC_GAME == 1
namespace gowc::game {
struct ViewportArrays;
extern ViewportArrays g_viewport_arrays;   // 0x53a018
u8* level_perm_or_innermost();             // 0x36de8
}
#else
namespace gowc::game {
u8* level_perm_or_innermost2();            // 0x40cbc
u8* path_search_statics2();                // 0x576c10
}
#endif

namespace gowc::foe {

namespace {

template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

#if GOWC_GAME == 1
u8* sv() { return reinterpret_cast<u8*>(&game::g_viewport_arrays); }
u8* level_heap_owner() { return game::level_perm_or_innermost(); }
#else
u8* sv() { return game::path_search_statics2(); }
u8* level_heap_owner() { return game::level_perm_or_innermost2(); }
#endif
bep<mem::Pool>& node_pool() { return fld<bep<mem::Pool>>(sv(), 0x00); }
engine::HeapArray* closed() { return reinterpret_cast<engine::HeapArray*>(sv() + 0x04); }
u8* open_data() { return fld<bep<u8>>(sv(), 0x1c).get(); }
be<s32>& open_top() { return fld<be<s32>>(sv(), 0x20); }
be<s32>& open_end() { return fld<be<s32>>(sv(), 0x24); }
engine::HeapArray* trail() { return reinterpret_cast<engine::HeapArray*>(sv() + 0x28); }
engine::HeapArray* found() { return reinterpret_cast<engine::HeapArray*>(sv() + 0x40); }

struct PathNode {
    be<f32> h;              // 0x00
    be<f32> g;              // 0x04
    be<u16> point;          // 0x08
    u8 _0a[2];
    bep<PathNode> parent;   // 0x0c
};
GOWC_SIZE(PathNode, 0x10);

struct OpenEntry {
    bep<PathNode> node;
    be<f32> cost;
};
OpenEntry* open_at(s32 i) { return reinterpret_cast<OpenEntry*>(open_data() + u32(i) * 8); }

void open_push(PathNode* n) {
    const s32 top = open_top();
    open_top() = top - 1;
    OpenEntry* e = open_at(top - 1);
    e->node = n;
    e->cost = f32(n->h) + f32(n->g);
    if (s32(open_end()) == top) return;
    s32 i = top;
    if (!(f32(open_at(i - 1)->cost) > f32(open_at(i)->cost))) return;
    for (;;) {
        OpenEntry* hi = open_at(i);
        OpenEntry* lo = open_at(i - 1);
        const OpenEntry t = *hi;
        *hi = *lo;
        *lo = t;
        i++;
        if (s32(open_end()) == i) return;
        if (f32(open_at(i)->cost) >= f32(open_at(i - 1)->cost)) return;
    }
}

void push_word(engine::HeapArray* a, u32 v) {
    if (u32(a->count) >= u32(a->capacity) && u32(a->grow_by)) engine::heap_array_grow_words(a, a->grow_by);
    reinterpret_cast<be<u32>*>(a->data.get())[u32(a->count)] = v;
    a->count = u32(a->count) + 1;
}

void push_half(engine::HeapArray* a, u16 v) {
    if (u32(a->count) >= u32(a->capacity) && u32(a->grow_by)) a->vt->grow(a, a->grow_by);
    reinterpret_cast<be<u16>*>(a->data.get())[u32(a->count)] = v;
    a->count = u32(a->count) + 1;
}

const be<f32>* point_xyz(u8* path, u32 i) { return ptr<be<f32>>(u32(fld<be<u32>>(path, 0x24)) + i * 0x18); }

}

// @gow1 00045b90
void enemy_path_nop_45b90() {}
// @gow1 00045b98
void enemy_path_nop_45b98() {}
// @gow1 00045b94
void patrol_site_destruct(PatrolSite*) {}

// @gow1 00045b9c @gow2 000528b8
void enemy_path_reset(u16) {
    if (!node_pool()) node_pool() = static_cast<mem::Pool*>(mem::heap_alloc(
        fld<bep<mem::Heap>>(level_heap_owner(), GOWC_PICK(0x74, 0x9c)).get(), 0x1018, 8));
    mem::Pool* p = node_pool().get();
    p->magic = mem::kPoolMagic;
    node_pool()->heap = fld<bep<mem::Heap>>(level_heap_owner(), GOWC_PICK(0x74, 0x9c));
    node_pool()->elem_size = 0x10;
    node_pool()->align = 4;
    node_pool()->grow = 0;
    node_pool()->chunks = nullptr;
    node_pool()->free = reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(node_pool().get()) + 0x18);
    u8* first = reinterpret_cast<u8*>(node_pool()->free.get());
    for (u32 i = 0; i < 0xff; i++) fld<be<u32>>(first, i * 0x10) = addr_of(first) + (i + 1) * 0x10;
    fld<be<u32>>(first, 0xff0) = 0u;
}

// @gow1 00045e78 @gow2 00052eac
s32 enemy_path_search(f32 width, PatrolSite* s, u32 from, u16 to, engine::HeapArray* out) {
    const be<f32>* tp = point_xyz(s->path.get(), to);
    const f32 tz = tp[2], tx = tp[0], ty = tp[1];
    if (u32(to) == from) {
        out->count = 0;
        push_half(out, to);
        return 1;
    }
    open_top() = s32(open_end());
    closed()->count = 0;
    auto* start = static_cast<PathNode*>(mem::pool_alloc(node_pool().get()));
    start->g = 0.0f;
    start->parent = nullptr;
    {
        const be<f32>* fp = point_xyz(s->path.get(), from);
        const f32 dy = f32(fp[1]) - ty, dx = f32(fp[0]) - tx, dz = f32(fp[2]) - tz;
        start->point = u16(from);
        start->h = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    }
    open_push(start);
    PathNode* cur;
    for (;;) {
        if (s32(open_end()) == s32(open_top())) return 0;
        cur = open_at(open_top())->node.get();
        open_top() = s32(open_top()) + 1;
        const u32 pt = u16(cur->point);
        if (u32(to) == pt) break;
        u8* path = s->path.get();
        u8* rec = ptr<u8>(u32(fld<be<u32>>(path, 0x24)) + pt * 0x18);
        const u8* links = ptr<u8>(u32(fld<be<u32>>(path, 0x2c)) + u32(s32(s16(fld<be<u16>>(rec, 0x12)))) * 4);
        const s32 nlinks = s32(s16(fld<be<u16>>(rec, 0xc))) + s32(s16(fld<be<u16>>(rec, 0xe)));
        push_word(closed(), addr_of(cur));
        for (s32 k = 0; k < nlinks; k++) {
            u8* pp = s->path.get();
            const s32 nb = s16(*reinterpret_cast<const be<u16>*>(links + u32(k) * 4));
            const be<f32>* cp = point_xyz(pp, pt);
            const be<f32>* np = point_xyz(pp, u32(nb));
            const f32 w = *ptr<be<f32>>(u32(fld<be<u32>>(pp, 0x30)) + u32(s32(s->width_field)) +
                                        u32(nb) * u32(fld<be<u32>>(fld<bep<u8>>(pp, 0x20).get(), 0x4c)));
            const f32 sy = f32(np[1]) - f32(cp[1]), sx = f32(np[0]) - f32(cp[0]), sz = f32(np[2]) - f32(cp[2]);
            const f32 step = std::sqrt(std::fmaf(sz, sz, std::fmaf(sx, sx, sy * sy)));
            if (w < width) continue;
            const f32 hy = ty - f32(np[1]), hx = tx - f32(np[0]), hz = tz - f32(np[2]);
            const f32 h = std::sqrt(std::fmaf(hz, hz, std::fmaf(hx, hx, hy * hy)));
            bool skip = false;
            const u32 nc = closed()->count;
            for (u32 j = 0; j < nc; j++) {
                auto* c = ptr<PathNode>(u32(reinterpret_cast<be<u32>*>(closed()->data.get())[j]));
                if (s32(u16(c->point)) == nb) {
                    skip = true;
                    break;
                }
            }
            if (skip) continue;
            const f32 g = f32(cur->g) + step;
            const s32 nopen = s32(open_end()) - s32(open_top());
            if (nopen != 0) {
                for (s32 j = 0; j < nopen; j++) {
                    PathNode* o = open_at(s32(open_top()) + j)->node.get();
                    if (s32(u16(o->point)) != nb) continue;
                    if (!o || !(f32(o->h) + f32(o->g) > g + h)) skip = true;
                    break;
                }
                if (skip) continue;
            }
            auto* n = static_cast<PathNode*>(mem::pool_alloc(node_pool().get()));
            n->h = h;
            n->g = g;
            n->point = u16(nb);
            n->parent = cur;
            open_push(n);
        }
    }
    trail()->count = 0;
    for (PathNode* n = cur; n; n = n->parent.get()) push_word(trail(), addr_of(n));
    out->count = 0;
    for (s32 i = s32(u32(trail()->count)) - 1; i >= 0; i--) {
        auto* n = ptr<PathNode>(u32(reinterpret_cast<be<u32>*>(trail()->data.get())[i]));
        push_half(out, n->point);
    }
    for (s32 i = 0; s32(u32(closed()->count)) > i; i++)
        mem::pool_free(node_pool().get(), ptr<void>(u32(reinterpret_cast<be<u32>*>(closed()->data.get())[i])));
    while (s32(open_end()) != s32(open_top())) {
        mem::pool_free(node_pool().get(), open_at(open_top())->node.get());
        open_top() = s32(open_top()) + 1;
    }
    return 1;
}

// @gow1 000466f8 @gow2 00053734
void enemy_path_find(f32 width, PatrolSite* s, u16 from, u16 to, be<u16>* out) {
    found()->count = 0;
    enemy_path_reset(fld<be<u16>>(fld<bep<u8>>(s->path.get(), 0x20).get(), 0x2e));
    u32 i = 0;
    if (enemy_path_search(width, s, from, to, found()) && u32(found()->count) != 0) {
        for (;;) {
            out[i] = reinterpret_cast<be<u16>*>(found()->data.get())[i];
            i++;
            if (u32(found()->count) <= i) break;
            if (i == 10) return;
        }
        if (i > 9) return;
    }
    out[i] = 0xffff;
}

// @gow1 00046830 @gow2 0005386c
u16 enemy_path_next(f32 width, PatrolSite* s, u16 from, u16 to) {
    found()->count = 0;
    enemy_path_reset(fld<be<u16>>(fld<bep<u8>>(s->path.get(), 0x20).get(), 0x2e));
    if (enemy_path_search(width, s, from, to, found()) && u32(found()->count) > 1)
        return reinterpret_cast<be<u16>*>(found()->data.get())[1];
    return from;
}

}
