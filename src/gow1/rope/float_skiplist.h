#pragma once
#include "gowc/types.h"

namespace gowc::rope {

struct FloatSkipNode {
    bep<void> value;              // 0x00
    be<f32> key;                  // 0x04
    be<u32> level;                // 0x08
    bep<FloatSkipNode> next[1];   // 0x0c
};

struct FloatSkipList {
    be<s32> level;                // 0x00
    be<u32> max_level;            // 0x04
    be<u32> finger;               // 0x08
    bep<FloatSkipNode> head;      // 0x0c
    bep<FloatSkipNode> update;    // 0x10
};
GOWC_SIZE(FloatSkipList, 0x14);

void float_skiplist_init(FloatSkipList* l, u32 max_level);                     // 0x355380
void float_skiplist_insert(FloatSkipList* l, const be<f32>* key, void* value);  // 0x355264
void float_skiplist_free(FloatSkipList* l);                                    // 0x3554b4

}
