#pragma once
#include "gowc/types.h"
#include "gow1/engine/ring_buffer.h"

namespace gowc::mem { struct Heap; }

namespace gowc::engine {

using RecordLoader = void(void* record, void* payload);

struct RecordType {
    be<u32> type;   // 0x7fffffff
    bfn<RecordLoader> loader;
};

struct RecordTypes {
    be<s32> count;                 // 0x00
    RecordType types[20];          // 0x04
    be<s32> pending;               // 0xa4
    bep<RingBuffer> scratch;       // 0xa8
    be<u32> hold;                  // 0xac
    be<u32> ready;                 // 0xb0
    bep<mem::Heap> heap;           // 0xb4
    be<u32> material_loaded;       // 0xb8
    be<u32> stop;                  // 0xbc
    char level_name[0x40];         // 0xc0
    u8 material[0x100];            // 0x100
};
GOWC_OFFSET(RecordTypes, scratch, 0xa8);
GOWC_OFFSET(RecordTypes, level_name, 0xc0);
GOWC_SIZE(RecordTypes, 0x200);
extern RecordTypes g_types;        // 0x6d0a40

void record_type_add(u32 type, RecordLoader* loader);   // 0x1cd578
RecordLoader* record_type_find(u32 type);               // 0x1cd61c
RecordLoader* record_type_get(u32 type);
void record_types_init();                               // 0x1cde34

void level_begin_record(void* rec, void* payload);      // 0x1bb8cc
void level_end_record(void* rec, void* payload);        // 0x1bb8dc
void named_object_record(void* rec, void* payload);     // 0x1bbbd0
void manager_slot_44_record(void* rec, void* payload);  // 0x1bbb80
void empty_record(void* rec, void* payload);            // 0x1cd4bc
void named_string_record(void* rec, void* payload);     // 0x1cdc54
void named_blob_record(void* rec, void* payload);       // 0x1cdba0
void named_heap_record(void* rec, void* payload);       // 0x1cdacc

}
