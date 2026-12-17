#pragma once
#include "engine/mem/heap.h"

namespace gowc::mem {
bool heap_watch_on();
void heap_watch_alloc(void* user, u32 size);
void heap_watch_free(void* user);
bool heap_watch_check(const char* where);
void heap_watch_frame();
void heap_watch_tag(void* user, u32 size, u32 tag);
void heap_watch_untag(void* user);
void heap_watch_mark(u64 key, u32 info);
void heap_watch_unmark(u64 key);
bool heap_watch_marked(u64 key, const char* what);
void heap_watch_stack(const char* what);
void heap_watch_hw(u32 ps3_addr);
void heap_watch_claim(u32 lo, u32 hi, const char* what);
bool bp_watch_on();
void bp_watch_alloc(void* user, u32 size);
void bp_watch_free(void* user);
void bp_watch_dump(const char* why);
}
