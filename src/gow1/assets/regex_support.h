#pragma once
#include "gow1/assets/std_error.h"

namespace gowc::assets {

struct MemBlockNode {
    bep<MemBlockNode> next;
};
struct MemBlockCache {
    bep<MemBlockNode> next;     // 0x00
    be<u32> cached_blocks;      // 0x04
};
GOWC_SIZE(MemBlockCache, 8);
extern MemBlockCache g_mem_block_cache;

void* get_mem_block();
void put_mem_block(void* p);

struct RegexError : StdError {
    be<s32> code;       // 0x20
    be<s32> position;   // 0x24
};
GOWC_SIZE(RegexError, 0x28);
extern const ps3std::ExceptionVt g_regex_error_vt;

void regex_error_construct(RegexError* self, const ps3std::string* s, s32 code, s32 position);
void regex_error_construct(RegexError* self, s32 code);
void regex_error_destruct(RegexError* self);
void regex_error_delete(RegexError* self);
void raise_runtime_error(const StdError* ex);

const char* get_default_syntax(u8 n);
const char* get_default_error_string(s32 n);
bool is_combining_implementation(u16 c);

}
