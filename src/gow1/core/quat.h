#pragma once
#include "gowc/types.h"

namespace gowc::math {

void mat3_to_quat(be<f32>* out, const be<f32>* rows);
void quat_slerp(f32 t, f32 spins, be<f32>* out, const be<f32>* a, const be<f32>* b);

}
