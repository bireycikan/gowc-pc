#include <cmath>

#include "gow1/foe/enemy_ai.h"
#include "gowc/game.h"

namespace gowc::foe {

using engine::Vec4;

// @gow1 0004049c @gow2 0004a324
void enemy_ai_steer(EnemyAi* a, Vec4 move, Vec4 look, Vec4 face) {
    auto* p = engine::vcall<be<f32>*>(a->creature.get(), GOWC_PICK(10, 12));
    f32 fx = face.x, fz = face.z, fy = 0.0f;
    const f32 len = std::sqrt(std::fmaf(fz, fz, std::fmaf(fx, fx, 0.0f)));
    if (len != 0.0f) {
        const f32 r = 1.0f / len;
        fz = r * fz;
        fx = fx * r;
        fy = r * 0.0f;
    }
    p[8] = fx;
    p[9] = fy;
    p[11] = 0.0f;
    p[10] = fz;
    p[3] = f32(move.w);
    p[0] = f32(move.x);
    p[1] = f32(move.y);
    p[2] = f32(move.z);
    p[7] = f32(look.w);
    p[4] = f32(look.x);
    p[5] = f32(look.y);
    p[6] = f32(look.z);
}

}
