#pragma once
#include "gowc/types.h"
#include "gow1/game/std_string.h"

namespace gowc::render {

struct ShaderPath {
    game::StdString path;   // 0x00
    be<u32> crc;            // 0x1c
};
static_assert(sizeof(ShaderPath) == 0x20);

void shader_path_construct(ShaderPath* p, const char* fx_name);   // 0x203da0

}
