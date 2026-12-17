#pragma once
#include "gowc/types.h"
#include "gow1/engine/c4_object.h"

namespace gowc::fx {

struct Spring;

void spring_frame_beam(Spring* s);              // 0x9a9e0
void sold_instance_delete(void* p);             // 0x99b84

void scr_spring_first_run(engine::C4Obj* o);    // 0x359bfc
void scr_spring_release(engine::C4Obj* o);      // 0x359ba0
void scr_spring_run(engine::C4Obj* o);          // 0x359b9c

}
