#include <bit>

#include "gow1/mem/heap.h"
#include "gow1/render/gs_layout.h"
#include "gow1/render/gs_texture.h"

namespace gowc::render {

namespace {

struct Slot {
    be<s16> block;        // 0x00
    be<u16> index;        // 0x02
    bep<GsTexture> owner; // 0x04
    bep<u8> pool;         // 0x08
};
static_assert(sizeof(Slot) == 0xc);

GsTexture* tex(u32 a) { return ptr<GsTexture>(a); }
be<u32>& older(GsTexture* t) { return t->_48; }
be<u32>& newer(GsTexture* t) { return t->_4c; }
mem::Pool* slot_pool() { return ptr<mem::Pool>(u32(render::g_gs_vram.slot_pool)); }

u32 pages_of(const GsTexture* t) {
    return u32(reinterpret_cast<const GsBlockTable*>(render::g_gs_vram.tables)[u32(t->block_table)].count);
}

u32 slot_page(GsTexture* t) {
    const Slot* s = reinterpret_cast<const Slot*>(t->vram.get());
    if (s == nullptr || s->owner.get() != t) return 0x7ffffffu;
    return u32(s32(s16(s->block))) >> 5;
}

void map_set(u8* pool, u32 map, const u8* slot) {
    const u16 index = *reinterpret_cast<const be<u16>*>(slot + 2);
    auto& w = *reinterpret_cast<be<u32>*>(pool + map + ((index >> 3) & 0x1ffc));
    w = u32(w) | (1u << (index & 0x1f));
}


be<u32>& slot_word(u8* pool, u32 map, const u8* slot) {
    const u16 index = *reinterpret_cast<const be<u16>*>(slot + 2);
    return *reinterpret_cast<be<u32>*>(pool + map + ((index >> 3) & 0x1ffc));
}
u32 slot_bit(const u8* slot) { return 1u << (*reinterpret_cast<const be<u16>*>(slot + 2) & 0x1f); }
void slot_clear(u8* pool, u32 map, const u8* slot) { slot_word(pool, map, slot) = u32(slot_word(pool, map, slot)) & ~slot_bit(slot); }
void slot_set(u8* pool, u32 map, const u8* slot) { slot_word(pool, map, slot) = u32(slot_word(pool, map, slot)) | slot_bit(slot); }
u8* slot_pool(const GsTexture* t) { return ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(t->vram.get() + 8))); }
bool owns_slot(const GsTexture* t) {
    return t->vram && u32(*reinterpret_cast<const be<u32>*>(t->vram.get() + 4)) == addr_of(t);
}
be<u32>* pool_map(u8* pool, u32 map) { return reinterpret_cast<be<u32>*>(pool + map); }
be<u32>& pool_u32(u8* pool, u32 off) { return *reinterpret_cast<be<u32>*>(pool + off); }
Slot* pool_slots(u8* pool) { return ptr<Slot>(u32(pool_u32(pool, 0x88))); }
void map_clear(u8* pool, u32 map) {
    for (u32 i = 0; i < 8; ++i) pool_map(pool, map)[i] = 0u;
}
void map_copy(u8* pool, u32 to, u32 from) {
    for (u32 i = 0; i < 8; ++i) pool_map(pool, to)[i] = u32(pool_map(pool, from)[i]);
}
void map_set(u8* pool, u32 map, u32 index) {
    be<u32>& w = pool_map(pool, map)[(index >> 5) & 0x7ffffff];
    w = u32(w) | (1u << (index & 0x1f));
}
s32 lowest_bit(u32 low) {
    if (s32(low) < 0) return 0x1f;
    return 0x1f - std::countl_zero(low);
}
s32 map_first(u8* pool, u32 map, bool take) {
    for (u32 k = 0; k < 8; ++k) {
        be<u32>& w = pool_map(pool, map)[k];
        const u32 v = w;
        if (v == 0) continue;
        const u32 low = v & (0u - v);
        if (take) w = v ^ low;
        return s32(k * 32) + lowest_bit(low);
    }
    return -1;
}
}

// @gow1 00184100 @gow2 00279894
void vram_ring_remove(GsTexture* t, void*) {
    GsTexture* o = tex(older(t));
    GsTexture* n = tex(newer(t));
    newer(o) = addr_of(n);
    older(n) = addr_of(o);
    newer(t) = 0u;
    older(t) = 0u;
    if (t == o) {
        render::g_gs_vram.ring_oldest = 0u;
        render::g_gs_vram.ring_newest = 0u;
        return;
    }
    if (t == tex(render::g_gs_vram.ring_newest)) render::g_gs_vram.ring_newest = addr_of(n);
    if (t == tex(render::g_gs_vram.ring_oldest)) render::g_gs_vram.ring_oldest = addr_of(o);
}

// @gow1 00185ed0 @gow2 0027ba54
void vram_slot_free(u8* slot) {
    auto* s = reinterpret_cast<Slot*>(slot);
    if (u8* pool = s->pool.get()) {
        vram_pool_release(pool, slot);
        return;
    }
    GsTexture* t = s->owner.get();
    if (!(t->flags & kGsTexAlpha))
        vram_ring_remove(t, slot);
    else
        vram_release(s16(s->block), s16(u16(t->w)), s16(u16(t->h)), u16(t->upload_psm));
    mem::pool_free(slot_pool(), slot);
}

// @gow1 001e0f64 @gow2 002d9dc8
void vram_pool_release(u8* pool, u8* slot) {
    *reinterpret_cast<be<u32>*>(slot + 4) = 0;
    map_set(pool, 0x00, slot);
    map_set(pool, 0x60, slot);
    map_set(pool, 0x40, slot);
}


// @gow1 001e0e20 @gow2 002d9c84
void vram_pool_clear_60_40(u8* pool, const u8* slot) {
    slot_clear(pool, 0x60, slot);
    slot_clear(pool, 0x40, slot);
}
// @gow1 001e0e70 @gow2 002d9cd4
void vram_pool_clear_20_40(u8* pool, const u8* slot) {
    slot_clear(pool, 0x20, slot);
    slot_clear(pool, 0x40, slot);
}
// @gow1 001e0ec0 @gow2 002d9d24
void vram_pool_copy_60_to_20(u8* pool) {
    for (u32 i = 0; i < 8; ++i) reinterpret_cast<be<u32>*>(pool + 0x20)[i] = u32(reinterpret_cast<be<u32>*>(pool + 0x60)[i]);
}
// @gow1 001e0ee8 @gow2 002d9d4c
void vram_pool_set_40_60(u8* pool, const u8* slot) {
    slot_set(pool, 0x40, slot);
    slot_set(pool, 0x60, slot);
}
// @gow1 001e0f38 @gow2 002d9d9c
void vram_pool_set_60(u8* pool, const u8* slot) { slot_set(pool, 0x60, slot); }

// @gow1 001df95c @gow2 002d86e0
void gs_texture_lock_42(GsTexture* t) {
    t->_42 = u16(u32(t->_42) + 1);
    if (u8* pool = slot_pool(t)) vram_pool_clear_60_40(pool, t->vram.get());
}
// @gow1 001dfc58 @gow2 002d88b8
void gs_texture_lock_40(GsTexture* t) {
    t->_40 = u16(u32(t->_40) + 1);
    if (!owns_slot(t)) return;
    if (u8* pool = slot_pool(t)) vram_pool_clear_20_40(pool, t->vram.get());
}
// @gow1 001dfba4 @gow2 002d8804
void gs_texture_unlock(GsTexture* t) {
    if (*reinterpret_cast<const be<u32>*>(&t->_40) == 0u) return;
    const u16 n40 = u16(u32(t->_40) - 1);
    t->_40 = n40;
    if (t->_42 != 0) t->_42 = u16(u32(t->_42) - 1);
    if (!owns_slot(t)) return;
    u8* pool = slot_pool(t);
    if (!pool) return;
    if (n40 == 0) vram_pool_set_40_60(pool, t->vram.get());
    else if (t->_42 == 0) vram_pool_set_60(pool, t->vram.get());
}

// @gow1 001e1398 @gow2 002da1f0
void vram_pool_reset(u8* pool) {
    map_clear(pool, 0x00);
    map_clear(pool, 0x60);
    map_clear(pool, 0x20);
    for (u32 i = 0; u32(pool_u32(pool, 0x80)) > i; ++i) {
        map_set(pool, 0x00, i);
        pool_slots(pool)[i].owner = nullptr;
    }
    map_copy(pool, 0x20, 0x00);
    map_copy(pool, 0x60, 0x00);
    map_copy(pool, 0x40, 0x00);
}

// @gow1 001e1508 @gow2 002da360
u8* vram_pool_take(u8* pool, GsTexture* t) {
    s32 index = map_first(pool, 0x00, true);
    if (index < 0) index = map_first(pool, 0x20, true);
    if (index < 0) index = map_first(pool, 0x40, true);
    if (index < 0) index = map_first(pool, 0x60, false);
    if (index < 0) return nullptr;
    Slot* s = &pool_slots(pool)[index];
    if (GsTexture* old = s->owner.get()) {
        old->vram = nullptr;
        old->flags = old->flags & ~kGsTexInVram;
    }
    s->owner = t;
    auto* slot = reinterpret_cast<u8*>(s);
    vram_pool_clear_20_40(s->pool.get(), slot);
    vram_pool_clear_60_40(s->pool.get(), slot);
    return slot;
}

// @gow1 00184178 @gow2 0027990c
u32 vram_ring_insert(GsTexture* t) {
    if (u32(render::g_gs_vram.ring_oldest) == 0) {
        render::g_gs_vram.ring_newest = addr_of(t);
        render::g_gs_vram.ring_oldest = addr_of(t);
        newer(t) = addr_of(t);
        older(t) = addr_of(t);
        return u32(render::g_gs_vram.ring_start) << 5;
    }
    GsTexture* head = tex(render::g_gs_vram.ring_newest);
    u32 start = slot_page(head) + pages_of(head);
    const u32 size = pages_of(t);
    u32 end = start + size;
    if (end < 0x200) {
        GsTexture* o = tex(older(head));
        older(t) = addr_of(o);
        newer(t) = addr_of(head);
        newer(o) = addr_of(t);
        older(head) = addr_of(t);
    } else {
        GsTexture* tail = tex(render::g_gs_vram.ring_oldest);
        older(t) = addr_of(tail);
        GsTexture* n = tex(newer(tail));
        newer(t) = addr_of(n);
        older(n) = addr_of(t);
        newer(tail) = addr_of(t);
        start = render::g_gs_vram.ring_start;
        end = size + start;
        render::g_gs_vram.ring_oldest = addr_of(t);
    }
    render::g_gs_vram.ring_newest = addr_of(t);
    for (GsTexture* it = tex(older(t)); it != tex(render::g_gs_vram.ring_oldest);) {
        Slot* s = reinterpret_cast<Slot*>(it->vram.get());
        GsTexture* next = tex(older(it));
        if (s == nullptr || s->owner.get() != it) {
            if (end < 0x8000000u) break;
        } else if (end <= u32(s32(s16(s->block))) >> 5) {
            break;
        }
        GsTexture* n = tex(newer(it));
        newer(next) = addr_of(n);
        newer(it) = 0u;
        older(n) = addr_of(next);
        older(it) = 0u;
        mem::pool_free(slot_pool(), it->vram.get());
        it->vram = nullptr;
        it->flags = u8(it->flags & ~kGsTexInVram);
        it = next;
    }
    return start << 5;
}

// @gow1 00184900 @gow2 00279f7c
u8* vram_slot_take(GsTexture* t) {
    const u32 pool = render::g_gs_vram.table_pools[u32(t->block_table)];
    if (pool != 0) {
        if (u8* s = vram_pool_take(ptr<u8>(pool), t)) return s;
    }
    auto* s = static_cast<Slot*>(mem::pool_alloc(slot_pool()));
    s->pool = nullptr;
    const u32 block = vram_ring_insert(t);
    s->owner = t;
    s->block = s16(block);
    return reinterpret_cast<u8*>(s);
}

}
