#pragma once
#include "gowc/types.h"
#include "gow1/platform/media.h"

namespace gowc::mem { struct Heap; }

namespace gowc::engine {

struct ObjClass;

enum : u16 {
    kRecordOwnBuffer = 0x2000,
    kRecordKeep = 0x4000,
    kRecordHeld = 0x1000,
};

struct RecordHeader {
    be<u16> type;          // 0x00
    be<u16> flags;         // 0x02
    be<u32> size;          // 0x04
    char name[0x18];       // 0x08
};
GOWC_SIZE(RecordHeader, 0x20);

struct LevelFile {
    be<u32> state;          // 0x00
    media::File file;       // 0x04
    be<u32> flags;          // 0x1c
    RecordHeader rec;       // 0x20
    bep<u8> big;            // 0x40
    bep<u8> big_cursor;     // 0x44
    be<s32> big_left;       // 0x48
    be<s32> file_left;      // 0x4c
    be<s32> file_size;      // 0x50
    bep<ObjClass> level;    // 0x54
    bep<ObjClass> last_level;   // 0x58
};
GOWC_OFFSET(LevelFile, rec, 0x20);
GOWC_OFFSET(LevelFile, big, 0x40);
GOWC_SIZE(LevelFile, 0x5c);

void level_file_construct(LevelFile* l);                                  // 0x1ce0a0
void level_file_abort(LevelFile* l);                                      // 0x1cdfb8
bool level_file_start(LevelFile* l, const char* name, u32 flags);        // 0x1ce714
bool level_file_pump(LevelFile* l);                                       // 0x1ce18c

struct LevelHeap {
    bep<u8> registry;       // 0x00
    bep<u8> sounds;         // 0x04
    bep<u8> memory;         // 0x08
    bep<mem::Heap> heap;    // 0x0c
};
GOWC_SIZE(LevelHeap, 0x10);

struct LevelStacks {
    bep<LevelHeap> heaps[16];   // 0x00
    be<s32> heap_top;           // 0x40
    be<u32> frames[16];         // 0x44
    be<s32> frame_top;          // 0x84
    be<u32> outer;              // 0x88
};
GOWC_SIZE(LevelStacks, 0x8c);
extern LevelStacks g_level_stacks;   // 0x6d0c40

LevelHeap* level_heap_create(s32 size, const char* name);   // 0x1cf368

void sound_context_push(u32 v);   // 0x1b6b08
void sound_context_pop();         // 0x1b6b30
void sound_banks_service();   // 0x1b47d4

}
