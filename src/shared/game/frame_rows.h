#pragma once
#include "gowc/types.h"

namespace gowc::engine {

void frame_from_forward(be<f32>* m);

void frame_face_flat(be<f32>* m, f32 x, f32 z);

}
