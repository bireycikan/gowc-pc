#pragma once
#include "gowc/types.h"
#include "gow1/engine/c4_object.h"

namespace gowc::fx {

void scr_weather_first_run(engine::C4Obj* o);
void scr_weather_release(engine::C4Obj* o);
void scr_weather_run(engine::C4Obj* o);

}
