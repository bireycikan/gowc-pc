#pragma once
#include "gow1/engine/object.h"
#include "gow1/engine/instance.h"

namespace gowc::engine {

struct HandleEntry {
    be<u32> handle;             // 0x00
    bep<Instance> instance;     // 0x04
    bep<void> obj;              // 0x08
};
struct HandleTable {
    be<u32> serial;             // 0x00
    be<s32> free;               // 0x04
    HandleEntry entries[0x200]; // 0x08
};
GOWC_SIZE(HandleTable, 0x1808);

struct HandleNode {
    bep<HandleNode> next;       // 0x00
    bep<HandleNode> prev;       // 0x04
    be<u32> handle;             // 0x08
};

be<u32>* obj_handle_create(be<u32>* out, HandleTable* t, Instance* in, void* obj, u32 kind);   // 0x66600

}
