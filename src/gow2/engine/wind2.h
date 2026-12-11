#pragma once
#include "gow1/engine/object.h"

namespace gowc::game {

void wind_at2(u32 type, engine::Vec4 p, engine::Vec4* out);
engine::Vec4* wind_limit2(engine::Vec4* out, engine::Vec4 v, engine::Vec4 low, engine::Vec4 high);

s32 wind_source_add2(be<u32>* id);
s32 wind_source_add_timed2(s32 frames, be<u32>* id);
void wind_source_set2(s32 id, engine::Vec4 at, engine::Vec4 force);

}
