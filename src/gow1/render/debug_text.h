#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct DebugTextEntry {
    be<s32> text;     // 0x00
    be<s32> x, y;     // 0x04
    be<s32> w, h;     // 0x0c
    be<u32> color;    // 0x14
};
GOWC_SIZE(DebugTextEntry, 0x18);

struct DebugTextQueue {
    be<s32> count;                  // 0x0000
    DebugTextEntry entries[256];    // 0x0004
    char strings[0x2000];           // 0x1804
    be<u32> strings_used;           // 0x3804
};
GOWC_OFFSET(DebugTextQueue, strings, 0x1804);
GOWC_SIZE(DebugTextQueue, 0x3808);

DebugTextQueue& debug_text_queue();

void debug_text_flush();   // 0x14eeac
void debug_lines_flush();  // 0x14f158

}
