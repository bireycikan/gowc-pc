#pragma once
#include "gowc/types.h"

namespace gowc::game {
void saved_obj_dtor2(void* o);              // 0x3a7260
u32 saved_data_offset_c2(void*);            // 0xf4144
u32 saved_data_offset_14_2(void*);          // 0xf4154
void saved_broken_destroy2(void* o);        // 0x3a72e4
void saved_chest_destroy2(void* o);         // 0x3a7230
void saved_tandf_destroy2(void* o);         // 0x3a726c
void saved_reactive_destroy2(void* o);      // 0x3a72a8
u32 saved_broken_kind2(void*);              // 0x3a706c
u32 saved_chest_kind2(void*);               // 0x3a708c
u32 saved_tandf_kind2(void*);               // 0x3a709c
u32 saved_reactive_kind2(void*);            // 0x3a70ac
u32 saved_broken_data_size2(void*);         // 0x3a7074
u32 saved_chest_data_size2(void*);          // 0x3a7094
u32 saved_tandf_data_size2(void*);          // 0x3a70a4
u32 saved_reactive_data_size2(void*);       // 0x3a70b4
void* saved_obj_none_a2(void*);             // 0x39b55c
void* saved_obj_none_b2(void*);             // 0x39b564
void saved_live_load2(void* o);             // 0x26054
u32 saved_broken_vt_addr2();
u32 saved_chest_vt_addr2();
u32 saved_tandf_vt_addr2();
u32 saved_reactive_vt_addr2();
u32 saved_spawn_vt_addr2();
u32 saved_level_obj_vt_addr2();
}
