#pragma once
#include <initializer_list>
#include "gowc/types.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/rb_tree.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

void dyna_desc_init(u8* d, u32 hash, u32 size, u32 align);   // 0x2ab1dc

mem::Pool* dyna_pool_find(u8* desc, mem::Heap* heap);                          // 0x2abbb8
void dyna_desc_add_pool(u8* desc, mem::Heap* heap, u32 count, u16 grow);       // 0x2aaf98
void dyna_pool_create(u32 hash, mem::Heap* heap, u32 count, u16 grow);         // 0x2ab4f0
void* string_node_alloc();                                                     // 0x2aa9a8
void string_node_free(void* e);                                                // 0x2aa8f0
void dyna_reserve(u32 hash, u32 heap, s32 count);   // 0x2ab234
void dyna_reserves_drop(u32 heap);                  // 0x2ab4e0
void dyna_pools_drop(u32 heap);                     // 0x2abb9c
void dyna_reserves_make(u32 heap);                  // 0x2abecc

inline void dyna_desc_free(u8* d) {
    for (u32 off : {0x10u, 0xcu}) {
        auto* root = reinterpret_cast<bep<RbNode>*>(d + off);
        if (RbNode* n = root->get()) rb_free_subtree(root, n);
    }
}

}

namespace gowc::gow2 {

inline be<u32>& word(u8* base, u32 off) { return *reinterpret_cast<be<u32>*>(base + off); }
inline be<f32>& real(u8* base, u32 off) { return *reinterpret_cast<be<f32>*>(base + off); }
inline u32 addr(const void* p) { return u32(uintptr_t(p)); }
inline void empty_list(u8* head) {
    word(head, 4) = addr(head);
    word(head, 0) = addr(head);
}
void pool12_list_free(u8* head);

}
