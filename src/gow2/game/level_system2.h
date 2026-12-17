#pragma once
#include "gowc/types.h"
#include "gow1/game/level_system.h"

namespace gowc::mem { struct Heap; }
namespace gowc::engine { struct ObjClass; }

namespace gowc::game {

enum : u32 {
    kSlot2Pending = 1,
    kSlot2Loading = 2,
    kSlot2Loaded = 4,
    kSlot2Started = 8,
};

enum : u32 {
    kLvl2Activate = 1,
    kLvl2ActivateStep = 2,
    kLvl2Load = 3,
    kLvl2LoadPump = 4,
    kLvl2UnloadZone = 5,
    kLvl2UnloadZoneStep = 6,
    kLvl2LoadZone = 7,
    kLvl2LoadZonePump = 8,
    kLvl2UnloadArea = 9,
    kLvl2LoadArea = 10,
    kLvl2LoadAreaPump = 11,
    kLvl2UnloadHero = 12,
    kLvl2LoadHero = 13,
    kLvl2LoadHeroPump = 14,
    kLvl2UnloadItem = 15,
    kLvl2LoadItem = 16,
    kLvl2LoadItemPump = 17,
    kLvl2Start = 18,
    kLvl2Named = 19,          // 0xcb14c
    kLvl2NamedOn = 20,        // 0xcb14c
    kLvl2LoadShell = 21,
    kLvl2LoadShellPump = 22,
    kLvl2LoadSavePt = 23,
    kLvl2LoadSavePtPump = 24,
    kLvl2Call = 25,
    kLvl2Tell = 26,
};

struct AreaSlot2 {
    char name[0x14];                // 0x00
    bep<engine::ObjClass> level;    // 0x14
    be<u32> flags;                  // 0x18
};
GOWC_SIZE(AreaSlot2, 0x1c);

struct LevelSlot2 {
    char name[0x14];                // 0x00
    bep<engine::ObjClass> level;    // 0x14
    be<u32> _18;                    // 0x18
    be<u16> area_count;             // 0x1c
    u8 _1e[2];
    be<s32> arg;                    // 0x20
    be<u32> flags;                  // 0x24
};
GOWC_SIZE(LevelSlot2, 0x28);

struct NamedSlot2 {
    char name[0x14];                // 0x00
    bep<engine::ObjClass> level;    // 0x14
    be<s32> arg;                    // 0x18
    be<u32> flags;                  // 0x1c
};
GOWC_SIZE(NamedSlot2, 0x20);

struct LevelSystem2 {
    bep<AreaSlot2> areas[16];       // 0x000
    be<s32> head;                   // 0x040
    be<s32> count;                  // 0x044
    be<s32> _048;                   // 0x048
    LevelCommand queue[32];         // 0x04c
    bep<NamedSlot2> zone;           // 0x44c
    bep<engine::ObjClass> hero_level;   // 0x450
    bep<LevelSlot2> levels[2];      // 0x454
    bep<engine::ObjClass> perm;     // 0x45c
    bep<NamedSlot2> items[6];       // 0x460
    be<u32> savept_loaded;          // 0x478
    be<u32> cancel;                 // 0x47c
    be<s32> current;                // 0x480
    be<u32> prefilling;             // 0x484
    be<u32> _488;                   // 0x488
    be<u32> shell_loaded;           // 0x48c
    be<u32> hero_restore;           // 0x490
    u8 _494[4];
    u8 hero_saved[0x538 - 0x498];   // 0x498
    bep<HeroSlot> hero;             // 0x538
    u8 _53c[4];
    bep<mem::Heap> levels_heap;     // 0x540
    bep<mem::Heap> hero_heap;       // 0x544
    bep<mem::Heap> upgrade_heap;    // 0x548
    be<u32> paused;                 // 0x54c
    be<u32> command;                // 0x550
    bfn<void(s32 slot, s32 arg)> on_level;   // 0x554
    be<s32> wait;                   // 0x558
    bep<u8> icon;                   // 0x55c
    u8 _560[0x56c - 0x560];
    be<s32> language;               // 0x56c
};
GOWC_OFFSET(LevelSystem2, queue, 0x4c);
GOWC_OFFSET(LevelSystem2, zone, 0x44c);
GOWC_OFFSET(LevelSystem2, levels, 0x454);
GOWC_OFFSET(LevelSystem2, perm, 0x45c);
GOWC_OFFSET(LevelSystem2, items, 0x460);
GOWC_OFFSET(LevelSystem2, current, 0x480);
GOWC_OFFSET(LevelSystem2, prefilling, 0x484);
GOWC_OFFSET(LevelSystem2, shell_loaded, 0x48c);
GOWC_OFFSET(LevelSystem2, hero_restore, 0x490);
GOWC_OFFSET(LevelSystem2, hero_saved, 0x498);
GOWC_OFFSET(LevelSystem2, hero, 0x538);
GOWC_OFFSET(LevelSystem2, paused, 0x54c);
GOWC_OFFSET(LevelSystem2, on_level, 0x554);
GOWC_OFFSET(LevelSystem2, icon, 0x55c);
GOWC_OFFSET(LevelSystem2, language, 0x56c);
GOWC_SIZE(LevelSystem2, 0x570);

LevelSystem2& level_system2();   // 0x5761f8

void level_queue_frame2();       // 0x4227c
void level_post2(u32 kind, s32 slot, s32 arg, const char* name);   // 0x3eee0
void level_item_load2(const char* name, s32 slot, s32 arg);   // 0x40964
void level_queue_drop2(s32 a, s32 b, s32 c);                       // 0x3dfcc
void hero_load2(s32 n);                                            // 0x40dd0
void level_load_cancel_except2(const char* a, const char* b);      // 0x3f4c4
void level_zone_load2(const char* name, s32 slot);                 // 0x3f2f0
void hero_level_ready2(u32 restore);                               // 0x40548
void level_checkpoint_restart2(const char* name);                   // 0x3f640
void level_zone_release2();                                        // 0x3f12c
void level_slot_reactivate2(s32 slot);                             // 0x403a0
void level_zone_enter2();                                          // 0x41290

}
