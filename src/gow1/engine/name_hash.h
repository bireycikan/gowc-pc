#pragma once
#include "gowc/types.h"

namespace gowc::engine {

u32 name_hash(const char* name, u32 seed);   // 0x1b695c

u32 name_hash_cased(const char* name, u32 seed);   // 0x1b6928
struct TextScratch {
    char number[0x20];         // 0x000
    be<f32> f;                 // 0x020
    be<s32> i;                 // 0x024
    u8 b[8];                   // 0x028
    char path[0x100];          // 0x030
    char fs_result[0x40];      // 0x130
};
static_assert(sizeof(TextScratch) == 0x170);
extern TextScratch g_text_scratch;

const char* int_to_text(s32 n);                    // 0x1739e0

}
