#pragma once
#include "gowc/types.h"
#include "sdk/sysutil/savedata.h"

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
GOWC_SIZE(SaveManager, 0x34);

struct SaveStatus {
    be<s32> _0;   // 0x505730
    be<s32> _4;   // 0x505734
    be<s32> _8;   // 0x505738
    be<s32> _c;   // 0x50573c
};
GOWC_SIZE(SaveStatus, 0x10);

extern u8 g_save_data_buffer[0x14000];
extern u8 g_save_master[0x44];
extern SaveFile g_save_files[6];
extern SaveManager g_save_manager;
extern SaveStatus g_save_status;
extern be<s32> g_save_slot_wanted;
u32 save_status_reset();
s32 save_check_slots();
void save_apply_options(u32 options);
s32 save_auto_load_step();
s32 save_auto_load_start(SaveManager* m);
void save_set_result(SaveManager* m, s32 ret);
void save_auto_load_stat(CellSaveDataCBResult* cb, CellSaveDataStatGet* get, CellSaveDataStatSet* set);
void save_auto_load_file(CellSaveDataCBResult* cb, CellSaveDataFileGet* get, CellSaveDataFileSet* set);

}

namespace gowc::savedata {

constexpr u32 kSlotMagic = 0xcafebad1;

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
extern SaveScreens g_save_screens;

struct SaveScreenTimer {
    be<f32> wait;            // +0x00
    SaveSlotRecord backup;   // +0x04
};
GOWC_SIZE(SaveScreenTimer, 0x14);
extern SaveScreenTimer g_save_timer;

struct SaveClock {
    be<s64> now;             // +0x00
    u8 exists;               // +0x08
    u8 _pad[7];
};
GOWC_SIZE(SaveClock, 0x10);
extern SaveClock g_save_clock;

s64 save_file_mtime(s32 i);
void save_data_checksum_set();
u32 save_data_checksum_ok();
void save_screens_done();
u32 save_screens_begin(u32 pick_slot);
void save_slot_describe(s32 slot);
s32 save_master_check();
s32 save_start_check();
s32 save_screen_step();
s32 load_screen_step();

void save_dump_list(const void* list_get);
s32 save_auto_save_start(game::SaveManager* m);
s32 save_auto_recreate_start(game::SaveManager* m);

void save_dialog_notice_other_user(be<s32>* answer);
s32 save_dialog_no_space(s32 need_kb);
void save_dialog_retry_load(be<s32>* answer);

}
