#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct GsLocalMemory {
    bep<u8> mem;      // 0x00
    be<u32> words;    // 0x04
};
GOWC_SIZE(GsLocalMemory, 8);

void gs_write_32(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, const void* src);
void gs_read_32(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, void* dst);
void gs_write_16(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, const void* src);
void gs_read_16(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, void* dst);
void gs_write_8(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, const void* src);
void gs_read_8(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, void* dst);
void gs_write_4(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, const void* src);
void gs_read_4(s32 bp, s32 bw, s32 x, s32 y, s32 w, s32 h, void* dst);

void gs_reswizzle_4_to_32(s32 w, s32 h, const void* src, void* dst, s32* out_w, s32* out_h);
void gs_reswizzle_8_to_32(s32 w, s32 h, const void* src, void* dst);
void gs_reswizzle_4_to_32_wide(s32 w, s32 h, const void* src, void* dst);
void gs_reswizzle_32_to_8(s32 w, s32 h, const void* src, void* dst);
void gs_reswizzle_4_to_16(s32 w, s32 h, const void* src, void* dst);

}
