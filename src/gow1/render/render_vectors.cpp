#include "gow1/assets/std_error.h"
#include "gow1/render/debug_labels.h"
#include "gow1/render/dinkum_vector.h"
#include "sdk/libc/ps3std/string.h"

namespace gowc::render {

namespace {

template <class T>
void insert_n(ps3std::vector<T>* v, T* where, u32 count, const T* val) {
    dinkum::insert_n(v, where, count, *val, assets::vector_xlen);
}

}

// @gow1 003c6b30 @gow2 003d01a0 @gow1 003c66ac @gow2 003cfd1c
void u16_vec_push_back(ps3std::vector<be<u16>>* v, const be<u16>* val) {
    dinkum::push_back(v, *val, insert_n<be<u16>>);
}

// @gow1 003c7378 @gow2 003d09e8
void f32_vec_push_back(ps3std::vector<be<f32>>* v, const be<f32>* val) {
    dinkum::push_back(v, *val, insert_n<be<f32>>);
}

// @gow1 003aed28 @gow2 003b9ed8
void u32_vec_push_back(ps3std::vector<be<u32>>* v, const be<u32>* val) {
    dinkum::push_back(v, *val, insert_n<be<u32>>);
}

// @gow1 003af64c @gow2 003ba7fc
bool u32_vec_buy(ps3std::vector<be<u32>>* v, u32 n) { return dinkum::buy(v, n, assets::vector_xlen); }

// @gow1 003c8318 @gow2 003d1880
void label_vec_insert_n(ps3std::vector<DebugLabel>* v, DebugLabel* where, u32 count, const DebugLabel* val) {
    dinkum::insert_n(v, where, count, *val, assets::vector_xlen);
}

}
