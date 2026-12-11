#pragma once
#include "gowc/types.h"

namespace gowc::engine {

void* current_frame();
void* top_frame();
u32 frame_find(void* frame, const char* name);
u32 frame_find_hash(void* frame, u32 hash);
bool frame_has(void* frame, const char* name);
void frame_set(void* frame, const char* name, u32 value);
u32 frame_get(void* frame, const char* name);
void* find_named(const char* name);
s32 find_named_s(const char* name, u32* found);
struct Vec4;
Vec4* waypoint_point(Vec4* out, const u8* wp, u16 i);
void* waypoint_find(const char* name);
void* find_hashed(u32 hash);
void frame_remove(void* frame, const char* name);
void frame_remove_hash(void* frame, u32 hash);
u32 frame_register(void* frame, const char* name, u32 value);
u32 frame_register_hash(void* frame, u32 hash, u32 value);
void* c24_hashed_find_or_make(u32 hash);
u32 level_find(u8* level, const char* name);
u32 level_find_hash(u8* level, u32 hash);
s32 level_find_s(u8* level, const char* name, u32* found);
bool level_forget(u8* level, const char* name);

}
