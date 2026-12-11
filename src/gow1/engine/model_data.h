#pragma once
#include "gowc/types.h"

namespace gowc::engine {

void model_data_swap(u8* data, s32 to_native);
void model_data_entry_swap(u8* entry);
void model_group_swap(u8* group, s32 to_native);
void model_track_swap(u8* track, s32 to_native);
void model_data_setup(u8* data);

}
