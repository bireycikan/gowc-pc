#include "gow1/assets/std_error.h"

#include <memory>
#include <new>

#include "gow1/mem/heap.h"
#include "gow1/render/shared_count.h"

namespace gowc::assets {

// @gow1 00370790 @gow2 003b8f00
void string_tidy(ps3std::string* s, bool built, u32 newsize) { s->tidy(built, newsize); }

// @gow1 00371054 @gow2 003c02e0
bool string_grow(ps3std::string* s, u32 newsize, bool trim) { return s->grow(newsize, trim); }

// @gow1 003713ac @gow2 003b96d8
ps3std::string* string_assign(ps3std::string* s, const ps3std::string* right, u32 roff, u32 count) {
    return &s->assign(*right, roff, count);
}

void std_error_construct(StdError* self, const ps3std::ExceptionVt* vt, const ps3std::string& message) {
    ps3std::exception_construct(&self->base);
    self->base.vt = vt;
    new (&self->msg) ps3std::string(message);
}

// @gow1 00371300 @gow2 003b7db4 @gow1 0040bc48 @gow2 003e8218
void logic_error_destruct(StdError* self) {
    self->base.vt = &g_logic_error_vt;
    std::destroy_at(&self->msg);
    ps3std::exception_destruct(&self->base);
}

// @gow1 00372d10 @gow2 003b7d30
void logic_error_delete(StdError* self) {
    logic_error_destruct(self);
    mem::free_checked(self);
}

// @gow1 00406d30 @gow2 003e82d4
void runtime_error_destruct(StdError* self) {
    self->base.vt = &g_runtime_error_vt;
    std::destroy_at(&self->msg);
    ps3std::exception_destruct(&self->base);
}

// @gow1 00406cac @gow2 003e8270
void runtime_error_delete(StdError* self) {
    runtime_error_destruct(self);
    mem::free_checked(self);
}

// @gow1 0040ca70 @gow2 003e90f8
void invalid_argument_destruct(StdError* self) {
    self->base.vt = &g_invalid_argument_vt;
    logic_error_destruct(self);
}

// @gow1 0040cad0 @gow2 003e9158
void invalid_argument_delete(StdError* self) {
    invalid_argument_destruct(self);
    mem::free_checked(self);
}

// @gow1 00370888 @gow2 003b7f18
void length_error_destruct(StdError* self) {
    self->base.vt = &g_length_error_vt;
    logic_error_destruct(self);
}

// @gow1 00371794 @gow2 003b8058
void length_error_delete(StdError* self) {
    length_error_destruct(self);
    mem::free_checked(self);
}

// @gow1 0036f9f0 @gow2 003e5910 @gow1 0042a0c0 @gow2 003f90d0
ps3std::string* string_replace(ps3std::string* s, u32 off, u32 n0, const char* ptr, u32 count) {
    return &s->replace(off, n0, ptr, count);
}

// @gow1 003ae910 @gow2 003b9ac0
void string_construct_cstr(ps3std::string* s, const char* text) { new (s) ps3std::string(text); }

// @gow1 003c3f70 @gow2 003db0f8 @gow1 003c6250 @gow2 003cf8c0 @gow1 003c6fb8 @gow2 003d0628 @gow1 003c94f0 @gow2 003d2a58 @gow1 003ff7f8 @gow2 00400348 @gow1 00401448 @gow2 003e04f8
// @gow1 004020f0 @gow2 003e11a0 @gow1 00435070 @gow2 0047dca0 @gow1 004314bc @gow2 0047a0ec @gow1 00431688 @gow2 0047a2b8 @gow1 00382870 @gow2 0041a348
// @gow1 003faac0 @gow2 003dbba8 @gow1 00404808 @gow2 00466538
void vector_xlen() { ps3std::throw_length_error("vector<T> too long"); }

// @gow1 003ae098 @gow2 003b8db0
void out_of_range_destruct(StdError* self) {
    self->base.vt = &g_out_of_range_vt;
    logic_error_destruct(self);
}

// @gow1 003ad340 @gow2 003b7fcc
void out_of_range_delete(StdError* self) {
    out_of_range_destruct(self);
    mem::free_checked(self);
}

// @gow1 003ae298 @gow2 003b9060
void bad_alloc_destruct(ps3std::exception* self) {
    self->vt = &g_bad_alloc_vt;
    ps3std::exception_destruct(self);
}

// @gow1 003ae254 @gow2 003b901c
void bad_alloc_delete(ps3std::exception* self) {
    bad_alloc_destruct(self);
    mem::free_checked(self);
}

// @gow1 003ae188 @gow2 003b8ea0
const char* bad_alloc_what(const ps3std::exception*) { return "bad allocation"; }

// @gow1 00370770 @gow2 003b6fcc @gow1 004062a8 @gow2 003e7990
const char* std_error_what(const StdError* self) {
    return self->msg.c_str();
}

// @gow1 00370864 @gow1 00370840 @gow1 00446b5c @gow2 0048bedc @gow1 00406378 @gow1 0040a4bc @gow2 003e6a4c @gow2 003e6a70 @gow1 003ac63c @gow2 003b709c @gow2 003b70c0 @gow2 003b70e4 @gow1 003ae230 @gow2 003b8ff8
void std_error_doraise(const StdError* self) {
    ps3std::throw_(&self->base);
}

#define GOWC_STD_ERROR_VT(dtor, del)                                                      {reinterpret_cast<void (*)(ps3std::exception*)>(dtor),                                 reinterpret_cast<void (*)(ps3std::exception*)>(del),                                  reinterpret_cast<const char* (*)(const ps3std::exception*)>(std_error_what),          reinterpret_cast<void (*)(const ps3std::exception*)>(std_error_doraise)}

const ps3std::ExceptionVt g_length_error_vt = GOWC_STD_ERROR_VT(length_error_destruct, length_error_delete);   // @gow1 004d39f0 @gow2 00512d58
const ps3std::ExceptionVt g_logic_error_vt = GOWC_STD_ERROR_VT(logic_error_destruct, logic_error_delete);   // @gow1 004d3a08 @gow2 00512d40
const ps3std::ExceptionVt g_runtime_error_vt = GOWC_STD_ERROR_VT(runtime_error_destruct, runtime_error_delete);   // @gow1 004d8698 @gow2 00514508
const ps3std::ExceptionVt g_invalid_argument_vt = GOWC_STD_ERROR_VT(invalid_argument_destruct, invalid_argument_delete);   // @gow1 004d9708 @gow2 00514408
const ps3std::ExceptionVt g_out_of_range_vt = GOWC_STD_ERROR_VT(out_of_range_destruct, out_of_range_delete);   // @gow1 004d7cf0 @gow2 00512d28
const ps3std::ExceptionVt g_bad_alloc_vt = {   // @gow1 004d7e00 @gow2 00512e68
    bad_alloc_destruct, bad_alloc_delete, bad_alloc_what,
    reinterpret_cast<void (*)(const ps3std::exception*)>(std_error_doraise)};

namespace {
struct StackError {
    alignas(StdError) u8 storage[sizeof(StdError)];
    StdError* get() { return reinterpret_cast<StdError*>(storage); }
};
}

void throw_logic_error(const char* message) {
    ps3std::string s(message);
    StackError e;
    std_error_construct(e.get(), &g_logic_error_vt, s);
    render::boost_throw_exception(e.get());
    logic_error_destruct(e.get());
}

void regex_critical_failure(const char* expr) {
    ps3std::string s("Error: critical regex++ failure in: ");
    s.append(expr);
    StackError e;
    std_error_construct(e.get(), &g_runtime_error_vt, s);
    render::boost_throw_exception(e.get());
    runtime_error_destruct(e.get());
}

void throw_invalid_argument(const char* message) {
    ps3std::string s(message);
    StackError e;
    std_error_construct(e.get(), &g_logic_error_vt, s);
    e.get()->base.vt = &g_invalid_argument_vt;
    render::boost_throw_exception(e.get());
    invalid_argument_destruct(e.get());
}

// @gow1 00431438 @gow2 0047a068
void length_error_construct(StdError* self, const ps3std::string* message) {
    self->base.vt = &g_logic_error_vt;
    string_tidy(&self->msg, false, 0);
    string_assign(&self->msg, message, 0, 0xffffffffu);
    self->base.vt = &g_length_error_vt;
}

struct ListSize {
    u8 alloc[4];      // 0x00
    bep<void> head;   // 0x04
    be<u32> size;     // 0x08
};

// @gow1 00431584 @gow2 0047a1b4
void list24_incsize(ListSize* list, u32 n) {
    if (0x0aaaaaaau - u32(list->size) < n) ps3std::throw_length_error("list<T> too long");
    list->size = u32(list->size) + n;
}

// @gow1 00433d18 @gow2 0047c948
void out_of_range_construct(StdError* self, const ps3std::string* message) {
    self->base.vt = &g_logic_error_vt;
    string_tidy(&self->msg, false, 0);
    string_assign(&self->msg, message, 0, 0xffffffffu);
    self->base.vt = &g_out_of_range_vt;
}

}
