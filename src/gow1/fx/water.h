#pragma once
#include "gowc/types.h"
#include "gow1/engine/c4_object.h"

namespace gowc::fx {

struct Water;

void scr_water_first_run(engine::C4Obj* o);   // 0x35a238
void scr_water_release(engine::C4Obj* o);     // 0x35a1dc
void scr_water_run(engine::C4Obj* o);         // 0x359fac

}
