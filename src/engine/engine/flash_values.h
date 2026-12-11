#pragma once

#include "gow1/engine/flash_player.h"

namespace gowc::engine {

void push_bool(FlashStack& st, u32 v);
void push_float(FlashStack& st, f32 v);
void push_text(FlashStack& st, const char* src, s32 len);
void push_value(FlashStack& st, u32 type, const void* v);
const char* float_to_text(f32 f);
s32 utf8_char(const u8* s, s32* at, s32 len);

}
