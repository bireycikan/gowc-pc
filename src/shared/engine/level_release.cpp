#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

// @gow1 00197540 @gow2 0028deb0
void c13_level_release_active(ObjClass* l) {
    for (ObjLink* n = l->active.get(); n;) {
        l->vt->can_deactivate(l, obj_from_active_link(n));
        n = n->next.get();
    }
}

// @gow1 00199684 @gow2 00290184
bool c13_level_can_deactivate(ObjClass* c, ObjHdr* o) {
    c13_level_release_active(o ? sub_of_hdr(o) : nullptr);
    return level_base_can_deactivate(c, o);
}


// @gow1 0013bf98 @gow2 0022e600
void hfsm_class_release_active(ObjClass* l) {
    for (ObjLink* n = l->active.get(); n;) {
        l->vt->can_deactivate(l, obj_from_active_link(n));
        n = n->next.get();
    }
}

// @gow1 0013cb78 @gow2 0022f408
bool hfsm_level_can_deactivate(ObjClass* c, ObjHdr* o) {
    hfsm_class_release_active(o ? sub_of_hdr(o) : nullptr);
    return level_base_can_deactivate(c, o);
}

}
