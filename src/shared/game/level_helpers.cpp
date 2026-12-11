#include "gow1/game/level_system.h"
#include "gow1/engine/object.h"

extern "C" {
extern gowc::u8 g_00539bec[0x4c];
}

namespace gowc::game {

// @gow1 00037348 @gow2 00040ffc
void level_activate(engine::ObjClass* level) {
    engine::ObjHdr* h = level ? &level->hdr : nullptr;
    if ((u16(level->hdr.state) & engine::kObjStateActive) == 0) {
        engine::ObjClass* m = engine::obj_class_of(h);
        m->vt->activate(m, h);
    }
}

// @gow1 00035384 @gow2 0003e138
void level_deactivate(engine::ObjClass* level) {
    engine::ObjHdr* h = level ? &level->hdr : nullptr;
    if (u16(level->hdr.state) & engine::kObjStateActive) {
        engine::ObjClass* m = engine::obj_class_of(h);
        m->vt->deactivate(m, h);
    }
}

// @gow1 001bd83c @gow2 002b2350
void level_materials_ready() {
    ::g_006cffd0[8]->vt->slot_3c(::g_006cffd0[8]);
    ::g_006cffd0[12]->vt->slot_3c(::g_006cffd0[12]);
}

// @gow1 00037788 @gow2 000415d8
void level_unload(engine::ObjClass* level) {
    engine::ObjHdr* h = &level->hdr;
    h->state = (u16(h->state) | engine::kObjStateKill | engine::kObjStateDestroy) & ~0x30u;
    if (u16(h->state) & engine::kObjStateActive) return;
    {
        engine::ObjClass* e = engine::obj_class_of(&level->hdr);
        e->vt->slot_40(e, &level->hdr);
    }
    engine::ObjHdr* o = level ? h : nullptr;
    engine::ObjClass* m = engine::obj_class_of(o);
    m->vt->destroy(m, o);
}

// @gow1 000399ac @gow2 000442e4
void rage_counters_clear() {
    for (int i = 0; i < 3; ++i) reinterpret_cast<be<u32>*>(g_00539bec)[i] = 0u;
}

}
