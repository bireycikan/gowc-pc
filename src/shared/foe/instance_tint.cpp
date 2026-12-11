#include "gow1/foe/ai_brain.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"

namespace gowc::foe {

// @gow1 0005f854 @gow2 000621c0
void instance_tint_models(engine::Instance* in, engine::Vec4 tint) {
    for (void* link = in->children[engine::child_slot(15)].get(); link;
         link = engine::obj_from_link(link)->sibling.get()) {
        auto* color = reinterpret_cast<engine::Vec4*>(reinterpret_cast<u8*>(engine::obj_from_link(link)) + 0xb0);
        color->x = f32(tint.x);
        color->y = f32(tint.y);
        color->z = f32(tint.z);
    }
}

}
