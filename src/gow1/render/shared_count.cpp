#include "gow1/render/shared_count.h"

#include "gow1/mem/heap.h"
#include "sdk/libc/cxxrt.h"

namespace gowc::render {

namespace {

struct PolyVt {
    void (*dtor)(void* self);
    void (*destroy)(void* self);
};
struct Poly {
    bep<const PolyVt> vt;
};

}

// @gow1 003b60c0 @gow2 003c01b8
void shared_release_out(SharedCount* pn) { shared_release(pn); }
// @gow1 00408440 @gow2 003e3650
void shared_count_destruct(bep<SharedCount>* pn) {
    if (SharedCount* c = pn->get()) shared_release(c);
}
// @gow1 003ae218 @gow2 003b8fe0
static void base_dtor(SharedCount* c) { c->vt = &g_shared_count_base_vt; }
// @gow1 003ae1e8 @gow2 003b8fb0
static void base_destroy_self(SharedCount* c) {
    c->vt = &g_shared_count_base_vt;
    mem::free_checked(c);
}
static void base_dispose(SharedCount*) { sdk::pure_virtual_called(); }
// @gow1 003ae190 @gow2 003b8ea8 @gow1 00011d08 @gow1 0021f620 @gow2 00181018
static void base_destroy(SharedCount* c) {
    if (c) c->vt->destroy_self(c);
}
static void* base_get_deleter(SharedCount*) { sdk::pure_virtual_called(); }
const SharedCountVt g_shared_count_base_vt = {   // @gow1 004d7de0 @gow2 00512e48
    base_dtor, base_destroy_self, base_dispose, base_destroy, base_get_deleter};

// @gow1 00419a08 @gow2 003f6090
static void ptr_dtor(SharedCount* c) { c->vt = &g_shared_count_base_vt; }
// @gow1 004199d8 @gow2 003f6060
static void ptr_destroy_self(SharedCount* c) {
    c->vt = &g_shared_count_base_vt;
    mem::free_checked(c);
}
// @gow1 00419988 @gow2 003f6010
static void ptr_dispose(SharedCount* c) {
    auto* o = static_cast<Poly*>(static_cast<SharedCountPtr*>(c)->px.get());
    if (o) o->vt->destroy(o);
}
// @gow1 004198e8 @gow2 003f5f70
static void* ptr_get_deleter(SharedCount*) { return nullptr; }
const SharedCountVt g_shared_count_ptr_vt = {   // @gow1 004d9910 @gow2 00514628
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 0041b0d8 @gow2 0046a010 @gow1 0041b0e4 @gow2 0046a01c @gow1 0041b114 @gow2 0046a04c @gow1 0041b0d0 @gow2 0046a008
const SharedCountVt g_shared_count_ptr_vt2 = {   // @gow1 004d9958 @gow2 00518618
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 003c6620 @gow2 003cfc90 @gow1 003c662c @gow2 003cfc9c @gow1 003c665c @gow2 003cfccc @gow1 003c6618 @gow2 003cfc88
const SharedCountVt g_shared_count_ptr_vt3 = {   // @gow1 004d81f8 @gow2 005130a0
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 003b61e8 @gow2 003c0500 @gow1 003b61b8 @gow2 003c02b0 @gow1 003b61f4 @gow2 003c050c @gow1 003b61b0 @gow2 003c02a8
const SharedCountVt g_shared_count_ptr_vt4 = {   // @gow1 004d7fa0 @gow2 00512fb0
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 003c4a2c @gow2 003da148 @gow2 003da40c @gow2 003ce098 @gow1 003c4a38 @gow2 003da154 @gow2 003da3dc @gow2 003ce0a4 @gow1 003c4a68 @gow2 003da184 @gow2 003da418 @gow2 003ce0d4 @gow1 003c4a24 @gow2 003da140 @gow2 003da3d4 @gow2 003ce078 @gow2 003ce090
const SharedCountVt g_shared_count_ptr_vt5 = {   // @gow1 004d81c8 @gow2 00513070
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 003d07c8 @gow1 003d07d4 @gow1 003d0804 @gow1 003d07c0
const SharedCountVt g_shared_count_ptr_vt6 = {   // @gow1 004d8310 @gow2 00513138
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};
// @gow1 003ae224 @gow2 003b8fec @gow1 003ae724 @gow2 003b94ec @gow1 003ae754 @gow2 003b951c @gow1 003ae1e0 @gow2 003b8ef8
const SharedCountVt g_shared_count_ptr_vt7 = {   // @gow1 004d7dc0 @gow2 00512e28
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 003c82b8 @gow1 003c8288 @gow1 003c82c4 @gow1 003c8280
const SharedCountVt g_shared_count_ptr_vt8 = {   // @gow1 004d82a0 @gow2 00513268
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 003c9994 @gow2 003d3328 @gow1 003c9ae8 @gow2 003d3478 @gow1 003c9b18 @gow2 003d34a8 @gow1 003c998c @gow2 003d3320
const SharedCountVt g_shared_count_ptr_vt9 = {   // @gow1 004d82f0
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 004086e0 @gow2 003e39a0 @gow2 003e39dc @gow2 003e3a18 @gow1 004086b0 @gow2 003e3970 @gow2 003e39ac @gow2 003e39e8 @gow1 00408660 @gow1 00408548
const SharedCountVt g_shared_count_eval_float_vt = {   // @gow1 004d94b0 @gow2 00514190
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};
// @gow1 004085d4 @gow2 003e37f4 @gow1 004086ec @gow2 003e3a24 @gow1 00408610 @gow2 003e3830 @gow2 003e3880 @gow2 003e38d0 @gow2 003e3920 @gow1 00435558 @gow1 00408540
const SharedCountVt g_shared_count_eval_bool_vt = {   // @gow1 004d9490 @gow2 00514170
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};
// @gow1 003d08b4 @gow1 003d0998 @gow1 003d093c @gow1 003d0854
const SharedCountVt g_shared_count_eval_vector_vt = {   // @gow1 004d8380 @gow2 00514128
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};
// @gow1 003d098c @gow1 003d09c8 @gow1 003d085c @gow1 003d08ac
const SharedCountVt g_shared_count_eval_color_vt = {   // @gow1 004d8360 @gow2 005141b0
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 00401378 @gow1 00401384 @gow1 00401320 @gow1 00401370
const SharedCountVt g_shared_count_tag_vt = {   // @gow1 004d85e8 @gow2 00514790
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};
// @gow1 0040143c @gow2 003e04e8 @gow1 0040140c @gow2 003e04b8 @gow1 004013bc @gow2 003e0468 @gow1 004013b4 @gow2 003e0460
const SharedCountVt g_shared_count_type_vt = {   // @gow1 004d8618 @gow2 00513380
    ptr_dtor, ptr_destroy_self, ptr_dispose, base_destroy, ptr_get_deleter};

// @gow1 0010aa8c @gow2 001f1c74
void boost_throw_exception(const void*) {}

SharedCountPtr* shared_count_new(void* px, const SharedCountVt* vt) {
    auto* c = static_cast<SharedCountPtr*>(mem::alloc(sizeof(SharedCountPtr)));
    c->vt = &g_shared_count_base_vt;
    c->vt = vt;
    c->px = px;
    c->weak_count = 1;
    c->use_count = 1;
    return c;
}

}
