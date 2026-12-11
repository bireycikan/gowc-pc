#include "gow1/engine/light.h"

extern "C" {
extern gowc::bep<gowc::engine::ObjClass> g_006a0fc8;
}

namespace gowc::engine {

// @gow1 00187fc0 @gow2 0027d2c4
void light_set_near(Light* l, f32 v) {
    if (f32(l->_c4[0]) == v) return;
    l->_c4[0] = v;
    static_cast<LightsLevel*>(g_006a0fc8.get())->dirty = 1;
}

// @gow1 00187fe4 @gow2 0027d2e8
void light_set_range(Light* l, f32 v) {
    if (f32(l->_c4[2]) == v) return;
    l->_c4[2] = v;
    static_cast<LightsLevel*>(g_006a0fc8.get())->dirty = 1;
}

}
