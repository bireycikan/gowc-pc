#pragma once
#include "gowc/types.h"

namespace gowc::crc {

extern const u32 g_crc32_table[256];   // 0x493148

u32 crc32_string(const char* s);       // 0x446b04
u32 crc32_name(const char* s);
u32 crc32_name_table(const char* s);
u32 crc32_name_upper(const char* s);   // 0x2be050
u32 crc32_bytes(const void* data, s32 len);
u32 crc32_std_string(const void* std_string);

}
