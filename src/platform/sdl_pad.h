#pragma once
#include <cstdint>

#include "platform/input_bindings.h"

namespace gowc::platform::sdl_pad {

bool read(bindings::RawPad& out);
void rumble(uint8_t large, uint8_t small);

}
