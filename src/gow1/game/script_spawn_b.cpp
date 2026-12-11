#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/script_entities.h"

namespace gowc::game {

using engine::Instance;
using engine::ObjClass;
using engine::ObjHdr;

namespace {
ObjClass* obj_class_at(u32 i) { return g_006cffd0[i].get(); }
ObjClass* class_of(ObjHdr* o) { return engine::obj_class_of(o); }
}

// @gow1 0002735c
Instance* script_spawn_placed(Instance* near, const engine::Mat4* xform, u32 hash, s32 no_level) {
    ScriptEntityLists& l = g_script_entity_lists;
    ObjClass* level = nullptr;
    if (near) {
        ObjClass* c1 = obj_class_at(engine::kClassInstance);
        level = static_cast<ObjClass*>(c1->vt->slot_50(c1, near));
    }
    l._f8 = 1;
    const void* def;
    if (!no_level) {
        ObjClass* wl = reinterpret_cast<engine::NodeLevel*>(level)->parent.get();
        ObjClass* wc = class_of(&wl->hdr);
        wc->vt->slot_40(wc, &wl->hdr);
        def = engine::find_hashed(hash);
    } else {
        def = engine::find_hashed(hash);
    }
    Instance* in = nullptr;
    if (def) {
        if (!no_level) {
            ObjClass* lc = class_of(&level->hdr);
            lc->vt->slot_40(lc, &level->hdr);
            in = engine::instance_from_def(static_cast<const engine::ObjDef*>(def));
            ObjClass* c1 = obj_class_at(engine::kClassInstance);
            c1->vt->slot_44(c1);
        } else {
            in = engine::instance_from_def(static_cast<const engine::ObjDef*>(def));
        }
        if (in) {
            if (u16(in->state) & engine::kObjStateActive) {
                ObjClass* c = class_of(in);
                c->vt->deactivate(c, in);
            }
            in->local = *xform;
            const u64 stamp = u64(engine::g_xform_stamp) + 1;
            engine::g_xform_stamp = stamp;
            in->stamp = s16(in->joint) == engine::kJointNone ? stamp : 0;
            engine::instance_set_callback(in, script_instance_callback, 0);
            if (no_level) {
                ObjClass* c = class_of(in);
                c->vt->activate(c, in);
                l._f8 = 0;
                return in;
            }
            level->vt->activate(level, in);
        }
    }
    if (no_level) {
        l._f8 = 0;
        return in;
    }
    ObjClass* c27 = obj_class_at(27);
    c27->vt->slot_44(c27);
    l._f8 = 0;
    return in;
}

}
