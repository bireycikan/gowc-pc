#pragma once

#include "gow1/engine/object.h"

namespace gowc::engine {

template <class Kids, class Node, class F>
void node_tree_walk2(u32 root_ring, Kids kids, Node node, F visit) {
    struct Frame {
        u32 head;
        u32 cursor;
    };
    Frame stack[32];
    auto next = [](u32 link) { return u32(*ptr<be<u32>>(link)); };
    if (!root_ring || next(root_ring) == root_ring) return;
    s8 top = 0;
    stack[0] = {root_ring, next(root_ring)};
    while (top >= 0) {
        visit(node(stack[top].cursor));
        const u32 k = kids(node(stack[top].cursor));
        if (k && next(k) != k) {
            top = s8(top + 1);
            stack[top] = {k, next(k)};
            continue;
        }
        stack[top].cursor = next(stack[top].cursor);
        while (stack[top].cursor == stack[top].head) {
            top = s8(top - 1);
            if (top < 0) return;
            stack[top].cursor = next(stack[top].cursor);
        }
    }
}

inline void node_pause2(ObjHdr* h) {
    const u16 s = h->state;
    h->state = u16(s | ((s >> 1) & kObjStatePaused));
}
inline void node_resume2(ObjHdr* h) { h->state = u16(u16(h->state) & ~kObjStatePaused); }

}
