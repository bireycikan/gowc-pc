#include "gow1/game/player.h"
#include "gow1/game/player_aim_b.h"
#include "gow1/platform/trophy.h"

namespace gowc::game {

// @gow1 000fe614
void trophy_stat_raised(PlayerCtl* p, u32 stat, u32 , u32 , u32 new_level) {
    if (!p) return;
    player_stat_get(p, stat);
    player_item_level(p, stat);
    if (!new_level || stat - 3 > 4) return;
    static const s32 kMagicTrophy[5] = {1, 2, 3, 5, 4};
    platform::trophy_unlock(kMagicTrophy[stat - 3]);
}

// @gow1 000fe71c
void trophy_stat_topped(PlayerCtl* p, u32 stat, u32 , u32 ) {
    const u32 got = player_stat_get(p, stat);
    player_item_level(p, stat);
    const u32 top = player_stat_max(p, stat);
    const bool full = got == top;
    s32 trophy;
    if (stat == 0xb) trophy = 0x16;
    else if (stat == 0xe) trophy = 0x23;
    else if (stat == 0xa) trophy = 0x15;
    else return;
    if (full) platform::trophy_unlock(trophy);
}

}
