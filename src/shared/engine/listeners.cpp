#include <cstdio>
#include <cstdlib>
#include "gowc/types.h"
#include "gowc/game.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/system21.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/hfsm.h"
#include "gow1/game/statics.h"

namespace gowc::engine {

static constexpr u32 kListenerClass = GOWC_PICK(23, 20);

// @gow1 00141a90 @gow2 00234944
void system21_deliver(System21* s) {
    ObjClass* wc = world_class();
    u32 cur = wc->vt->slot_48(wc);
    if (u16(s->queued)) {
        bool entered = false;
        for (s32 i = 0; i < s32(u16(s->queued)); ++i) {
            Queued21& q = s->queue[i];
            Instance* in = q.target.get();
            if (!in) continue;
            const u32 slot = child_slot(kListenerClass);
            if ((u16(in->state) & 4) && in->children[slot]) {
                ObjClass* c1 = g_006cffd0[1].get();
                const u32 parent = *reinterpret_cast<be<u32>*>(static_cast<u8*>(c1->vt->slot_50(c1, in)) + 0x88);
                if (parent != cur) {
                    if (entered) wc->vt->slot_44(wc);
                    entered = true;
                    ObjHdr* ph = &ptr<ObjClass>(parent)->hdr;
                    ObjClass* pm = obj_class_of(ph);
                    pm->vt->slot_40(pm, ph);
                }
                cur = parent;
                for (auto* l = static_cast<bep<u8>*>(in->children[child_slot(kListenerClass)].get()); l;) {
                    u8* node = reinterpret_cast<u8*>(l) != reinterpret_cast<u8*>(0x14) ? reinterpret_cast<u8*>(l) - 0x18 : nullptr;
                    l = reinterpret_cast<bep<u8>*>(l->get());
                    vcall<void>(node, 2, q.msg);
                }
            }
            instance_notify(in, addr_of(q.msg));
        }
        if (entered) wc->vt->slot_44(wc);
    }
    s->queued = 0;
}

// @gow1 0013bb50 @gow2 0022e000
void level_listeners_call(ObjClass* lvl, void* msg) {
    auto* l = lvl->active.get();
    if (!l || addr_of(l) == 8) return;
    auto& current = game::current_hfsm_word();
    const u32 saved = current;
    for (u8* node = reinterpret_cast<u8*>(l) - 0xc; node;) {
        ObjLink* next = l->next.get();
        current = addr_of(node);
        vcall<void>(node, 2, msg);
        current = saved;
        l = next;
        if (!l || addr_of(l) == 8 || addr_of(l) == 0xc) break;
        node = reinterpret_cast<u8*>(l) - 0xc;
    }
}

// @gow1 0013c2c4 @gow2 0022ee6c
void levels_listeners_call(ObjClass* c, void* msg) {
    ObjClass* wc = world_class();
    const u32 cur = wc->vt->slot_48(wc);
    for (ObjLink* l = c->active.get(); l; l = l->next.get()) {
        auto* lvl = addr_of(l) != 8 ? reinterpret_cast<ObjClass*>(reinterpret_cast<u8*>(l) - 0xc) : nullptr;
        auto* words = reinterpret_cast<be<u32>*>(lvl);
        if (!u32(words[0x2c / 4])) continue;
        const u32 parent = words[0x44 / 4];
        if (cur == parent) {
            level_listeners_call(lvl, msg);
        } else {
            ObjHdr* ph = &ptr<ObjClass>(parent)->hdr;
            ObjClass* pm = obj_class_of(ph);
            pm->vt->slot_40(pm, ph);
            level_listeners_call(lvl, msg);
            wc->vt->slot_44(wc);
        }
    }
}

// @gow1 0013c408 @gow2 0022efb0
void set_listeners_call(LevelSet* set, void* msg) {
    ObjHdr* h = set->banks[u32(set->bank)].items[u32(set->base_slot)].get();
    levels_listeners_call(h ? reinterpret_cast<ObjClass*>(reinterpret_cast<u8*>(h) - 4) : nullptr, msg);
}

}
