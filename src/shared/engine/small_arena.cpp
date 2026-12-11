#include "gow1/render/vif_packet.h"

namespace gowc::engine {

// @gow1 00397184 @gow2 0042bae4
void small_arena_end() {
    render::vif::align16();
    be<u32>* p = g_0069e1d0.get();
    p[1] = 0u;
    p[0] = 0x60000000u;
    g_0069e1d0 = p + 2;
}

}
