#pragma once
#include "gowc/types.h"
#include "sdk/libc/ps3std/exception.h"
#include "sdk/libc/ps3std/string.h"

namespace gowc::assets {

struct StdError {
    ps3std::exception base;   // 0x00
    ps3std::string msg;       // 0x04
};
GOWC_OFFSET(StdError, msg, 0x04);
GOWC_SIZE(StdError, 0x20);

extern const ps3std::ExceptionVt g_logic_error_vt;
extern const ps3std::ExceptionVt g_runtime_error_vt;

void std_error_construct(StdError* self, const ps3std::ExceptionVt* vt, const ps3std::string& message);
void logic_error_destruct(StdError* self);
void logic_error_delete(StdError* self);
void runtime_error_destruct(StdError* self);
void runtime_error_delete(StdError* self);
const char* std_error_what(const StdError* self);
void std_error_doraise(const StdError* self);

extern const ps3std::ExceptionVt g_length_error_vt;
void length_error_destruct(StdError* self);
void length_error_delete(StdError* self);
ps3std::string* string_replace(ps3std::string* s, u32 off, u32 n0, const char* ptr, u32 count);
void string_construct_cstr(ps3std::string* s, const char* text);
[[noreturn]] void vector_xlen();
extern const ps3std::ExceptionVt g_out_of_range_vt;
extern const ps3std::ExceptionVt g_bad_alloc_vt;
void out_of_range_destruct(StdError* self);
void out_of_range_delete(StdError* self);
void bad_alloc_destruct(ps3std::exception* self);
void bad_alloc_delete(ps3std::exception* self);
const char* bad_alloc_what(const ps3std::exception* self);

void string_tidy(ps3std::string* s, bool built, u32 newsize);
bool string_grow(ps3std::string* s, u32 newsize, bool trim);
ps3std::string* string_assign(ps3std::string* s, const ps3std::string* right, u32 roff, u32 count);

extern const ps3std::ExceptionVt g_invalid_argument_vt;
void invalid_argument_destruct(StdError* self);
void invalid_argument_delete(StdError* self);
void throw_invalid_argument(const char* message);

void throw_logic_error(const char* message);

void regex_critical_failure(const char* expr);

}
