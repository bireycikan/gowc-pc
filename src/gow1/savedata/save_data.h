#pragma once
#include "gowc/types.h"
#include "sdk/savedata.h"

namespace gowc::game {

struct SaveFile {
    bep<const char> name;    // +0x00
    bep<u8> buffer;          // +0x04
    be<u32> size;            // +0x08
    be<u32> kind;            // +0x0c
    be<s64> mtime;           // +0x10
};
GOWC_SIZE(SaveFile, 0x18);

struct SaveManager {
    bep<SaveFile> files;     // +0x00
    be<u32> file_count;      // +0x04
    be<u32> thread_state;    // +0x08
    be<u32> result;          // +0x0c
    be<u32> sdk_result;      // +0x10
    be<s32> slot;            // +0x14
    be<u32> file_cursor;     // +0x18
    be<u32> files_ok;        // +0x1c
    be<u32> files_bad;       // +0x20
    be<s32> need_kb;         // +0x24
    u8 bound_elsewhere;      // +0x28
    u8 _pad_29[3];
    be<u32> no_space_notice; // +0x2c
    be<u32> bound_notice;    // +0x30
};
GOWC_SIZE(SaveManager, 0x34);   // 0x53b1bc

struct SaveStatus {
    be<s32> _0;   // 0x505730
    be<s32> _4;   // 0x505734
    be<s32> _8;   // 0x505738
    be<s32> _c;   // 0x50573c
};
GOWC_SIZE(SaveStatus, 0x10);

extern u8 g_save_data_buffer[0x14000];   // 0x54c840
extern u8 g_save_master[0x44];           // 0x53b588
extern SaveFile g_save_files[6];         // 0x52ce48
extern SaveManager g_save_manager;       // 0x53b188
extern SaveStatus g_save_status;         // 0x505730
extern be<s32> g_save_slot_wanted;       // 0x505740
u32 save_status_reset();                 // 0xa84d4
s32 save_check_slots();                  // 0xa8c10
void save_apply_options(u32 options);    // 0xa8590
s32 save_auto_load_step();               // 0xa8de8
s32 save_auto_load_start(SaveManager* m);   // 0xfc6ec
void save_set_result(SaveManager* m, s32 ret);   // 0xfc6bc
void save_auto_load_stat(CellSaveDataCBResult* cb, CellSaveDataStatGet* get, CellSaveDataStatSet* set);   // 0xfd5ec
void save_auto_load_file(CellSaveDataCBResult* cb, CellSaveDataFileGet* get, CellSaveDataFileSet* set);   // 0xfcd38

}

namespace gowc::savedata {

constexpr u32 kSlotMagic = 0xcafebad1;   // 0x474678

struct SaveSlotRecord {
    be<s32> index;           // +0x00
    be<u32> magic;           // +0x04
    be<f32> play_time;       // +0x08
    be<s16> save_point;      // +0x0c
    u8 difficulty;           // +0x0e
    u8 _0f;
};
GOWC_SIZE(SaveSlotRecord, 0x10);

struct SaveMaster {
    SaveSlotRecord slots[4]; // +0x00
    be<u32> options;         // +0x40
};
GOWC_SIZE(SaveMaster, 0x44);
inline SaveMaster* master() { return reinterpret_cast<SaveMaster*>(game::g_save_master); }

struct SaveScreens {
    be<u32> busy;            // +0x000
    be<u32> pick_slot;       // +0x004
    char name[4][0x30];      // +0x008
    char date[4][0x30];      // +0x0c8
    char time[4][0x30];      // +0x188
    char detail[4][0x60];    // +0x248
};
GOWC_SIZE(SaveScreens, 0x3c8);
extern SaveScreens g_save_screens;   // 0x53b1c0

struct SaveScreenTimer {
    be<f32> wait;            // +0x00
    SaveSlotRecord backup;   // +0x04
};
GOWC_SIZE(SaveScreenTimer, 0x14);
extern SaveScreenTimer g_save_timer;   // 0x53b5f4

struct SaveClock {
    be<s64> now;             // +0x00
    u8 exists;               // +0x08
    u8 _pad[7];
};
GOWC_SIZE(SaveClock, 0x10);
extern SaveClock g_save_clock;   // 0x562570

s64 save_file_mtime(s32 i);                 // 0xa84f4
void save_data_checksum_set();              // 0xa85e4
u32 save_data_checksum_ok();                // 0xa861c
void save_screens_done();                   // 0xa86b0
u32 save_screens_begin(u32 pick_slot);      // 0xa86cc
void save_slot_describe(s32 slot);          // 0xa8720
s32 save_master_check();                    // 0xa8c88
s32 save_start_check();                     // 0xa9104
s32 save_screen_step();                     // 0xa9324
s32 load_screen_step();                     // 0xa9b40

void save_dump_list(const void* list_get);  // 0xfc760
s32 save_auto_save_start(game::SaveManager* m);       // 0xfc81c
s32 save_auto_recreate_start(game::SaveManager* m);   // 0xfc89c

void save_dialog_notice_other_user(be<s32>* answer);  // 0x102e4c
s32 save_dialog_no_space(s32 need_kb);                // 0x102f3c
void save_dialog_retry_load(be<s32>* answer);         // 0x1034a0

}
