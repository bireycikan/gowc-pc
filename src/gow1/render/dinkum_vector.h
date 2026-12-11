#pragma once
#include "gowc/types.h"
#include "sdk/libc/ps3std/alloc.h"
#include "sdk/libc/ps3std/vector.h"

namespace gowc::render::dinkum {

using Xlen = void (*)();

template <class T>
T* ucopy(const T* f, const T* l, T* d) {
    for (; f != l; ++f, ++d) ps3std::construct(d, *f);
    return d;
}
template <class T>
T* ufill(T* d, u32 n, const T& v) {
    for (; n != 0; --n, ++d) ps3std::construct(d, v);
    return d;
}
template <class T>
void destroy(T* f, T* l) {
    for (; f != l; ++f) ps3std::destroy(f);
}
template <class T>
T* copy(const T* f, const T* l, T* d) {
    for (; f != l; ++f, ++d) *d = *f;
    return d;
}
template <class T>
T* copy_backward(const T* f, const T* l, T* dl) {
    while (f != l) *--dl = *--l;
    return dl;
}
template <class T>
void fill(T* f, T* l, const T& v) {
    for (; f != l; ++f) *f = v;
}

template <class T>
bool buy(ps3std::vector<T>* v, u32 n, Xlen xlen) {
    v->construct();
    if (n == 0) return false;
    if (ps3std::max_size<T>() < n) xlen();
    T* p = ps3std::allocate<T>(n);
    v->first = p;
    v->last = p;
    v->end = p + n;
    return true;
}

template <class T>
void tidy(ps3std::vector<T>* v) {
    if (T* f = v->first.get()) {
        destroy(f, v->last.get());
        ps3std::deallocate(f);
    }
    v->construct();
}

template <class T>
void copy_construct(ps3std::vector<T>* d, const ps3std::vector<T>* s, Xlen xlen) {
    if (buy(d, s->size(), xlen)) d->last = ucopy(s->begin_ptr(), s->end_ptr(), d->first.get());
}

template <class T>
ps3std::vector<T>* assign(ps3std::vector<T>* d, const ps3std::vector<T>* s, Xlen xlen) {
    if (d == s) return d;
    const u32 n = s->size();
    if (n == 0) {
        T* f = d->first.get();
        if (f != d->last.get()) {
            destroy(f, d->last.get());
            d->last = f;
        }
    } else if (n <= d->size()) {
        T* p = copy(s->begin_ptr(), s->end_ptr(), d->first.get());
        destroy(p, d->last.get());
        d->last = d->first.get() + n;
    } else if (n <= d->capacity()) {
        const T* mid = s->begin_ptr() + d->size();
        copy(s->begin_ptr(), mid, d->first.get());
        d->last = ucopy(mid, s->end_ptr(), d->last.get());
    } else {
        if (T* f = d->first.get()) {
            destroy(f, d->last.get());
            ps3std::deallocate(f);
        }
        if (buy(d, s->size(), xlen)) d->last = ucopy(s->begin_ptr(), s->end_ptr(), d->first.get());
    }
    return d;
}

template <class T>
void insert_n(ps3std::vector<T>* v, T* where, u32 count, const T& val, Xlen xlen) {
    alignas(T) u8 raw[sizeof(T)];
    T* tmp = reinterpret_cast<T*>(raw);
    ps3std::construct(tmp, val);
    const u32 capacity = v->capacity();
    if (count == 0) {
    } else if (ps3std::max_size<T>() - v->size() < count) {
        xlen();
    } else if (capacity < v->size() + count) {
        u32 cap = ps3std::max_size<T>() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (cap < v->size() + count) cap = v->size() + count;
        T* buf = ps3std::allocate<T>(cap);
        T* p = ucopy(v->first.get(), static_cast<const T*>(where), buf);
        p = ufill(p, count, *tmp);
        ucopy(static_cast<const T*>(where), static_cast<const T*>(v->last.get()), p);
        count += v->size();
        if (T* f = v->first.get()) {
            destroy(f, v->last.get());
            ps3std::deallocate(f);
        }
        v->end = buf + cap;
        v->last = buf + count;
        v->first = buf;
    } else if (u32(v->last.get() - where) < count) {
        T* last = v->last.get();
        ucopy(static_cast<const T*>(where), static_cast<const T*>(last), where + count);
        ufill(last, count - u32(last - where), *tmp);
        v->last = last + count;
        fill(where, v->last.get() - count, *tmp);
    } else {
        T* old_end = v->last.get();
        v->last = ucopy(static_cast<const T*>(old_end - count), static_cast<const T*>(old_end), old_end);
        copy_backward(static_cast<const T*>(where), static_cast<const T*>(old_end - count), old_end);
        fill(where, where + count, *tmp);
    }
    ps3std::destroy(tmp);
}

template <class T, class InsertN>
void push_back(ps3std::vector<T>* v, const T& val, InsertN insert_n_fn) {
    if (v->first && v->last.get() < v->end.get()) {
        ps3std::construct(v->last.get(), val);
        v->last = v->last.get() + 1;
        return;
    }
    insert_n_fn(v, v->last.get(), 1, &val);
}

}
