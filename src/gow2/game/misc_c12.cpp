#include "gowc/types.h"
#include "gow2/engine/dyna_desc.h"
#include "gow1/mem/heap.h"
#include "gow1/platform/trophy.h"

extern "C" {
extern gowc::u8 g_0058dde4[];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::s32> g_0054ed3c;
}

namespace gowc::game {
void story_flag_set2(void*, u32 bit);              // 0x89e9c
void trophy_check_passive_targets2(void* o);       // 0x149244

// @gow2 0014093c
void virtual_wind_free_c12(void* e, u8* owner) {
    mem::Pool* p = engine::dyna_pool_find(g_0058dde4, ptr<mem::Heap>(u32(*reinterpret_cast<be<u32>*>(owner + 0x9c))));
    if (p) mem::pool_free(p, e);
}

// @gow2 001492cc
void passive_target_message_c12(u32 msg) {
    void* p = ptr<void>(u32(g_00577968));
    if (!p) return;
    if (msg == 0x18a) story_flag_set2(p, 0x3d);
    else if (msg == 0x18b) story_flag_set2(p, 0x3c);
    else return;
    trophy_check_passive_targets2(p);
}

// @gow2 00149548
const char* trophy_current_name_c12() {
    const s32 i = g_0054ed3c;
    if (i > 0x22) return "";
    return platform::trophy_name(i);
}

}
