#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/instance.h"
#include "gow1/orb/effect_handle.h"

extern "C" {
extern gowc::be<gowc::u32> g_005753e0;
extern gowc::bep<gowc::engine::SkipMap> g_00578694;
extern gowc::be<gowc::f32> g_00539590;
}

namespace gowc::engine {
void group_frame2(u8* g);           // 0x2e698
void group_join2(u8* a, u8* b);    // 0x2e0f0
}

namespace gowc::game {

namespace {
u32 word(u32 a, u32 off) { return *ptr<be<u32>>(a + off); }
f32 flt(u32 a, u32 off) { return *ptr<be<f32>>(a + off); }
}

// @gow2 0002eb74
void groups_update2() {
    const u32 list = g_005753e0;
    if (!list) return;
    const u32 head = list + 4;
    const u32 count = word(list, 0);
    *ptr<be<u32>>(list) = count + 1;
    for (u32 n = word(head, 0); n != head;) {
        const u32 next = word(n, 0);
        engine::group_frame2(ptr<u8>(n));
        n = next;
    }
    if (count % 15 != 0) return;
    const f32 limit = g_00539590;
    for (u32 a = word(head, 0); a != head; a = word(a, 0)) {
        for (u32 b = word(head, 0); b != head && b != a; b = word(b, 0)) {
            const f32 dy = flt(a, 0xc) - flt(b, 0xc);
            const f32 dx = flt(a, 8) - flt(b, 8);
            const f32 dz = flt(a, 0x10) - flt(b, 0x10);
            if (dz * dz + (dx * dx + dy * dy) < limit) {
                engine::group_join2(ptr<u8>(a), ptr<u8>(b));
                engine::group_frame2(ptr<u8>(b));
                return;
            }
        }
    }
}

// @gow2 000c3590
void handles_update2() {
    engine::SkipNode* head = g_00578694->head.get();
    if (!head) return;
    for (engine::SkipNode* n = head->next[0].get(); n;) {
        auto* s = static_cast<orb::HandleSet*>(n->value.get());
        n = n->next[0].get();
        auto* h = reinterpret_cast<engine::ObjHdr*>(static_cast<u8*>(s->level.get()) + 4);
        engine::ObjClass* c = engine::obj_class_of(h);
        c->vt->slot_40(c, h);
        orb::handle_set_update(s);
        engine::ObjClass* w = engine::world_class();
        w->vt->slot_44(w);
    }
}

// @gow2 000b7730
void game_handles_frame2() {
    groups_update2();
    handles_update2();
}

}
