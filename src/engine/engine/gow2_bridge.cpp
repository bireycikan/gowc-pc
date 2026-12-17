#include "gowc/game.h"
#if GOWC_GAME == 2
#include <cstring>
#include "gow1/engine/level_set.h"
#include "gow1/mem/frame_arena.h"
#include "gow1/render/vif_packet.h"

extern "C" {
extern gowc::be<gowc::u32> g_00698644;
extern gowc::bep<gowc::engine::ObjClass> g_00563984;
extern gowc::bep<gowc::engine::ObjClass> g_006a0fc8;
extern gowc::u8 g_006d16c8[];
}

namespace gowc::engine {

// @gow2 00252170
void child_slot_assign(u32 cls) {
    g_00698648[cls] = u32(g_00698644);
    g_00698644 = u32(g_00698644) + 1;
}

void child_slots_reset() {
    for (int i = 0; i < 0x22; ++i) g_00698648[i] = 0xffffffffu;
}

void default_collision_level_set(ObjClass* l) { g_00563984 = l; }
void* default_collision_level() { return g_00563984.get(); }

void* c30_factory(u32 type) { return ptr<void>(u32(*reinterpret_cast<be<u32>*>(g_006d16c8 + type * 4 + 4))); }

void lights_default_level_set(ObjClass* l) { g_006a0fc8 = l; }
void* lights_default_level() { return g_006a0fc8.get(); }

u32 gs_template_build2(bool bare) {
    using render::vif::put32;
    alignas(16) static u8 scratch[0x1000];
    auto* a = static_cast<mem::Arena*>(mem::alloc(sizeof(mem::Arena)));
    a->vt = &mem::g_arena_vt;
    a->flags = 0;
    for (auto& m : a->marks) m = -1;
    a->_648 = 0;
    a->_650 = 0;
    a->hi = scratch + sizeof(scratch);
    a->base = scratch;
    a->lo_start = scratch;
    a->lo = scratch;
    render::vif::push_arena(a);
    render::vif::align16();
    if (!bare) {
        *g_0069e1d0.get() = 0u;
        put32(0x30000000);
        for (int i = 0; i < 4; ++i) put32(0);
        put32(0x01000101);
        g_0069e1d0 = g_0069e1d0.get() + 1;
    } else {
        *g_0069e1d0.get() = 0x01000101u;
        g_0069e1d0 = g_0069e1d0.get() + 1;
    }
    render::vif::begin_unpack(0, 0x6c000000, 0);
    auto* tag = g_0069e1d0.get();
    g_0069e1e4 = 0x10;
    g_0069e1e0 = tag;
    tag[3] = 0u;
    tag[1] = 0x10000000u;
    tag[2] = 0xeu;
    tag[0] = 0x8000u;
    auto* p = reinterpret_cast<be<u64>*>(tag) + 1;
    const u64 k_pairs[] = {0x1234, 0x18, 0x4567, 0x40, 0x3f80000080808080ull, 1, 0x8000008080ull,
                           0x3b, bare ? 0x50000ull : 0x5360bull, 0x47, 0, 0x42, 0, 0x4e};
    for (u64 v : k_pairs) *++p = v;
    if (!bare) {
        static const u64 k_rest[] = {0, 6, 0, 8, 0, 0x14, 0, 0x34, 0, 0x36};
        for (u64 v : k_rest) *++p = v;
    }
    g_0069e1d0 = reinterpret_cast<be<u32>*>(p + 1);
    render::vif::end_gif();
    render::vif::end_unpack();
    render::vif::align16();
    const u32 n = addr_of(g_0069e1d0.get()) - addr_of(g_0069e1d8.get());
    void* t = mem::alloc(n + 4);
    std::memcpy(t, g_0069e1d8.get(), n & ~0xfu);
    render::vif::pop_arena();
    return addr_of(t);
}

}
#endif
