#include "gow1/game/camera_target.h"

extern "C" gowc::bep<void> g_0053a6b4;

namespace gowc::game {

// @gow1 0005d8f8
CamTarget* cam_target_find(u32 obj, s32 joint) {
    const u32 table = addr_of(g_0053a6b4.get());
    for (CamTarget& t : g_cam_targets.slots) {
        if (t.used == 0) continue;
        u32 o = 0;
        const u32 h = t.handle;
        const u32 e = table + 8 + (h & 0x1ff) * 12;
        if (u32(*ptr<be<u32>>(e)) == h) o = *ptr<be<u32>>(e + 4);
        if (o == obj && s32(t.joint) == joint) return &t;
    }
    return nullptr;
}

}
