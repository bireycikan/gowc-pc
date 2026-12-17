#include "gow1/game/game_object.h"

namespace gowc::game {

void page_queue_push(const void* req);   // 0xa26b8

namespace {
struct ChoiceQueued {
    be<s32> prompt;   // 0x00
    be<s32> choice;   // 0x04
    be<s32> held;     // 0x08
    u8 _0c[0x14];
};
GOWC_SIZE(ChoiceQueued, 0x20);
}

// @gow1 000a2820
void prompt_queue_choice(s32 id) {
    const s32 up = s32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g_game_statics.game.get()) + 0x152c));
    if (up == id) return;
    ChoiceQueued r{};
    r.choice = id;
    r.prompt = -1;
    r.held = -1;
    page_queue_push(&r);
}

}
