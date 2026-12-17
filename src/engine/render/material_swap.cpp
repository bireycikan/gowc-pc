#include "gow1/render/material.h"

#include <algorithm>
#include <cstring>

namespace gowc::render {

namespace {
void swap_field(void* p, u32 n) {
    auto* b = static_cast<u8*>(p);
    std::reverse(b, b + n);
}
u32 swap_u32_val(u8* p) {
    swap_field(p, 4);
    return u32(*reinterpret_cast<be<u32>*>(p));
}
}

// @gow1 001e8c1c @gow2 002e7900
void swap_words4(void* p) {
    auto* w = static_cast<u8*>(p);
    for (u32 i = 0; i < 4; ++i) swap_field(w + 4 * i, 4);
}

// @gow1 001e826c @gow2 002e0eac @gow1 001e83c0 @gow2 002e1000
void swap_u16x2(void* p) {
    auto* b = static_cast<u8*>(p);
    swap_field(b, 2);
    swap_field(b + 2, 2);
}

namespace {
void swap_u32_array(u8* p, u32 n) {
    for (u32 i = 0; i < n; ++i) swap_field(p + i * 4, 4);
}
void swap_u16_array(u8* p, u32 n) {
    for (u32 i = 0; i < n; ++i) swap_field(p + i * 2, 2);
}
}

// @gow1 001e6d68 @gow2 002dfd44
void packed_record_swap(u8* r) {
    swap_words4(r);
    for (u32 off = 0x12; off <= 0x28; off += 2) swap_field(r + off, 2);
    auto count = [r](u32 i) { return u32(*reinterpret_cast<be<u16>*>(r + 0x12 + 2 * i)); };
    auto array = [r](u32 i) { return r + u32(*reinterpret_cast<be<u16>*>(r + 0x1e + 2 * i)); };
    swap_u32_array(array(0), count(0) * 4);
    swap_u32_array(array(1), count(1) * 4);
    swap_u16_array(array(2), count(2) * 2);
    swap_u16_array(array(3), count(3));
    swap_u16_array(array(4), count(4) * 2);
    swap_u16_array(array(5), count(5) * 2);
}

// @gow1 001e7094 @gow2 002e0070
void packed_record_set_swap(u8* set) {
    swap_field(set + 0xc, 4);
    swap_field(set + 0x10, 4);
    swap_field(set + 0x14, 4);
    for (s32 i = 0; s32(*reinterpret_cast<be<s32>*>(set + 0x10)) > i; ++i) {
        u8* entry = set + u32(*reinterpret_cast<be<u32>*>(set + 0x14)) + i * 4;
        const u32 off = swap_u32_val(entry);
        packed_record_swap(set + off);
    }
}

// @gow1 001e82a0 @gow2 002e0ee0
void swap_rec18(void* p) {
    auto* b = static_cast<u8*>(p);
    swap_field(b, 4);
    swap_field(b + 4, 4);
    swap_field(b + 8, 4);
    for (int i = 0; i < 6; ++i) swap_field(b + 12 + 2 * i, 2);
}

// @gow1 001e83f4 @gow2 002e1034
void swap_rec18_tail(void* p) {
    auto* b = static_cast<u8*>(p);
    swap_field(b + 0x10, 4);
    swap_field(b + 0x14, 4);
}

// @gow1 001d3790 @gow2 002c09a0
void swap_rec4c(void* p) {
    auto* b = static_cast<u8*>(p);
    const u32 type = swap_u32_val(b + 0x20);
    if (type == 0 || type == 1) {
        swap_field(b + 0x24, 4);
        swap_field(b + 0x28, 4);
        swap_field(b + 0x2c, 4);
    } else if (type == 2) {
        swap_field(b + 0x2c, 4);
    }
    swap_field(b + 0x3c, 4);
    swap_field(b + 0x40, 4);
    swap_field(b + 0x44, 4);
    swap_field(b + 0x48, 4);
}

// @gow1 001e844c @gow2 002e108c
void reloc_blob_swap(void* blob) {
    auto* b = static_cast<u8*>(blob);
    for (u32 off = 0x08; off <= 0x54; off += 4) swap_field(b + off, 4);
    auto at = [&](u32 off) { return b + u32(*reinterpret_cast<be<u32>*>(b + off)); };
    auto count = [&](u32 off) { return u32(*reinterpret_cast<be<u32>*>(b + off)); };
    u8* p = at(0x0c);
    for (u32 i = 0, n = count(0x2c); i < n; ++i, p += 0x18) swap_rec18(p);
    p = at(0x10);
    for (u32 i = 0, n = count(0x30); i < n; ++i, p += 4) swap_u16x2(p);
    p = at(0x14);
    for (u32 i = 0, n = count(0x34); i < n; ++i, p += 4) swap_u16x2(p);
    p = at(0x1c);
    const u32 nwords_a = (count(0x4c) >> 2) * count(0x2c);
    for (u32 i = 0; i < nwords_a; ++i, p += 4) swap_field(p, 4);
    p = at(0x20);
    for (u32 i = 0, n = count(0x40); i < n; ++i, p += 0x4c) swap_rec4c(p);
    p = at(0x24);
    const u32 nwords_b = (count(0x50) >> 2) * count(0x30);
    for (u32 i = 0; i < nwords_b; ++i, p += 4) swap_field(p, 4);
    p = at(0x28);
    for (u32 i = 0, n = count(0x48); i < n; ++i, p += 0x4c) swap_rec4c(p);
    p = at(0x18);
    for (u32 i = 0, n = count(0x38); i < n; ++i, p += 0x18) swap_rec18_tail(p);
}

// @gow1 001e8b98 @gow2 002e17d8
void reloc_blob_swap_after_hdr(void* p) { reloc_blob_swap(static_cast<u8*>(p) + 4); }

// @gow1 001e8260 @gow1 001e8440
void record_size_14(be<u32>* out) { *out = 0x14; }

// @gow1 001e8ba4 @gow2 002e7888
void swap_rec_u16x2_u32x2(void* p) {
    auto* b = static_cast<u8*>(p);
    swap_field(b, 2);
    swap_field(b + 2, 2);
    swap_field(b + 4, 4);
    swap_field(b + 0x20, 4);
}

// @gow1 001e43f8 @gow2 002dd0fc
void material_layer_def_swap(MaterialLayerDef* d) {
    swap_field(&d->flags, 8);
    swap_field(&d->flags2, 8);
    swap_words4(d->color);
    swap_field(&d->alpha, 4);
    swap_field(&d->_3c, 4);
}

// @gow1 001e4590 @gow2 002dd294
void material_def_swap(MaterialDef* d) {
    swap_words4(d->color);
    swap_words4(d->_18);
    swap_field(&d->alpha, 4);
    swap_field(&d->_2c, 4);
    swap_field(&d->_30, 4);
    swap_field(&d->layer_count, 4);
    for (s32 i = 0; i < s32(d->layer_count); ++i) material_layer_def_swap(&d->layers[i]);
}

namespace {
// @gow1 001e2060 @gow2 002c2634 @gow2 002c26b0
void empty_1e2060() {}
// @gow1 001e2064 @gow2 002dadfc @gow2 002dae00
void empty_1e2064() {}
}

}
