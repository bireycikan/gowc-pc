#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/engine/level_set.h"
#include "gow1/render/video.h"
#include "gow1/render/vif_packet.h"

namespace gowc::engine {

void levels_update_all(ObjClass* c, u32 has_off, u32 parent_off) {
    bool entered = false;
    ObjClass* wc = world_class();
    u32 cur = wc->vt->slot_48(wc);
    for (ObjLink* l = c->active; l;) {
        ObjHdr* h = obj_from_active_link(l);
        l = l->next;
        const u16 st = h->state;
        if (st & kObjStatePaused) continue;
        if (st & (kObjStateKill | kObjStateDestroy)) {
            c->vt->deactivate(c, h);
            continue;
        }
        ObjClass* lvl = sub_of_hdr(h);
        if (*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(lvl) + has_off) == 0u) continue;
        const u32 parent = *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(lvl) + parent_off);
        if (cur != parent) {
            if (entered) wc->vt->slot_44(wc);
            entered = true;
            ObjHdr* ph = &ptr<ObjClass>(parent)->hdr;
            ObjClass* pm = obj_class_of(ph);
            pm->vt->slot_40(pm, ph);
        }
        cur = parent;
        ObjClass* m = obj_class_of(h);
        if (m->vt->slot_48(m) == addr_of(lvl)) {
            lvl->vt->update_all(lvl);
        } else {
            m->vt->slot_40(m, h);
            lvl->vt->update_all(lvl);
            ObjClass* m2 = obj_class_of(&lvl->hdr);
            m2->vt->slot_44(m2);
        }
    }
    if (entered) wc->vt->slot_44(wc);
}
// @gow1 00392018 @gow2 0042a124
void level_update_all(ObjClass* c) { levels_update_all(c, 0x28, 0x40); }

// @gow1 00386bf0 @gow1 00384300 @gow2 0041c178 @gow2 0041f460
void instance_level_update_all(ObjClass* c) { levels_update_all(c, 0x70, 0x88); }
// @gow1 00351ef8 @gow2 0039ea30
void level_base_update_all(ObjClass* c) { levels_update_all(c, 0x2c, 0x44); }
// @gow1 0039f9a8 @gow2 0042f3f0
void c30_level_update_all(ObjClass* c) { levels_update_all(c, 0x60, 0x78); }
// @gow1 0015d0bc @gow2 00251474
void c4_levels_update_all(ObjClass* c) {
    render::vif::push_arena(render::g_video.small_arena.get());   // 0x6d0a08
    levels_update_all(c, 0x70, 0x88);
    render::vif::align16();
    render::vif::pop_arena();
}

}
