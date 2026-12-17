#pragma once
#include "gowc/types.h"
#include "sdk/ps3std/string.h"
#include "sdk/ps3std/vector.h"

namespace gowc::render {

struct DebugLabel {
    ps3std::string text;   // 0x00
    be<f32> pos[3];        // 0x1c
    be<f32> size;          // 0x28
    be<u32> color;         // 0x2c
    be<u32> _30;           // 0x30
    be<s32> ttl;           // 0x34
};
static_assert(sizeof(DebugLabel) == 0x38);

void label_vec_insert_n(ps3std::vector<DebugLabel>* v, DebugLabel* where, u32 count, const DebugLabel* val);   // 0x3c8318

}
