#pragma once
#include <new>

#include "gowc/types.h"

namespace gowc::ps3std {

void* raw_allocate(u32 bytes, u32 align);
void raw_deallocate(void* p);
void* op_new(u32 size);
void op_delete(void* p);

template <class T>
inline T* allocate(u32 n) {
    return static_cast<T*>(raw_allocate(n * u32(sizeof(T)), u32(alignof(T))));
}
template <class T>
inline void deallocate(T* p) {
    raw_deallocate(p);
}

template <class T>
constexpr u32 max_size() {
    return 0xffffffffu / u32(sizeof(T)) != 0 ? 0xffffffffu / u32(sizeof(T)) : 1;
}

template <class T>
inline void construct(T* p, const T& v) {
    ::new (static_cast<void*>(p)) T(v);
}
template <class T>
inline void destroy(T* p) {
    p->~T();
}

}
