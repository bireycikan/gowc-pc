#pragma once
#include "gow1/engine/model.h"

namespace gowc::engine {

using AimTurnFn = Vec4* (*)(f32 max, Vec4* out, Vec4 from, Vec4 to);

void aim_joint_turn(Model* m, s32 jb, void* target, u32 point_slot, f32 tilt, f32 max_turn, f32 blend,
                    AimTurnFn turn);

}
