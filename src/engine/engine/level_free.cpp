#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

void level_free_common(ObjClass* c, ObjHdr* o, LevelLinkRing* head, s32 slot, LevelObjDef* def) {
    ObjClass* lc = sub_of_hdr(o);
    lc->vt->shutdown(lc);
    for (LevelLinkRing* n = head->next; n != head;) {
        ObjClass* child = n->object.get();
        n = n->next;
        if (!child) continue;
        ObjHdr* h = &child->hdr;
        ObjClass* m = obj_class_of(h);
        m->vt->destroy(m, h);
    }
    for (LevelLinkRing* n = head->next; n != head;) {
        LevelLinkRing* next = n->next;
        mem::pool_free(mem::g_heaps.pool_12.get(), n);
        n = next;
    }
    head->prev = head;
    head->next = head;
    auto* ws = ptr<ObjClass>(static_cast<LevelClass*>(c)->world);
    if (hdr_of_sub(ptr<ObjClass>(ws->vt->slot_48(ws))) == o) ws->vt->slot_44(ws);
    auto* w = ptr<ClassSet>(static_cast<LevelClass*>(c)->world);
    w->banks.get()[u32(w->bank)].items.get()[u32(slot)] = nullptr;
    w->free_used = u32(w->free_used) - 1;
    w->free_slots.get()[u32(w->free_used)] = u32(slot);
    def->level = nullptr;
}

}
