#pragma once
#include "gowc/types.h"

namespace gowc::engine {

void model_data_swap(u8* data, s32 to_native);       // 0x1e4b04
void model_data_entry_swap(u8* entry);               // 0x1e46c8
void model_group_swap(u8* group, s32 to_native);     // 0x1e502c
void model_track_swap(u8* track, s32 to_native);     // 0x1e479c
void model_data_setup(u8* data);                     // 0x18fcdc

}
