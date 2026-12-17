#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct SharedCount;
struct SharedCountVt {
    void (*destruct)(SharedCount* self);   // 0x00
    void (*destroy_self)(SharedCount* self);   // 0x04
    void (*dispose)(SharedCount* self);    // 0x08
    void (*destroy)(SharedCount* self);    // 0x0c
    void* (*get_deleter)(SharedCount* self);   // 0x10
};

struct SharedCount {
    bep<const SharedCountVt> vt;   // +0x00
    be<s32> use_count;             // +0x04
    be<s32> weak_count;            // +0x08
};
GOWC_OFFSET(SharedCount, use_count, 0x04);
GOWC_OFFSET(SharedCount, weak_count, 0x08);
GOWC_SIZE(SharedCount, 0x0c);

struct SharedCountPtr : SharedCount {
    bep<void> px;                  // +0x0c
};
GOWC_SIZE(SharedCountPtr, 0x10);

extern const SharedCountVt g_shared_count_base_vt;   // 0x4d7de0
extern const SharedCountVt g_shared_count_ptr_vt;    // 0x4d9910
extern const SharedCountVt g_shared_count_ptr_vt2;   // 0x4d9958
extern const SharedCountVt g_shared_count_ptr_vt3;   // 0x4d81f8
extern const SharedCountVt g_shared_count_ptr_vt4;   // 0x4d7fa0
extern const SharedCountVt g_shared_count_ptr_vt5;   // 0x4d81c8
extern const SharedCountVt g_shared_count_ptr_vt6;   // 0x4d8310
extern const SharedCountVt g_shared_count_ptr_vt7;   // 0x4d7dc0
extern const SharedCountVt g_shared_count_ptr_vt8;   // 0x4d82a0
extern const SharedCountVt g_shared_count_ptr_vt9;   // 0x4d82f0
extern const SharedCountVt g_shared_count_tag_vt;    // 0x4d85e8
extern const SharedCountVt g_shared_count_type_vt;   // 0x4d8618
extern const SharedCountVt g_shared_count_eval_float_vt;    // 0x4d94b0
extern const SharedCountVt g_shared_count_eval_bool_vt;     // 0x4d9490
extern const SharedCountVt g_shared_count_eval_vector_vt;   // 0x4d8380
extern const SharedCountVt g_shared_count_eval_color_vt;    // 0x4d8360

SharedCountPtr* shared_count_new(void* px, const SharedCountVt* vt = &g_shared_count_ptr_vt);

void boost_throw_exception(const void* exception);

template <class T>
struct SharedPtr {
    bep<T> px;              // +0x00
    bep<SharedCount> pn;    // +0x04
};
static_assert(sizeof(SharedPtr<int>) == 8);
template <class T>
using WeakPtr = SharedPtr<T>;

inline s32 atomic_add(be<s32>* counter, s32 delta) {
    u32* raw = reinterpret_cast<u32*>(counter);
    u32 old_raw = __atomic_load_n(raw, __ATOMIC_SEQ_CST);
    for (;;) {
        s32 value = s32(bswap(old_raw)) + delta;
        u32 new_raw = bswap(u32(value));
        if (__atomic_compare_exchange_n(raw, &old_raw, new_raw, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST))
            return value;
    }
}

inline void shared_add_ref(SharedCount* pn) {
    atomic_add(&pn->use_count, 1);
}

inline void weak_release(SharedCount* pn) {
    if (atomic_add(&pn->weak_count, -1) == 0) pn->vt->destroy(pn);
}

inline void shared_release(SharedCount* pn) {
    if (atomic_add(&pn->use_count, -1) == 0) {
        pn->vt->dispose(pn);
        weak_release(pn);
    }
}

void shared_release_out(SharedCount* pn);   // 0x3b60c0
void shared_count_destruct(bep<SharedCount>* pn);   // 0x408440

inline bool shared_add_ref_lock(SharedCount* pn) {
    u32* raw = reinterpret_cast<u32*>(&pn->use_count);
    u32 old_raw = __atomic_load_n(raw, __ATOMIC_SEQ_CST);
    for (;;) {
        s32 value = s32(bswap(old_raw));
        if (value == 0) return false;
        u32 new_raw = bswap(u32(value + 1));
        if (__atomic_compare_exchange_n(raw, &old_raw, new_raw, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST))
            return true;
    }
}

template <class T>
inline void shared_reset(SharedPtr<T>& p, T* px, SharedCount* pn) {
    SharedCount* old = p.pn.get();
    p.pn = pn;
    p.px = px;
    if (old) shared_release(old);
}

}
