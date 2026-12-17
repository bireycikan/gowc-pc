#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct MicrocodeEntry {
    be<u32> qwords;   // 0x00
    be<u32> size;     // 0x04
    be<u32> data;     // 0x08
    be<s32> slot;     // 0x0c
    be<u32> program;  // 0x10
};
GOWC_SIZE(MicrocodeEntry, 0x14);

struct MicrocodeTable {
    be<u32> slots;                 // 0x000
    be<u32> max_size;              // 0x004
    be<u32> base;                  // 0x008
    be<u32> last_slot;             // 0x00c
    be<s32> entry_of[0x80];        // 0x010
    be<s32> slot_entry[0x40];      // 0x210
    MicrocodeEntry entries[0x40];  // 0x310
    be<u32> first_extra;           // 0x810
    be<u32> count;                 // 0x814
    be<u32> data;                  // 0x818
};
GOWC_SIZE(MicrocodeTable, 0x81c);

void microcode_table_construct(MicrocodeTable* t);   // 0x1a630c
u32 microcode_load(MicrocodeTable* t, u32 program, u32 with_offset);   // 0x1a5c38
void microcode_reload_all(MicrocodeTable* t);                         // 0x1a5de8

}
