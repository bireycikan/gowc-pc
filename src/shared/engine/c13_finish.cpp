#include "gow1/engine/c13_part.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" gowc::u8 g_006d0a2c[];

namespace gowc::engine {

namespace {
struct LinkRing {
    bep<LinkRing> next, prev;
    bep<void> item;
};
}

// @gow1 00195a4c @gow2 0028c1c0
void c13_obj_finish(C13Obj* o) {
    auto* ring = ptr<LinkRing>(u32(o->def._04));
    if (ring) {
        for (LinkRing* n = ring->next.get(); n != ring; n = n->next.get()) {
            auto* item = static_cast<ObjHdr*>(n->item.get());
            if (obj_class(item->id) == 8) heap_array_push(&o->class8, addr_of(item));
        }
        set_link_pool(static_cast<mem::Pool*>(ring->item.get()));
        for (LinkRing* n = ring->next.get(); n != ring;) {
            LinkRing* next = n->next.get();
            link_free(n);
            n = next;
        }
        ring->prev = ring;
        ring->next = ring;
        mem::pool_free(link_pool(), ring);
    }
    o->def._04 = 0;
}

// @gow1 00197744 @gow2 0028e1a8
void c13_level_end(ObjClass*, void*, ObjHdr* o) { c13_obj_finish(reinterpret_cast<C13Obj*>(o)); }

// @gow1 00186f4c @gow2 0027c298
void c13_part_mask(C13Part* o, u32 bits) {
    const u64 f = u64(o->bits_c0);
    u32 v = (bits & 0x40000055) << 1;
    if ((f & 0x0200000000000000ull) == 0) {
        v = bits & 0x7fffff55;
        if (f & 0x2000000000000000ull) {
            o->mask = bits | ((bits & 0x40000055) << 1);
            return;
        }
    }
    o->mask = v;
}

// @gow1 001872fc @gow2 0027c2fc @gow1 001873e4 @gow2 0027c7f0
void c13_part_base(C13Part* o, const ObjDef* def, void* class8) {
    world_node_init_identity(o, def);
    o->bits_c0 = 0x800;
    o->bits_c8 = ~u64(0x800);
    o->class8 = class8;
    for (auto& c : o->color) c = 1.0f;
    ObjClass* m = obj_class_of(o);
    u32 cur = m->vt->slot_48(m);
    o->sounds = *reinterpret_cast<be<u32>*>(ptr<u8>(cur) + 0x4c);
    c13_part_mask(o, 1);
}

void c13_seed_take(be<f32>* out) {
    auto* g = reinterpret_cast<be<f32>*>(g_006d0a2c);
    const f32 v[4] = {f32(g[0]), f32(g[1]), f32(g[2]), f32(g[3])};
    f32 t[4] = {v[0], v[1], v[2], v[3]};
    for (f32& x : t) {
        s32 n = s32(x * 65536.0f + 0.5f) * 75;
        n %= 65537;
        x = f32(n) * (1.0f / 65536.0f);
    }
    g[3] = t[3];
    g[0] = t[0];
    g[1] = t[1];
    g[2] = t[2];
    out[0] = v[0];
    out[3] = v[3];
    out[1] = v[1];
    out[2] = v[2];
}

}
