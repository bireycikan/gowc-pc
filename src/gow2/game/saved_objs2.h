#pragma once
#include "gowc/types.h"

namespace gowc::game {
void saved_obj_dtor2(void* o);
u32 saved_data_offset_c2(void*);
u32 saved_data_offset_14_2(void*);
void saved_broken_destroy2(void* o);
void saved_chest_destroy2(void* o);
void saved_tandf_destroy2(void* o);
void saved_reactive_destroy2(void* o);
u32 saved_broken_kind2(void*);
u32 saved_chest_kind2(void*);
u32 saved_tandf_kind2(void*);
u32 saved_reactive_kind2(void*);
u32 saved_broken_data_size2(void*);
u32 saved_chest_data_size2(void*);
u32 saved_tandf_data_size2(void*);
u32 saved_reactive_data_size2(void*);
void* saved_obj_none_a2(void*);
void* saved_obj_none_b2(void*);
void saved_live_load2(void* o);
u32 saved_broken_vt_addr2();
u32 saved_chest_vt_addr2();
u32 saved_tandf_vt_addr2();
u32 saved_reactive_vt_addr2();
u32 saved_spawn_vt_addr2();
u32 saved_level_obj_vt_addr2();
}
