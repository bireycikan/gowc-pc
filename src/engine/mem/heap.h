#pragma once
#include "gowc/types.h"

#if defined(GOWC_GAME) && GOWC_GAME == 2
#define GOWC_MEM_GOW2 1
#else
#define GOWC_MEM_GOW2 0
#endif

namespace gowc::mem {

struct Heap;

struct FreeBlock {
    be<u32> size;
    bep<FreeBlock> next;
    bep<FreeBlock> prev;
};

struct Heap {
    be<u32> magic;              // 0x00
    bep<FreeBlock> free_next;   // 0x04
    bep<FreeBlock> free_prev;   // 0x08
    bep<Heap> next;             // 0x0c
    bep<u8> lo;                 // 0x10
    bep<be<u32>> first;         // 0x14
    bep<be<u32>> last;          // 0x18
#if !GOWC_MEM_GOW2
    bep<be<u32>> handle_chunks; // 0x1c
    bep<be<u32>> free_handles;  // 0x20
    be<u32> handles_per_chunk;  // 0x24
    char name[16];              // 0x28
    be<u32> chunk_link;         // 0x38
    be<u32> handles[1];         // 0x3c
#else
    char name[16];              // 0x1c
    be<u32> first_marker;       // 0x2c
#endif
};
GOWC_OFFSET(Heap, free_next, 0x04);
#if !GOWC_MEM_GOW2
GOWC_OFFSET(Heap, handles_per_chunk, 0x24);
GOWC_OFFSET(Heap, name, 0x28);
GOWC_OFFSET(Heap, handles, 0x3c);
#else
GOWC_OFFSET(Heap, name, 0x1c);
GOWC_OFFSET(Heap, first_marker, 0x2c);
#endif

#if !GOWC_MEM_GOW2
struct Pool {
    be<u32> magic;        // 0x00
    bep<Heap> heap;       // 0x04
    be<u32> elem_size;    // 0x08
    be<u16> align;        // 0x0c
    be<u16> grow;         // 0x0e
    bep<be<u32>> free;    // 0x10
    bep<be<u32>> chunks;  // 0x14
};
#else
struct Pool {
    be<u32> magic;        // 0x00
    bep<be<u32>> free;    // 0x04
    bep<be<u32>> chunks;  // 0x08
    bep<Heap> heap;       // 0x0c
    be<u32> elem_size;    // 0x10
    be<u16> align;        // 0x14
    be<u16> grow;         // 0x16
};
GOWC_OFFSET(Pool, heap, 0x0c);
GOWC_OFFSET(Pool, grow, 0x16);
#endif
GOWC_SIZE(Pool, 0x18);

struct Linear {
    be<u32> magic;  // 0x00
    bep<Heap> heap; // 0x04
    be<u32> cur;    // 0x08
    be<u32> end;    // 0x0c
};
GOWC_SIZE(Linear, 0x10);

constexpr u32 kHeapMagic = 0xc0de1111, kHeapDead = 0x1e73cfbc;
#if !GOWC_MEM_GOW2
constexpr u32 kPoolMagic = 0x31415927, kPoolDead = 0xefec878a;
constexpr u32 kLinearMagic = 0x27182818;
constexpr u32 kUsed = 0x40000000, kMarker = 0x40000001, kSizeMask = 0x1ffffff;
#else
constexpr u32 kPoolMagic = 0x27182818, kPoolDead = 0xf9b52818;
constexpr u32 kLinearMagic = 0x31415927;
constexpr u32 kUsed = 0x80000000, kMarker = 0x80000001, kSizeMask = 0x3ffffff;
constexpr u32 kPadShift = 26;
#endif

struct MemGlobals {
    bep<bep<Heap>> stack;     // 0x00
    be<s32> sp;               // 0x04
    be<s32> sp_empty;         // 0x08
    bep<Heap> heaps;          // 0x0c
    bep<void> scratch;        // 0x10
    bep<Heap> stack_storage[0x80];
};
extern MemGlobals g_mem;
extern bep<Heap> g_root_heap;
extern be<u32> g_bp_mspace;

struct HeapSetup {
    bep<void> boot_args;            // 0x00
    bep<Pool> pool_12;              // 0x04
    be<u32> small_pool_count;       // 0x08
    be<u32> small_pool_first;       // 0x0c
    bep<bep<Pool>> small_pools;     // 0x10
    be<u32> tiny_pool_count;        // 0x14
    be<u32> tiny_pool_first;        // 0x18
    bep<bep<Pool>> tiny_pools;      // 0x1c
    bep<u8> root_base;              // 0x20
    bep<u8> root_end;               // 0x24
    bep<Heap> root;                 // 0x28
    bep<Heap> bp;                   // 0x2c
    bep<Heap> debug;                // 0x30
};
GOWC_OFFSET(HeapSetup, bp, 0x2c);
extern HeapSetup g_heaps;

extern be<u32> g_root_size, g_debug_size, g_bp_size;

void setup_static_init();
void setup_static_init_late();
void setup_pools();
void set_boot_args(void* p);

void init();
#if !GOWC_MEM_GOW2
Heap* heap_create(void* mem, u32 size, const char* name, u32 handles);
#else
Heap* heap_create(void* mem, u32 size, const char* name, u32 unused4, u32 unused5);
#endif
void heap_destroy(Heap* h);
Heap* heap_current();
void heap_push(Heap* h);
Heap* heap_pop();
Heap* heap_set_current(Heap* h);
bool is_bp_heap(const Heap* h);
Heap* heap_of(u32 addr);

void* heap_alloc(Heap* h, u32 size, u32 align);
void* heap_alloc_top(Heap* h, u32 size, u32 align);
void free(void* p);
void free_checked(void* p);
void* alloc(u32 size);
void* alloc_aligned(u32 size, u32 align);
u32 block_size(const void* p);
u32 heap_free_bytes(Heap* h, s32* blocks);
u32 heap_largest_free(Heap* h, u32 align);
u32 heap_used_blocks(Heap* h);
u32 used_blocks_all();
void heap_check(Heap* h);
void check_all();

be<u32>* handle_new(void* p);
be<u32>* alloc_handle(Heap* h, u32 size, u32 align);
void handle_free(be<u32>* handle);
u32 handle_size(const be<u32>* handle);
void handle_toggle_lock(be<u32>* handle);
void heap_add_handles();

Pool* pool_create(Heap* h, u32 elem_size, u32 count, u16 grow, u32 align);
extern bep<Pool> g_node_pool;
void node_pool_init(u32 count, u32 grow);
void* pool_alloc(Pool* p);
Pool* node_pool_create(u32 count, u32 grow);
void pool_free(Pool* p, void* e);
bool pool_owns(Pool* p, const void* e);
void pool_destroy(Pool* p);

Linear* linear_create(Heap* h, u32 size);
void* linear_alloc(Linear* l, u32 size, u32 align);

#if GOWC_MEM_GOW2
void* pool_alloc_counted(Pool* p, bool from_top, u32 min_free);
void pool_free_counted(Pool* p, void* e);
void pool_trim(Pool* p);
#endif

}
