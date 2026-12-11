#pragma once
#include "gowc/types.h"

namespace gowc::engine {
struct ObjClass;
}

namespace gowc::render {
void frame_table_clear(u8* tables, s32 group, s32 kind, s32 slot);
void frame_tables_reset_counts(u8* tables);
void draw_gs_state_packet();
void draw_rings_mark_pending(engine::ObjClass* c);
}
