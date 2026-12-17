#pragma once
#include "gowc/types.h"

namespace gowc::sdk {

void libc_init();
void* malloc(u32 size);
void* memalign(u32 align, u32 size);
void* calloc(u32 n, u32 size);
void* realloc(void* p, u32 size);
void free(void* p);

s32 rand();

s32 strnicmp(const char* a, const char* b, u32 n);
s32 stricmp(const char* a, const char* b);   // 0x3243d8

}
