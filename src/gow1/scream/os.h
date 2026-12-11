#pragma once
#include "gow1/scream/scream.h"
#include "sdk/ps3_api.h"

namespace gowc::snd {

s32 acquire_tick_lock(s32 wait);
s32 join_thread(u64 thread_id);
void mutex_unlock(s32 i);
void mutex_lock(s32 i);
s32 mutex_trylock(s32 i);
void mutex_destroy(s32 i);
s32 mutex_create(const char* name);
u64 current_thread_id();
u64 create_thread(const char* name, sys_ppu_thread_entry entry, s32 priority, u32 stack_size);
s32 file_read(s32 fd, void* buf, u32 size);
s32 file_seek(s32 fd, s64 offset, s32 whence);
s32 file_open(const char* path, s32 flags);

}
