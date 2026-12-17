#pragma once
#include "gowc/types.h"

namespace gowc::engine {

void* current_frame();                                       // 0x1b6ae8
void* top_frame();                                          // 0x1b69fc
u32 frame_find(void* frame, const char* name);              // 0x1b6fac
u32 frame_find_hash(void* frame, u32 hash);                 // 0x1b6c54
bool frame_has(void* frame, const char* name);              // 0x1b6fe0
void frame_set(void* frame, const char* name, u32 value);   // 0x1b70a4
u32 frame_get(void* frame, const char* name);               // 0x1b70d8
void* find_named(const char* name);                         // 0x1bdde0
s32 find_named_s(const char* name, u32* found);             // 0x1bdbb0
struct Vec4;
Vec4* waypoint_point(Vec4* out, const u8* wp, u16 i);         // 0x1d14e4
void* waypoint_find(const char* name);                       // 0x1d0f40
void* find_hashed(u32 hash);                                // 0x1bdcf0
void frame_remove(void* frame, const char* name);            // 0x1b6e40
void frame_remove_hash(void* frame, u32 hash);               // 0x1b6cbc
u32 frame_register(void* frame, const char* name, u32 value);   // 0x1b6db0
u32 frame_register_hash(void* frame, u32 hash, u32 value);       // 0x1b6d20
void* c24_hashed_find_or_make(u32 hash);                       // 0x1b2a20
u32 level_find(u8* level, const char* name);                 // 0x1cedc4
u32 level_find_hash(u8* level, u32 hash);                    // 0x1cecec
s32 level_find_s(u8* level, const char* name, u32* found);   // 0x1cee9c
bool level_forget(u8* level, const char* name);              // 0x1cefd4

}
