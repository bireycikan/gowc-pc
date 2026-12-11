#include "gow1/engine/object.h"
#include "gow1/engine/material_pages.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/level_set.h"

extern "C" gowc::u8 g_006a2114[0x384];

namespace gowc::engine {

// @gow1 0034d878 @gow1 0034d87c @gow1 001b2a18 @gow2 002a6764 @gow2 002a6768 @gow1 001b2a1c @gow1 001aef48 @gow1 001aef4c @gow2 002a3700 @gow2 002a3704 @gow1 0039e430
// @gow1 0039e424 @gow1 0039e318 @gow1 0038b270 @gow1 00385ab4 @gow1 003834d4 @gow2 0041b23c @gow1 0037f318 @gow2 004109f4 @gow1 0034ecf0 @gow2 0039c570
// @gow1 001bd2c0 @gow2 002b1dc8
void engine_empty_slot() {}

// @gow1 0038ba08
void material_pages_layout_slot(ObjClass* set) { material_pages_layout(set); }

// @gow1 0015d63c @gow2 00252294
ObjHdr* instance_make_named(const char* name) {
    ObjClass* c = g_006cffd0[1].get();
    auto* def = static_cast<const ObjDef*>(find_named(name));
    ObjHdr* in = c->vt->create(c, def);
    c->vt->activate(c, in);
    return in;
}

// @gow1 00199554
void c13_set_pause_all(ObjClass* c) {
    LevelSet* w = lset(c);
    ObjClass* l = sub_at(w, w->base_slot);
    l->vt->pause_all(l);
    g_006a2114[0] = 1;
}

// @gow1 001995ec
void c13_set_resume_all(ObjClass* c) {
    LevelSet* w = lset(c);
    ObjClass* l = sub_at(w, w->base_slot);
    l->vt->resume_all(l);
    g_006a2114[0] = 0;
}

// @gow1 000b99a4
u32 find_named_in_levels(const char* name) {
    u32 v = addr_of(find_named(name));
    auto cur = [] {
        LevelSet* w = lset(world_class());
        return reinterpret_cast<LevelClass*>(sub_at(w, w->base_slot));
    };
    ObjClass* l = level_class_first(cur());
    while (v == 0 && l != nullptr) {
        v = frame_find(ptr<void>(u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(l) + 0x4c))),
                       name);
        l = level_class_next(cur());
    }
    return v;
}

}

