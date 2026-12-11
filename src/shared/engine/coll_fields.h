#pragma once
#include "gowc/types.h"
#include "sdk/libc/ps3std/vector.h"

namespace gowc::engine {

struct FieldDesc {
    char name[0x20];   // 0x00
    be<u32> type;      // 0x20
    u8 extra[0x18];    // 0x24
    be<u32> a, b, c, d;   // 0x3c
};
GOWC_SIZE(FieldDesc, 0x4c);

struct FieldSrc {
    char name[0x20];
    be<u32> type;
    u8 rest[0x44];
};
GOWC_SIZE(FieldSrc, 0x68);

struct FieldTable {
    ps3std::vector<FieldDesc> fields;   // 0x00
    be<u32> _10, _14;
    be<u32> extra_count;   // 0x18
};
GOWC_SIZE(FieldTable, 0x1c);

constexpr u32 kFieldMax = 0x35e50d8;

void field_table_init(FieldTable* t, const FieldSrc* src, u32 n);
void field_payload_swap(FieldTable* t, u8* p);
void level_note_resource(void* level, u32 tag);
u32 level_bitfield_offset(void* level, const char* name);
void packed_flag_swap(u8* p);
void word3_swap(u8* p);
void packed8_swap(u8* p);

}
