#pragma once
#include "gowc/types.h"
#include "gow1/engine/c4_object.h"

namespace gowc::fx {

struct Spring;

void spring_frame_beam(Spring* s);
void sold_instance_delete(void* p);

void scr_spring_first_run(engine::C4Obj* o);
void scr_spring_release(engine::C4Obj* o);
void scr_spring_run(engine::C4Obj* o);

}
