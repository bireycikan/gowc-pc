#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/game/actor.h"

namespace gowc::game {
void live9_state_fill2(u8* out, u8* o);   // 0x98584
u8* visited_record_of2(u32 level);        // 0xf4648

namespace {
u32 word(const void* p, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(p) + off); }
}

// @gow2 000f65fc
s32 saved_live9_store_b177(engine::Instance* in, const u8* st) {
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, reinterpret_cast<engine::ObjHdr*>(in)));
    u8* r = visited_record_of2(word(lvl, 0x88));
    if (!r) return 0;
    u8* head = r + 0x68;
    const u16 id = *reinterpret_cast<const be<u16>*>(ptr<u8>(word(in, 0x1c)) + 0x20);
    for (u32 n = word(head, 0); n != addr_of(head); n = word(ptr<u8>(n), 0)) {
        u8* o = n ? ptr<u8>(n - 4) : nullptr;
        if (u16(*reinterpret_cast<be<u16>*>(o + 0x14)) != id) continue;
        *reinterpret_cast<be<u32>*>(o + 0xc) = 0u;
        for (u32 i = 0; i < 0x14; ++i) o[0x16 + i] = st[i];
        *reinterpret_cast<be<u32>*>(o + 0x10) = 1u;
        return 1;
    }
    return 0;
}

// @gow2 00098804
void reactive_done_b177(u8* o) {
    u8 st[0x28];
    engine::actor_set_164(ptr<engine::Actor>(word(o, 4)), 0.0f);
    live9_state_fill2(st, o);
    saved_live9_store_b177(ptr<engine::Instance>(word(ptr<u8>(word(o, 4)), 4)), st);
}

}
