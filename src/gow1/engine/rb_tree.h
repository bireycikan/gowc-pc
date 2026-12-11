#pragma once
#include "gowc/types.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

struct RbNode {
    be<u32> key;      // 0x00
    be<u32> value;    // 0x04
    be<u16> parent;   // 0x08
    be<u16> left;     // 0x0a
    be<u16> right;    // 0x0c
    u16 _0e;
};
static_assert(sizeof(RbNode) == 0x10);

struct RbNodePool {
    bep<mem::Pool> pool;   // 0x00
    be<u32> base;          // 0x04
    bep<RbNode> nil;       // 0x08
};

RbNodePool& rb_nodes();
RbNode* rb_nil();
RbNode* rb_node_create(bep<RbNode>* root, u32 value, u32 key);
void rb_insert(bep<RbNode>* root, RbNode* node, u32 key);
void rb_insert_fixup(bep<RbNode>* root, RbNode* node);
void rb_rotate_left(bep<RbNode>* root, RbNode* x);
RbNode* rb_find(bep<RbNode>* root, u32 key);
void rb_rotate_right(bep<RbNode>* root, RbNode* x);
void rb_erase(bep<RbNode>* root, RbNode* z);
void rb_erase_fixup(bep<RbNode>* root, RbNode* x);
void rb_free_subtree(bep<RbNode>* root, RbNode* n);

}
