#pragma once
#include "gowc/types.h"

namespace gowc::wws {

s32 command_disassemble(u64 word, u32 flags, s32 max_contention);              // 0x23ed78
void command_list_check(u32 ea, u32 words, u32 flags, s32 max_contention);     // 0x23d510

}
