#include "gowc/types.h"

namespace gowc::game {

namespace {
be<u32>& w32(u8* s, u32 off) { return *reinterpret_cast<be<u32>*>(s + off); }
be<u16>& w16(u8* s, u32 off) { return *reinterpret_cast<be<u16>*>(s + off); }
}

// @gow1 00071c10
void player_context_hit(void* stats, s16 ctx) {
    u8* s = static_cast<u8*>(stats);
    u32 slot = 0;
    bool found = false;
    u32 least = 0xffffffffu;
    s32 pick = -1;
    for (u32 i = 0; i < 4; ++i) {
        if (s16(u16(w16(s, 0x18 + 2 * i))) == ctx) {
            slot = i;
            found = true;
            break;
        }
        if (u32(w32(s, 0x20 + 4 * i)) < least) {
            least = w32(s, 4 * i);
            pick = s32(i);
            w16(s, 0x10 + 2 * i) = 0;
        }
    }
    if (!found) slot = u8(pick);
    w16(s, 0x18 + 2 * slot) = u16(ctx);
    w16(s, 0x10 + 2 * slot) = u16(w16(s, 0x10 + 2 * slot) + 1);
    w32(s, 4 * slot) = 60000u;
}

// @gow1 00071cd0
u32 player_move_hits(void* stats, s16 move) {
    u8* s = static_cast<u8*>(stats);
    for (u32 i = 0; i < 6; ++i)
        if (s16(u16(w16(s, 0x38 + 2 * i))) == move) return w16(s, 0x44 + 2 * i);
    return 0;
}

// @gow1 00071d18
u32 player_context_hits(void* stats, s16 ctx) {
    u8* s = static_cast<u8*>(stats);
    for (u32 i = 0; i < 4; ++i)
        if (s16(u16(w16(s, 0x18 + 2 * i))) == ctx) return w16(s, 0x10 + 2 * i);
    return 0;
}

}
