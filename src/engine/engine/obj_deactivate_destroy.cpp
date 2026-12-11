#include "gow1/engine/object.h"

namespace gowc::engine {

// @gow1 000d5590 @gow2 000df654
void obj_deactivate_destroy(bep<ObjHdr>* h) {
    ObjHdr* o = h->get();
    if (u16(o->state) & kObjStateActive) {
        ObjClass* c = obj_class_of(o);
        c->vt->deactivate(c, o);
    }
    o = h->get();
    ObjClass* c = obj_class_of(o);
    c->vt->destroy(c, o);
}

}
