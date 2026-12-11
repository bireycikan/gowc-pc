#pragma once
#include "gowc/types.h"

namespace gowc::engine {

struct Stopwatch {
    be<u64> start;
};

void stopwatch_construct(Stopwatch* w);
f32 stopwatch_elapsed(const Stopwatch* w);

}
