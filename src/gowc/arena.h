#pragma once
#include "gowc/types.h"

namespace gowc::arena {

void init();

void* alloc_block(u32 size, u32 align = 128);
void free_block(void* p);

bool contains(const void* p);

}

namespace gowc {
[[noreturn]] void fatal(const char* fmt, ...);
[[noreturn]] void not_decompiled(u32 ps3_addr);
[[noreturn]] void not_implemented(const char* ps3_function);
void log(const char* fmt, ...);
const char* log_name();
void log_stdio();
bool stdio_in_log();
}
