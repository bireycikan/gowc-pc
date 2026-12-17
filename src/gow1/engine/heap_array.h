#pragma once
#include "gow1/mem/heap.h"

namespace gowc::engine {

struct HeapArray;
struct HeapArrayVt {
    void (*slot_00)();                    // 0x00
    void (*slot_04)();                    // 0x04
    void (*grow)(HeapArray* a, u32 by);   // 0x08
};

struct HeapArray {
    bep<const HeapArrayVt> vt;   // 0x00
    be<u32> count;               // 0x04
    bep<u8> data;                // 0x08
    bep<mem::Heap> heap;         // 0x0c
    be<u32> capacity;            // 0x10
    be<u32> grow_by;             // 0x14
};
GOWC_SIZE(HeapArray, 0x18);

extern const HeapArrayVt g_class8_array_vt;   // 0x4d22d0
extern const HeapArrayVt g_class8_array_base_vt;   // 0x4d22e8
extern const HeapArrayVt g_class8_array_root_vt;   // 0x4d22f8

inline void heap_array_init(HeapArray* a, const HeapArrayVt* vt, u32 n) {
    a->vt = vt;
    a->count = 0;
    a->heap = mem::heap_current();
    a->data = nullptr;
    a->capacity = n;
    mem::Heap* cur = mem::heap_current();
    if (cur) mem::heap_set_current(a->heap ? a->heap.get() : mem::g_root_heap.get());
    void* data = n ? mem::alloc(n << 2) : nullptr;
    if (cur) mem::heap_set_current(cur);
    a->grow_by = 0;
    a->data = static_cast<u8*>(data);
}

inline void heap_array_destruct(HeapArray* a) {
    if (a->data) mem::free_checked(a->data.get());
}

inline void heap_array_push(HeapArray* a, u32 v) {
    if (u32(a->count) >= u32(a->capacity) && u32(a->grow_by)) a->vt->grow(a, a->grow_by);
    reinterpret_cast<be<u32>*>(a->data.get())[u32(a->count)] = v;
    a->count = u32(a->count) + 1;
}

}
