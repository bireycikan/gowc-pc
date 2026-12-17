#pragma once

#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gowc/game.h"
#include "gowc/types.h"

namespace gowc::game {

struct TrailSeg {
    be<f32> len;          // 0x00
    bep<engine::Mat4> joint;      // 0x04
};
GOWC_SIZE(TrailSeg, 0x8);

struct GhostTrail {
    bep<engine::Instance> instance;   // 0x00
    be<s32> joint;            // 0x04
    be<f32> length;           // 0x08
    be<s32> seg_count;        // 0x0c
    bep<TrailSeg> segs;       // 0x10
    bep<be<f32>> rots;        // 0x14
    bep<be<f32>> points;      // 0x18
    be<s32> count;            // 0x1c
    be<u32> on;               // 0x20
};
GOWC_SIZE(GhostTrail, 0x24);

void trail_catmull(f32 out[4], f32 t, const be<f32>* a, const be<f32>* b, const be<f32>* c, const be<f32>* d);   // 0x6496c
void ghost_trail_dtor(GhostTrail* g);    // 0x64e60
void ghost_trail_reset(GhostTrail* g);   // 0x64ef8
f32 ghost_trail_measure(GhostTrail* g);  // 0x65114
void ghost_trail_run_state(GhostTrail* g);   // 0x66268
#if GOWC_GAME == 2
void ghost_trail_frame2(GhostTrail* g);   // 0x10dc1c
#endif

}
