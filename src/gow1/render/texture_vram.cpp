#include "gow1/engine/level_set.h"
#include "gow1/mem/heap.h"
#include "gow1/render/gs_layout.h"
#include "gow1/render/gs_texture.h"
#include "gow1/render/video.h"

extern "C" {
}

namespace gowc::engine {
void texture_server_release_all(ObjClass* srv, s32 force, s32 all);   // 0x18462c
}

namespace gowc::render {

namespace {

GsBlockTable* tables() { return reinterpret_cast<GsBlockTable*>(render::g_gs_vram.tables); }
be<u32>* map0() { return reinterpret_cast<be<u32>*>(render::g_gs_vram.maps); }

engine::ObjClass* base_level(engine::LevelSet* set) {
    engine::ObjHdr* h = set->banks.get()[u32(set->bank)].items.get()[u32(set->base_slot)];
    return h ? engine::sub_of_hdr(h) : nullptr;
}

}

// @gow1 001846e8
void texture_level_release_all(engine::ObjClass* level, s32 force, s32 all) {
    for (engine::ObjLink* n = level->active.get(); n; n = n->next.get()) {
        engine::ObjHdr* h = engine::obj_from_active_link(n);
        engine::texture_server_release_all(h ? engine::sub_of_hdr(h) : nullptr, force, all);
    }
}

// @gow1 00184760
void texture_vram_drop(engine::LevelSet* set) {
    texture_level_release_all(base_level(set), 1, 0);
    render::g_gs_vram.ring_start = 0;
    render::g_gs_vram.ring_oldest = 0;
    render::g_gs_vram.ring_newest = 0;
    for (s32 i = 0; i < s32(render::g_gs_vram.table_count); ++i) {
        if (u8* pool = ptr<u8>(render::g_gs_vram.table_pools[i])) {
            vram_pool_destruct(pool);
            mem::pool_free(ptr<mem::Pool>(render::g_gs_vram.pool_pool), pool);
            render::g_gs_vram.table_pools[i] = 0u;
        }
        render::g_gs_vram.table_users[i] = 0u;
    }
}

// @gow1 00185d64
u8* vram_slot_place(GsTexture* t, be<s32>* end) {
    auto* slot = static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(render::g_gs_vram.slot_pool)));
    *reinterpret_cast<be<u32>*>(slot + 8) = 0u;
    const s32 block = vram_place(s16(u16(t->w)), s16(u16(t->frame_h)), u16(t->upload_psm), end);
    *reinterpret_cast<be<u32>*>(slot + 4) = addr_of(t);
    *reinterpret_cast<be<u16>*>(slot) = u16(block);
    return slot;
}

// @gow1 00186158
void texture_server_revram(engine::ObjClass* srv, u8 mask, s32 reclaim) {
    for (engine::ObjLink* n = srv->active.get(); n; n = n->next.get()) {
        auto* t = reinterpret_cast<GsTexture*>(engine::obj_from_active_link(n));
        if ((mask & 3 & t->_31) == 0) continue;
        if (t->flags & kGsTexAlpha) {
            if (!t->vram) {
                be<s32> end;
                t->vram = vram_slot_place(t, &end);
                if (t->flags & kGsTexHeapTop) {
                    if (s32(render::g_video.offsets[3]) << 5 < s32(end)) {
                        gs_texture_release(t, 1, 1);
                        gs_texture_unmake_psmt8h(t);
                        render::g_gs_vram.table_users[u16(t->block_table)] = u32(render::g_gs_vram.table_users[u16(t->block_table)]) + 1;
                        continue;
                    }
                    gs_texture_upload_immediate(t);
                }
            } else if (reclaim) {
                vram_claim(u16(*reinterpret_cast<const be<u16>*>(t->vram.get())), s16(u16(t->w)),
                           s16(u16(t->frame_h)), u16(t->upload_psm));
            }
            continue;
        }
        render::g_gs_vram.table_users[u16(t->block_table)] = u32(render::g_gs_vram.table_users[u16(t->block_table)]) + 1;
    }
}

// @gow1 001862e0
void texture_vram_rebuild(engine::LevelSet* set, u32 mask, s32 reclaim) {
    engine::ObjClass* level = base_level(set);
    for (engine::ObjLink* n = level->active.get(); n; n = n->next.get()) {
        engine::ObjHdr* h = engine::obj_from_active_link(n);
        texture_server_revram(h ? engine::sub_of_hdr(h) : nullptr, u8(mask), reclaim);
    }

    mem::heap_push(ptr<mem::Heap>(render::g_gs_vram.heap));
    const s32 count = render::g_gs_vram.table_count;
    u32 small = 0;
    u32 total = 0;
    u32 largest = 0x10000;
    for (s32 i = 0; i < count; ++i) {
        const s32 users = s32(render::g_gs_vram.table_users[i]);
        if (users <= 0) continue;
        const u32 size = u32(tables()[i].size);
        total += u32(users) * size;
        if (size <= 0x10000 && users > 2)
            small += u32(users) * size;
        else if (size > largest)
            largest = size;
    }

    u32 used = 0;
    for (u32 b = 0; b < 0x4000; ++b) used += (u32(map0()[b >> 5]) >> (b & 31)) & 1;
    const u32 free_bytes = (0x4000 - used) << 8;
    u32 reserve = largest << 1;
    if (reserve > free_bytes >> 1) reserve = free_bytes >> 1;
    if (reserve > total - small) reserve = total - small;
    if (reserve <= 0x7fff) reserve = 0x8000;
    u32 budget = small;
    if (reserve + small > free_bytes) budget = free_bytes - reserve;

    for (s32 i = count - 1; i >= 0; --i) {
        const GsBlockTable& tb = tables()[i];
        const u32 size = u32(tb.size);
        const u32 users = render::g_gs_vram.table_users[i];
        if (size > 0x10000 || s32(users) <= 2) {
            render::g_gs_vram.table_pools[i] = 0u;
            continue;
        }
        f32 share = 0.0f;
        if (small != 0) share = f32(size * users) / f32(small);
        u32 slots = u32(s64(share * f32(budget + 0x3f))) / size;
        if (slots == 0) slots = 1;
        auto* pool = static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(render::g_gs_vram.pool_pool)));
        for (u32 m = 0; m < 4; ++m)
            for (u32 w = 0; w < 8; ++w) reinterpret_cast<be<u32>*>(pool + m * 0x20)[w] = 0u;
        *reinterpret_cast<be<u32>*>(pool + 0x80) = 0u;
        *reinterpret_cast<be<u32>*>(pool + 0x88) = 0u;
        if (slots > users) slots = users;
        vram_pool_construct(pool, slots, s16(s32(tb.w)), s16(s32(tb.h)), u16(u32(tb.psm)), u32(render::g_gs_vram.table_users[i]));
        render::g_gs_vram.table_pools[i] = addr_of(pool);
    }
    mem::heap_pop();

    render::g_gs_vram.ring_start = 0;
    for (s32 w = 0x1ff; w >= 0; --w) {
        if (u32(map0()[w]) != 0) {
            render::g_gs_vram.ring_start = u32(w + 1);
            break;
        }
    }
    render::g_gs_vram.ring_newest = 0;
    render::g_gs_vram.ring_oldest = 0;
}

}
