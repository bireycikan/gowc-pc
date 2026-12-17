#pragma once
#include "gowc/types.h"

namespace gowc::engine {
struct ObjClass;
}

namespace gowc::render {
void frame_table_clear(u8* tables, s32 group, s32 kind, s32 slot);   // 0x1e54c8
void frame_tables_reset_counts(u8* tables);                          // 0x1e54fc
void draw_gs_state_packet();                                         // 0x19b4f8
void draw_rings_mark_pending(engine::ObjClass* c);                   // 0x19b790
}
