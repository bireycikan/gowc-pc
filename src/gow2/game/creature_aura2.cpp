#include "gow1/engine/object.h"
#include "gow1/engine/level_set.h"
#include "gow1/mem/heap.h"
#include "gow2/engine/dyna_desc.h"

extern "C" {
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00577658;
extern gowc::be<gowc::u32> g_00576730;
extern gowc::be<gowc::u32> g_00576658[4];
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::u8 g_0058b9a0[];
extern gowc::u8 g_0058b9d0[];
}

namespace gowc::game {
void aura_release2(u8* a);   // 0xd01a8
u8* wad_level_by_kind2(u32 kind, u8* dflt);   // 0x44960
void hand_construct2(u8* h, u8* aura, s32 which, u32 rec, engine::Vec4 colour);       // 0xd26ec
void chained_construct2(u8* e, u8* aura, s32 which, u32 rec, engine::Vec4 colour);    // 0xd79dc

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u32 rel(u32 at_) {
    const u32 v = w(p8(at_), 0);
    return v != 0 ? u32(v + at_) : 0u;
}
u8* gbl_table(u32 off) {
    const u32 field = u32(g_00576790) + off;
    const s32 v = s32(u32(w(p8(field), 0)));
    return v ? p8(u32(v >> 12) + field) : nullptr;
}
}

// @gow2 000d0264
void aura_clear_flags2(u8* a) {
    w(a, 0x14) = u32(w(a, 0x14)) & ~2u;
    for (u32 off = 4; off != 0xc; off += 4)
        if (const u32 e = w(a, off)) w(p8(e), 0x1c) = u32(w(p8(e), 0x1c)) & ~1u;
}

namespace {
u8* level_pool_alloc(u8* desc, u8* level) {
    mem::Pool* pool = engine::dyna_pool_find(desc, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? static_cast<u8*>(mem::pool_alloc(pool)) : nullptr;
}
void level_enter2(u8* lvl) {
    engine::ObjClass* c = engine::class_by_type(u16(at<be<u16>>(lvl, 6)));
    c->vt->slot_40(c, reinterpret_cast<engine::ObjHdr*>(lvl + 4));
}
}

// @gow2 000d0864
u8* hand_alloc2(u8* level) { return level_pool_alloc(g_0058b9a0, level); }

// @gow2 000d5124
u8* chained_alloc2(u8* level) { return level_pool_alloc(g_0058b9d0, level); }

// @gow2 000d2af4
u32 aura_effect_make2(u8* a, u32 which, u32 rec, engine::Vec4 colour) {
    const u32 kind = p8(rec)[0x14];
    if (kind != 0) {
        aura_clear_flags2(a);
        level_enter2(wad_level_by_kind2(kind, nullptr));
    } else {
        engine::ObjClass* ic = engine::class_by_type(1);
        auto* in = ptr<engine::ObjHdr>(u32(w(p8(u32(w(a, 0x10))), 4)));
        level_enter2(p8(u32(w(static_cast<u8*>(ic->vt->slot_50(ic, in)), 0x88))));
        level_enter2(static_cast<u8*>(ic->vt->slot_50(ic, in)));
    }
    u32 obj = 0;
    engine::ObjClass* wc = engine::world_class();
    switch (p8(rec)[0x20]) {
    case 0: {
        u8* e = hand_alloc2(ptr<u8>(wc->vt->slot_48(wc)));
        hand_construct2(e, a, s32(which), rec, colour);
        obj = addr_of(e);
        break;
    }
    case 1: {
        u8* e = chained_alloc2(ptr<u8>(wc->vt->slot_48(wc)));
        chained_construct2(e, a, s32(which), rec, colour);
        obj = addr_of(e);
        break;
    }
    default: break;
    }
    if (kind == 0) {
        engine::ObjClass* ic = engine::class_by_type(1);
        ic->vt->slot_44(ic);
    }
    wc->vt->slot_44(wc);
    return obj;
}

// @gow2 000d2df8
void aura_update2(u8* a) {
    f32 cx = 1.0f, cy = 1.0f, cz = 1.0f, cw = 1.0f;
    u32 ok = 1;
    if (u32(w(p8(u32(w(a, 0x10))), 0x16c)) & 0x200000) {
        const u32 rec = w(a, 0xc);
        if (rec != 0) {
            u32 kind = 0;
            if (const u32 r0 = rel(rec)) kind = p8(r0)[0x14];
            if (const u32 r1 = rel(rec + 4)) kind = p8(r1)[0x14];
            u32 sel = 4, key = 0;
            if (kind == 7) {
                sel = 3;
                key = g_005775b8[0x91];
            } else if (kind == 8) {
                sel = 2;
                key = g_005775b8[0x8e];
            } else if (kind == 2) {
                const u32 lv = w(p8(u32(g_00576730)), 4);
                u8* row = gbl_table(0xc0) + lv * 0x24;
                key = (row[0x20] & 2) ? (lv << 16) : 0u;
                key |= g_005775b8[0x89];
                sel = 0;
            }
            if (sel != 4) {
                u8* t = p8(u32(g_00576658[sel]));
                ok = (u32(w(t, 0x1c)) & 8) ? (key == u32(w(t, 0x18)) ? 1u : 0u) : 0u;
            }
        }
        if (u32(g_00577658) & 0x200) {
            u8* row = gbl_table(0xbc) + u32(g_005775b8[0x8a]) * 0x50 + 0x10;
            cx = f(row, 0);
            cw = f(row, 0xc);
            cz = f(row, 8);
            cy = f(row, 4);
        }
    }
    if (u32(w(a, 0x14)) & 1) return;
    if (ok == 0) return;
    aura_release2(a);
    const u32 rec = w(a, 0xc);
    if (rec == 0) return;
    w(a, 0x14) = u32(w(a, 0x14)) | 1u;
    const engine::Vec4 colour{cx, cy, cz, cw};
    for (u32 i = 0; i < 2; i++) {
        const u32 r = rel(rec + 4 * i);
        if (r == 0) continue;
        const u32 obj = aura_effect_make2(a, i, r, colour);
        w(a, 4 + 4 * i) = obj;
        if (!(u32(w(p8(obj), 0x1c)) & 2)) engine::vcall<void>(p8(obj), 7);
        if (u32(w(a, 0x14)) & 4) w(p8(obj), 0x1c) = u32(w(p8(obj), 0x1c)) | 4u;
    }
    w(a, 0x14) = u32(w(a, 0x14)) & ~4u;
}

// @gow2 000d3224
void aura_frame2(u8* a, f32 scale) {
    aura_update2(a);
    for (u32 off = 4; off != 0xc; off += 4)
        if (const u32 e = w(a, off)) engine::vcall<void>(p8(e), 2, scale, 0u);
}

}
