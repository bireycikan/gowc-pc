#pragma once
#include "gowc/types.h"

namespace gowc::component {

void knot_sort(void* first, void* last, s32 ideal);   // 0x439898
[[noreturn]] void knot_vec_xlen(void* vec);   // 0x43a430

}
