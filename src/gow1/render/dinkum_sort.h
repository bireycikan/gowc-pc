#pragma once
#include "gowc/types.h"

namespace gowc::render::dinkum {

template <class T>
struct SortRange {
    T* first;
    T* last;
};

template <class T>
void swap_values(T* a, T* b) {
    T tmp = *a;
    *a = *b;
    *b = tmp;
}

template <class T>
void rotate(T* first, T* mid, T* last) {
    if (first == mid || mid == last) return;
    const s32 shift = s32(mid - first);
    const s32 count = s32(last - first);
    s32 factor = count;
    for (s32 tmp = shift; tmp != 0;) {
        const s32 tmp2 = factor % tmp;
        factor = tmp;
        tmp = tmp2;
    }
    if (factor < count) {
        for (; 0 < factor; --factor) {
            T* hole = first + factor;
            T* next = hole;
            T holeval = *hole;
            T* next1 = next + shift == last ? first : next + shift;
            while (next1 != hole) {
                *next = *next1;
                next = next1;
                next1 = shift < s32(last - next1) ? next1 + shift : first + (shift - s32(last - next1));
            }
            *next = holeval;
        }
    }
}

template <class P, class T>
void push_heap(T* first, s32 hole, s32 top, T val) {
    for (s32 idx = (hole - 1) / 2; top < hole && P::less(first[idx], val); idx = (hole - 1) / 2) {
        first[hole] = first[idx];
        hole = idx;
    }
    first[hole] = val;
}

template <class P, class T>
void adjust_heap(T* first, s32 hole, s32 bottom, T val) {
    const s32 top = hole;
    s32 idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (P::less(first[idx], first[idx - 1])) --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == bottom) {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    push_heap<P>(first, hole, top, val);
}

template <class P, class T>
void make_heap(T* first, T* last) {
    const s32 bottom = s32(last - first);
    for (s32 hole = bottom / 2; 0 < hole;) {
        --hole;
        P::adjust_heap(first, hole, bottom, T(first[hole]));
    }
}

template <class P, class T>
void pop_heap(T* first, T* last, T* dest, T val) {
    *dest = *first;
    P::adjust_heap(first, 0, s32(last - first), val);
}

template <class P, class T>
void sort_heap(T* first, T* last) {
    for (; 1 < last - first; --last) pop_heap<P>(first, last - 1, last - 1, T(*(last - 1)));
}

template <class P, class T>
void med3(T* first, T* mid, T* last) {
    if (P::less(*mid, *first)) P::swap(mid, first);
    if (P::less(*last, *mid)) P::swap(last, mid);
    if (P::less(*mid, *first)) P::swap(mid, first);
}
template <class P, class T>
void median(T* first, T* mid, T* last) {
    if (40 < last - first) {
        const s32 step = s32(last - first + 1) / 8;
        med3<P>(first, first + step, first + 2 * step);
        med3<P>(mid - step, mid, mid + step);
        med3<P>(last - 2 * step, last - step, last);
        med3<P>(first + step, mid, last - step);
    } else {
        med3<P>(first, mid, last);
    }
}

template <class P, class T>
SortRange<T> unguarded_partition(T* first, T* last) {
    T* mid = first + s32(last - first) / 2;
    median<P>(first, mid, last - 1);
    T* pfirst = mid;
    T* plast = pfirst + 1;
    while (first < pfirst && !P::less(*(pfirst - 1), *pfirst) && !P::less(*pfirst, *(pfirst - 1))) --pfirst;
    while (plast < last && !P::less(*plast, *pfirst) && !P::less(*pfirst, *plast)) ++plast;

    T* gfirst = plast;
    T* glast = pfirst;
    for (;;) {
        for (; gfirst < last; ++gfirst) {
            if (P::less(*pfirst, *gfirst)) {
            } else if (P::less(*gfirst, *pfirst)) {
                break;
            } else {
                P::swap(plast++, gfirst);
            }
        }
        for (; first < glast; --glast) {
            if (P::less(*(glast - 1), *pfirst)) {
            } else if (P::less(*pfirst, *(glast - 1))) {
                break;
            } else {
                P::swap(--pfirst, glast - 1);
            }
        }
        if (glast == first && gfirst == last) return {pfirst, plast};

        if (glast == first) {
            if (plast != gfirst) P::swap(pfirst, plast);
            ++plast;
            P::swap(pfirst++, gfirst++);
        } else if (gfirst == last) {
            if (--glast != --pfirst) P::swap(glast, pfirst);
            P::swap(pfirst, --plast);
        } else {
            P::swap(gfirst++, --glast);
        }
    }
}

template <class P, class T>
void insertion_sort(T* first, T* last) {
    if (first == last) return;
    for (T* next = first; ++next != last;) {
        if (P::less(*next, *first)) {
            P::rotate(first, next, next + 1);
        } else if (P::less(*next, *(next - 1))) {
            T* hole = next - 1;
            while (P::less(*next, *(hole - 1))) --hole;
            P::rotate(hole, next, next + 1);
        }
    }
}

template <class P, class T>
void sort(T* first, T* last, s32 ideal) {
    s32 count;
    while (32 < (count = s32(last - first)) && 0 < ideal) {
        const SortRange<T> mid = P::partition(first, last);
        ideal /= 2;
        ideal += ideal / 2;
        if (mid.first - first < last - mid.last) {
            P::sort(first, mid.first, ideal);
            first = mid.last;
        } else {
            P::sort(mid.last, last, ideal);
            last = mid.first;
        }
    }
    if (32 < count) {
        make_heap<P>(first, last);
        sort_heap<P>(first, last);
    } else if (1 < count) {
        insertion_sort<P>(first, last);
    }
}

template <class Self, class T, class Less>
struct SortOps {
    static bool less(const T& a, const T& b) { return Less{}(a, b); }
    static void swap(T* a, T* b) { swap_values(a, b); }
    static void rotate(T* first, T* mid, T* last) { dinkum::rotate(first, mid, last); }
    static void adjust_heap(T* first, s32 hole, s32 bottom, T val) { dinkum::adjust_heap<Self>(first, hole, bottom, val); }
    static SortRange<T> partition(T* first, T* last) { return unguarded_partition<Self>(first, last); }
    static void sort(T* first, T* last, s32 ideal) { dinkum::sort<Self>(first, last, ideal); }
};

struct HashLess {
    template <class T>
    bool operator()(const T& a, const T& b) const { return u32(a.hash) < u32(b.hash); }
};

}
