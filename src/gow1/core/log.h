#pragma once
#include "gowc/types.h"

namespace gowc::core {

extern bfn<s32(const char* line)> g_log_hook;

s32 log_printf(const char* fmt, ...);
void game_log(const char* fmt, ...);

}
