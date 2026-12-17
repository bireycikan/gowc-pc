#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct GsLocalMemory {
    bep<u8> mem;      // 0x00
    be<u32> words;    // 0x04
};
GOWC_SIZE(GsLocalMemory, 8);

void gs_write_32(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, const void* src);   // 0x1ee944
void gs_read_32(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, void* dst);          // 0x1eead4
void gs_write_16(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, const void* src);   // 0x1eec64
void gs_read_16(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, void* dst);          // 0x1eee08
void gs_write_8(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, const void* src);    // 0x1eefac
void gs_read_8(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, void* dst);           // 0x1ef16c
void gs_write_4(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, const void* src);    // 0x1ef32c
void gs_read_4(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, void* dst);           // 0x1ef578

void gs_reswizzle_4_to_32(s32 w, s32 h, const void* src, void* dst, s32* out_w, s32* out_h);   // 0x1ef8a0
void gs_reswizzle_8_to_32(s32 w, s32 h, const void* src, void* dst);         // 0x1ef9f4
void gs_reswizzle_4_to_32_wide(s32 w, s32 h, const void* src, void* dst);    // 0x1efafc
void gs_reswizzle_32_to_8(s32 w, s32 h, const void* src, void* dst);         // 0x1efc0c
void gs_reswizzle_4_to_16(s32 w, s32 h, const void* src, void* dst);         // 0x1efd14

}
