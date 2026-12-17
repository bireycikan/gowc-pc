#include <cstring>

#include "gow1/game/script_entities.h"
#include "sdk/libc.h"

extern "C" gowc::u8 g_005615d0[0x784];

namespace gowc::game {

void tu_000b6060_clear_pair();   // 0xb6164

namespace {
struct VisitedEntry {
    char name[0x0c];   // +0x00
    be<s32> id;        // +0x0c
};
static_assert(sizeof(VisitedEntry) == 0x10);
}

// @gow1 000dbf74
void visited_levels_keep_last_two() {
    auto* count = reinterpret_cast<be<u32>*>(g_005615d0);
    auto* e = reinterpret_cast<VisitedEntry*>(g_005615d0 + 4);
    const s32 n = s32(u32(*count));
    std::memcpy(e[0].name, e[n - 2].name, sizeof(e[0].name));
    e[0].id = -1;
    std::memcpy(e[1].name, e[n - 1].name, sizeof(e[1].name));
    e[1].id = -1;
    const char* first = ptr<char>(u32(*reinterpret_cast<const be<u32>*>(
                            reinterpret_cast<u8*>(g_visited_records[0].level.get()) + 0x34))) + 0x38;
    g_visited_records[0].entry = u16(sdk::stricmp(first, e[0].name) != 0 ? 1 : 0);
    g_visited_records[1].entry = u16(1 - u32(u16(g_visited_records[0].entry)));
    for (s32 i = 2; i < n; ++i) {
        e[i].id = -1;
        e[i].name[0] = 0;
    }
    *count = 2;
    tu_000b6060_clear_pair();
}

}
