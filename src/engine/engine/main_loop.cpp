#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::render {
void render_shutdown();   // 0x14f43c
}

namespace gowc::engine {

// @gow1 001bd760 @gow2 002b2274
void classes_update() {
    auto* reg = static_cast<ClassRegistry*>(g_006cffd0[0].get());
    if (u32(reg->pause_requested))
        reg->vt->pause_all(reg);
    else if (u32(reg->resume_requested))
        reg->vt->resume_all(reg);
    ObjClass* c = g_006cffd0[5].get();
    c->vt->update_all(c);
}

// @gow1 001bdf54 @gow2 002b2a64
void main_shutdown() { render::render_shutdown(); }

}
