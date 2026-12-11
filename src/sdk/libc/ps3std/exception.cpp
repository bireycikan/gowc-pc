#include "sdk/libc/ps3std/exception.h"

#include "gowc/arena.h"
#include "sdk/libc/ps3std/alloc.h"

namespace gowc::ps3std {

static raise_handler g_raise_handler;

// @lib gow1 00333e70 exception @lib gow2 00382c28 exception
// @lib gow1 00333e7c exception @lib gow2 00382c34 exception
void exception_destruct(exception* self) {
    self->vt = &g_exception_vt;
}

// @lib gow1 00333e40 exception @lib gow2 00382bf8 exception
void exception_delete(exception* self) {
    self->vt = &g_exception_vt;
    op_delete(self);
}

// @lib gow1 00333da0 exception @lib gow2 0003df80 exception
const char* exception_what(const exception*) {
    return "";
}

// @lib gow1 00333da8 exception @lib gow2 00382b60 exception
void exception_doraise(const exception*) {}

void exception_construct(exception* self) {
    self->vt = &g_exception_vt;
}

const ExceptionVt g_exception_vt = {
    exception_destruct, exception_delete, exception_what, exception_doraise,
};

extern const ExceptionVt g_bad_weak_ptr_vt;
namespace {
// @lib gow1 003ac60c tr1 @lib gow2 003b706c tr1
void bad_weak_ptr_destruct(exception* self) {
    self->vt = &g_bad_weak_ptr_vt;
    exception_destruct(self);
}
// @lib gow1 003ac5c8 tr1 @lib gow2 003b7028 tr1
void bad_weak_ptr_delete(exception* self) {
    bad_weak_ptr_destruct(self);
    op_delete(self);
}
// @lib gow1 003ac568 tr1
const char* bad_weak_ptr_what(const exception*) { return "tr1::bad_weak_ptr"; }
}

const ExceptionVt g_bad_weak_ptr_vt = {
    bad_weak_ptr_destruct, bad_weak_ptr_delete, bad_weak_ptr_what, exception_doraise,
};

// @lib gow1 00333d8c exception @lib gow2 00382b44 exception
raise_handler set_raise_handler(raise_handler h) {
    raise_handler old = g_raise_handler;
    g_raise_handler = h;
    return old;
}

// @lib gow1 0033a4dc _Throw @lib gow2 00389294 _Throw
void throw_fatal(const char* what) {
    fatal("exception: %s", what ? what : "unknown");
}

// @lib gow1 0033a554 _Throw @lib gow2 0038930c _Throw
void throw_(const exception* e) {
    throw_fatal(e->vt->what(e));
}

// @lib gow1 00333dac exception @lib gow2 00382b64 exception
void raise(const exception* e) {
    if (g_raise_handler) g_raise_handler(e);
    e->vt->doraise(e);
    throw_(e);
}

void throw_length_error(const char* what) {
    throw_fatal(what);
}

void throw_out_of_range(const char* what) {
    throw_fatal(what);
}

void throw_bad_alloc() {
    throw_fatal("bad allocation");
}

// @lib gow1 0033972c basic_string @lib gow2 003884e4 basic_string
void xlen() {
    throw_length_error("string too long");
}

// @lib gow1 00339e04 basic_string @lib gow2 00388bbc basic_string
void xran() {
    throw_out_of_range("invalid string position");
}

}
