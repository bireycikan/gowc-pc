#pragma once
#include "gow1/scream/scream.h"
#include "sdk/ps3_api.h"

namespace gowc::snd {

s32 acquire_tick_lock(s32 wait);           // 0x3dfcc0
s32 join_thread(u64 thread_id);            // 0x3dfd10
void mutex_unlock(s32 i);                  // 0x3dfd30
void mutex_lock(s32 i);                    // 0x3dfd68
s32 mutex_trylock(s32 i);                  // 0x3dfda8
void mutex_destroy(s32 i);                 // 0x3dfe10
s32 mutex_create(const char* name);        // 0x3dfec0
u64 current_thread_id();                   // 0x3dfff0
u64 create_thread(const char* name, sys_ppu_thread_entry entry, s32 priority, u32 stack_size);   // 0x3e0030
s32 file_read(s32 fd, void* buf, u32 size);   // 0x3e0080
s32 file_seek(s32 fd, s64 offset, s32 whence);   // 0x3e00d0
s32 file_open(const char* path, s32 flags);   // 0x3e0120

}
