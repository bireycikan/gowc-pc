#pragma once
#include "gow1/engine/c13_part.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

void hero_bubbles_fill_part(C13Part* part);
void hero_ripples_emit_part(f32 rate, be<f32>* carry, C13Part* part, Vec4 pos);

}
