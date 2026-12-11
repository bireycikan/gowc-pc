#pragma once
#include "gowc/types.h"

namespace gowc::engine { struct Stopwatch; }

namespace gowc::sound {

f64 stopwatch_seconds(const engine::Stopwatch* w);

}
