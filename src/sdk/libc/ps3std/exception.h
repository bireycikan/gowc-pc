#pragma once
#include "gowc/types.h"

namespace gowc::ps3std {

struct exception;

struct ExceptionVt {
    void (*dtor)(exception* self);                // 0x00
    void (*deleting_dtor)(exception* self);       // 0x04
    const char* (*what)(const exception* self);   // 0x08
    void (*doraise)(const exception* self);       // 0x0c
};

struct exception {
    bep<const ExceptionVt> vt;   // 0x00
};
GOWC_SIZE(exception, 4);

extern const ExceptionVt g_exception_vt;

void exception_construct(exception* self);
void exception_destruct(exception* self);
void exception_delete(exception* self);
const char* exception_what(const exception* self);
void exception_doraise(const exception* self);

using raise_handler = void (*)(const exception* e);
raise_handler set_raise_handler(raise_handler h);

[[noreturn]] void raise(const exception* e);
[[noreturn]] void throw_(const exception* e);
[[noreturn]] void throw_fatal(const char* what);

[[noreturn]] void throw_length_error(const char* what);
[[noreturn]] void throw_out_of_range(const char* what);
[[noreturn]] void throw_bad_alloc();
[[noreturn]] void xlen();
[[noreturn]] void xran();

}
