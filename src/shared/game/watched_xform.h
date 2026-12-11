#pragma once
#include "gow1/game/player.h"
#include "gowc/game.h"

namespace gowc::mem {
struct Pool;
}

namespace gowc::game {

struct CombatFileStatics {
    u8 xform_count;                // 0x00
    u8 _unk_01[3];
    bep<WatchedXform> xforms[4];   // 0x04
#if GOWC_GAME == 2
    u8 disk_desc[0x14];            // 0x14
#endif
    bep<u8> entries;               // 0x14
    be<u32> capacity;              // 0x18 / 0x2c
    be<u32> unk_1c;                // 0x1c / 0x30
#if GOWC_GAME == 1
    bep<mem::Pool> pool;           // 0x20
#endif
};
GOWC_SIZE(CombatFileStatics, GOWC_PICK(0x24, 0x34));
GOWC_OFFSET(CombatFileStatics, entries, GOWC_PICK(0x14, 0x28));
extern CombatFileStatics g_combat_files;

void watched_xform_register(WatchedXform* w);
void watched_xform_unregister(WatchedXform* w);
void watched_xform_construct(WatchedXform* w);
void watched_xform_dtor(WatchedXform* w);

}
