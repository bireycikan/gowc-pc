#pragma once
#include "gowc/types.h"

namespace gowc::engine {

struct Stopwatch {
    be<u64> start;
};

void stopwatch_construct(Stopwatch* w);      // 0x274ea0
f32 stopwatch_elapsed(const Stopwatch* w);   // 0x273030

}
