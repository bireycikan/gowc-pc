#include "gow1/engine/object.h"

namespace gowc::engine {

struct C26Node {
    ObjLink link;      // 0x00
    be<u32> _08;       // 0x08
    be<u32> owner;     // 0x0c
    Mat4 m[3];         // 0x10
};
GOWC_SIZE(C26Node, 0xd0);

// @gow1 001b1e50 @gow1 001b2578 @gow2 002a6108 @gow2 002a6274
void c26_node_construct(C26Node* n, u32 owner) {
    n->link.prev = nullptr;
    n->link.next = nullptr;
    n->owner = owner;
    n->_08 = 0x400;
    for (Mat4& m : n->m)
        for (int i = 0; i < 16; ++i) m.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

// @gow1 001aebc8 @gow2 002a3684
void c26_obj_set_flags(Obj* o, u32 flags) { *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(o) + 0xa0) = flags; }

}
