#pragma once
#include "gowc/types.h"

namespace gowc::mem {

struct Arena;
struct ArenaVt {
    void (*dtor)(Arena* self);      // 0x00
    void (*destroy)(Arena* self);   // 0x04
    void (*swap)(Arena* self);      // 0x08
};

enum : u32 { kArenaOwnsBuffer = 2 };

struct Arena {
    bep<const ArenaVt> vt;    // 0x00
    bep<u8> lo;               // 0x04
    bep<u8> lo_start;         // 0x08
    bep<u8> hi;               // 0x0c
    bep<u8> base;             // 0x10
    be<u32> flags;            // 0x14
    be<s64> marks[99];        // 0x18
    u8 _330[0x648 - 0x330];
    be<u64> _648, _650;
};
GOWC_SIZE(Arena, 0x658);

struct DoubleArena : Arena {
    be<u32> half_words;       // 0x658
    be<u32> half;             // 0x65c
    be<u32> free_words;       // 0x660
    be<u32> max_free_words;   // 0x664
};
GOWC_SIZE(DoubleArena, 0x668);

struct DoubleArenaStats : DoubleArena {
    be<s32> used;             // 0x668
    be<s32> peak;             // 0x66c
};
GOWC_SIZE(DoubleArenaStats, 0x670);

struct FrameArenaEntry {
    bep<Arena> arena;         // 0x00
    be<u32> priority;         // 0x04
    bfn<void()> callback;     // 0x08
    be<u32> arg;              // 0x0c
};

extern const ArenaVt g_arena_vt;                 // 0x4d4988
extern const ArenaVt g_double_arena_vt;          // 0x4d5288
extern const ArenaVt g_double_arena_stats_vt;    // 0x4d7840

void arena_dtor(Arena* a);                                              // 0x3819b4
void double_arena_swap(DoubleArena* a);                                 // 0x170694
void frame_arena_register(FrameArenaEntry* e);                          // 0x1dcfac
DoubleArenaStats* frame_arena_create_stats(u32 size, u32 priority, void (*cb)(), u32 arg);   // 0x1dd440
DoubleArena* frame_arena_create(u32 size, u32 priority, void (*cb)(), u32 arg);             // 0x1dd5e8
void double_arena_setup(DoubleArena* a, u32 size);
void frame_arenas_init();                                               // 0x1dd76c

}
