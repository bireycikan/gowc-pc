#include "gow1/particle/particle_writer.h"

#include <cmath>
#include <cstring>

#include "gow1/engine/camera.h"
#include "gow1/mem/heap.h"
#include "gow1/render/view.h"

namespace gowc::particle {

using engine::C13Part;

// @gow1 00196968
bool part_update_world(C13Part* p, u64 stamp) {
    if (!engine::node_update_world(p, stamp)) return false;
    p->_11c = f32(p->world.m[12]);
    p->_120 = f32(p->world.m[13]);
    p->_124 = f32(p->world.m[14]);
    const u32 flags = u32(engine::c13_def(p)->flags);
    be<f32>* m = p->world.m;
    if (!(flags & 0x10)) {
        m[3] = 0.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[0] = 1.0f;
        m[4] = 0.0f;
        m[7] = 0.0f;
        m[5] = 1.0f;
        m[6] = 0.0f;
        m[8] = 0.0f;
        m[11] = 0.0f;
        m[10] = 1.0f;
        m[9] = 0.0f;
    }
    if (!(flags & 0x20)) {
        m[12] = 0.0f;
        m[14] = 0.0f;
        m[15] = 1.0f;
        m[13] = 0.0f;
    }
    return true;
}

}

#define GOW1_FN(name) fn_##name
extern "C" void GOW1_FN(00196968)(gowc::engine::C13Part* p) {
    gowc::particle::part_update_world(p, gowc::engine::g_xform_stamp);
}
