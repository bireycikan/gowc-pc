#pragma once
#include "gowc/types.h"

namespace gowc::engine {

void register_script_type(const char* name, void (*factory)());   // 0x15bd54
void script_type_setup(const char* name, void* data, u16 flags);   // 0x15bc78
void script_data_swap(void* data, u32 offset, u32 count);
inline constexpr u16 kScriptDataLittleEndian = 0x10;

}
