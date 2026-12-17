#pragma once
#include "gowc/types.h"
#include "gow1/engine/level_file.h"
#include "gow1/engine/record_types.h"
#include "gow1/platform/media.h"

namespace gowc::mem { struct Heap; }

namespace gowc::engine {

struct ObjClass;

struct LevelLoader2 {
    bep<ObjClass> last_level;       // 0x000
    be<u32> material_loaded;        // 0x004
    bfn<RecordLoader> loaders[23];  // 0x008
    media::File file;               // 0x064
    RecordHeader rec;               // 0x07c
    u8 _09c[4];
    u8 material[0x100];             // 0x0a0
    be<u32> material_size;          // 0x1a0
    be<s32> pending;                // 0x1a4
    bep<RingBuffer> scratch;        // 0x1a8
    be<s32> file_left;              // 0x1ac
    be<u32> hold;                   // 0x1b0
    be<u32> ready;                  // 0x1b4
    bep<mem::Heap> heap;            // 0x1b8
    bep<ObjClass> level;            // 0x1bc
    bep<u8> big_cursor;             // 0x1c0
    bep<u8> big;                    // 0x1c4
    be<u32> stop;                   // 0x1c8
    be<u32> state;                  // 0x1cc
    be<s32> file_size;              // 0x1d0
    be<s32> big_left;               // 0x1d4
    char level_name[0x40];          // 0x1d8
    be<u32> next_size;              // 0x218
    be<u32> _21c;                   // 0x21c
};
GOWC_OFFSET(LevelLoader2, file, 0x64);
GOWC_OFFSET(LevelLoader2, rec, 0x7c);
GOWC_OFFSET(LevelLoader2, material, 0xa0);
GOWC_OFFSET(LevelLoader2, scratch, 0x1a8);
GOWC_OFFSET(LevelLoader2, heap, 0x1b8);
GOWC_OFFSET(LevelLoader2, stop, 0x1c8);
GOWC_OFFSET(LevelLoader2, level_name, 0x1d8);
GOWC_OFFSET(LevelLoader2, next_size, 0x218);
GOWC_SIZE(LevelLoader2, 0x220);

LevelLoader2& level_loader2();   // 0x8226f0

struct LevelStack2 {
    bep<LevelHeap> heaps[16];
    s8 top;            // 0x40
    u8 _41[3];
    be<u32> outer;     // 0x44
};

LevelStack2& level_stack2();
LevelHeap* level_heap_create2(s32 size, u32 unused, const char* name);   // 0x2bb520
void level_heap_leave2();                                              // 0x2bb340
void level_start_record2(void* rec, void* payload);                    // 0x2b9eac
void level_done_record2(void* rec, void* payload);                     // 0x2b9b3c

bool level_file_start2(const char* name, u32 flags);   // 0x2ba7cc
bool level_file_pump2();                               // 0x2ba228
void level_file_abort2();                              // 0x2ba148

}
