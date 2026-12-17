#pragma once
#include "gowc/game.h"
#include "gowc/types.h"

namespace gowc::render {

struct GsBlockTable {
    be<s32> w, h;           // 0x00
    be<s32> kind;           // 0x08
    be<u32> psm;            // 0x0c
    be<s32> size;           // 0x10
    bep<be<u32>> table;     // 0x14
    be<s32> count;          // 0x18
};
GOWC_SIZE(GsBlockTable, 0x1c);

struct GsVram {
    be<u32> maps[GOWC_PICK(3, 2)][0x200];   // 0x0000
    be<u32> cursors[GOWC_PICK(6, 4)];       // 0x1800
    be<u32> ring_newest;                    // 0x1818
    be<u32> ring_oldest;                    // 0x181c
    be<u32> ring_start;                     // 0x1820
    GsBlockTable tables[64];                // 0x1824
    be<u32> slot_pool;                      // 0x1f24
    be<s32> table_count;                    // 0x1f28
    be<u32> table_pools[0x40];              // 0x1f2c
#if GOWC_GAME == 1
    be<u32> table_users[0x40];              // 0x202c
    be<u32> pool_pool;                      // 0x212c
    be<s32> table_index[10][10][4];         // 0x2130
#else
    be<s32> table_index[10][10][4];         // 0x1824
    be<u32> table_users[0x40];              // 0x1e64
#endif
    be<u32> heap;                           // 0x2770
#if GOWC_GAME == 2
    be<u32> pool_pool;                      // 0x1f68
    be<s32> page_80;                        // 0x1f6c
#endif
    be<s32> page_40;                        // 0x2774
#if GOWC_GAME == 2
    be<s32> no_slot_pools;                  // 0x1f74
#endif
    u8 kind_of_bpp[0x24];                   // 0x2778
};
GOWC_OFFSET(GsVram, cursors, GOWC_PICK(0x1800, 0x1000));
GOWC_OFFSET(GsVram, ring_newest, GOWC_PICK(0x1818, 0x1010));
GOWC_OFFSET(GsVram, tables, GOWC_PICK(0x1824, 0x101c));
GOWC_OFFSET(GsVram, slot_pool, GOWC_PICK(0x1f24, 0x171c));
GOWC_OFFSET(GsVram, table_pools, GOWC_PICK(0x1f2c, 0x1724));
GOWC_OFFSET(GsVram, table_users, GOWC_PICK(0x202c, 0x1e64));
GOWC_OFFSET(GsVram, pool_pool, GOWC_PICK(0x212c, 0x1f68));
GOWC_OFFSET(GsVram, table_index, GOWC_PICK(0x2130, 0x1824));
GOWC_OFFSET(GsVram, heap, GOWC_PICK(0x2770, 0x1f64));
GOWC_OFFSET(GsVram, page_40, GOWC_PICK(0x2774, 0x1f70));
GOWC_OFFSET(GsVram, kind_of_bpp, GOWC_PICK(0x2778, 0x1f78));
GOWC_SIZE(GsVram, GOWC_PICK(0x279c, 0x1f9c));
extern GsVram g_gs_vram;
inline be<u32>& vram_word(u32 i) { return reinterpret_cast<be<u32>*>(&g_gs_vram)[i]; }

be<u32>* gs_block_table(s16 w, s16 h, u32 psm, be<s32>* count, s32 unused, s32 use_scratch);   // 0x1849cc
s32 vram_claim(u32 base, s16 w, s16 h, u16 psm);           // 0x185f80
s32 vram_place(s16 w, s16 h, u16 psm, be<s32>* end);       // 0x1859d0
void gs_block_tables_init();                               // 0x18514c
void gs_layout_init();                                     // 0x18676c

void vram_mark(u32 base, const be<u32>* t, s32 n);                    // 0x1833d0
void vram_mark_rgb(u32 base, const be<u32>* t, s32 n);                // 0x1834e4
void vram_mark_alpha(u32 base, const be<u32>* t, s32 n);              // 0x1835b0
void vram_mark_nibble(u32 base, const be<u32>* t, s32 n, s32 half);   // 0x18368c
s32 vram_find(const be<u32>* t, s32 n);                               // 0x183768
s32 vram_find_rgb(const be<u32>* t, s32 n);                           // 0x183ab8
s32 vram_find_alpha(const be<u32>* t, s32 n);                         // 0x183c50
s32 vram_find_nibble(const be<u32>* t, s32 n, s32 half);              // 0x183ea4
void vram_release(s32 base, s16 w, s16 h, u16 psm);                   // 0x185558

void vram_pools_copy();   // 0x184884

}
