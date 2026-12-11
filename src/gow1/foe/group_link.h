#pragma once
#include "gow1/engine/object.h"

namespace gowc::foe {

void walker_turn_flat(f32 dt, u8* walker, u8* c, engine::Vec4 dir);
engine::Vec4* walker_step(engine::Vec4* out, u8* walker, u8* c, engine::Vec4 a, engine::Vec4 lean);
void walker_turn_free(f32 dt, u8* walker, u8* c, engine::Vec4 dir);
engine::Vec4* walker_step_wall(engine::Vec4* out, u8* walker, u8* c, engine::Vec4 dir, engine::Vec4 face,
                               engine::Vec4 lean);

}
