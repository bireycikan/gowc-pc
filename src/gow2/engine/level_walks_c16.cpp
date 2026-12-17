#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

namespace {
u32 word(const void* p, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(p) + off); }

template <class NodeOf, class KidsOf>
void walk_update(ObjClass* c, NodeOf node, KidsOf kids) {
    struct Frame {
        u32 head, cursor;
    };
    Frame stack[16];
    s32 top = -1;
    const bool skip_children = false;
    const u32 root = kids(ptr<u8>(word(c, 0x28)));
    if (root && word(ptr<u8>(root), 0) != root) {
        top = 0;
        stack[0] = {root, word(ptr<u8>(root), 0)};
    }
    while (top >= 0) {
        auto* o = reinterpret_cast<ObjHdr*>(node(stack[top].cursor));
        const u32 k = kids(reinterpret_cast<u8*>(o));
        if (!skip_children && k && word(ptr<u8>(k), 0) != k) {
            ++top;
            stack[top] = {k, word(ptr<u8>(k), 0)};
        } else {
            stack[top].cursor = word(ptr<u8>(stack[top].cursor), 0);
            while (stack[top].cursor == stack[top].head) {
                if (--top < 0) break;
                stack[top].cursor = word(ptr<u8>(stack[top].cursor), 0);
            }
        }
        const u16 st = o->state;
        if (st & 0x10) continue;
        if ((st & 3) == 0)
            c->vt->update(c, o);
        else
            c->vt->deactivate(c, o);
    }
}
}

// @gow2 0041d47c
void c4_level_update_walk_c16(ObjClass* c) {
    walk_update(
        c, [](u32 cur) { return cur ? ptr<u8>(cur - 8) : nullptr; },
        [](const u8* o) { return word(o, 0x24); });
}

// @gow2 00420f58
void instance_level_update_walk_c16(ObjClass* c) {
    walk_update(
        c, [](u32 cur) { return ptr<u8>(word(ptr<u8>(cur), 8)); },
        [](const u8* o) { return word(o, 0xb4); });
}

// @gow2 00255580
void instance_level_notify_all2(ObjClass* l, u32 event) {
    struct Frame {
        u32 head, cursor;
    };
    Frame stack[16];
    s32 top = -1;
    const bool skip_children = false;
    const u32 root = word(ptr<u8>(word(l, 0x28)), 0xb4);
    if (!root || word(ptr<u8>(root), 0) == root) return;
    top = 0;
    stack[0] = {root, word(ptr<u8>(root), 0)};
    while (top >= 0) {
        instance_notify(ptr<Instance>(word(ptr<u8>(stack[top].cursor), 8)), event);
        const u32 k = word(ptr<u8>(word(ptr<u8>(stack[top].cursor), 8)), 0xb4);
        if (!skip_children && k && word(ptr<u8>(k), 0) != k) {
            ++top;
            stack[top] = {k, word(ptr<u8>(k), 0)};
            continue;
        }
        stack[top].cursor = word(ptr<u8>(stack[top].cursor), 0);
        while (stack[top].cursor == stack[top].head) {
            if (--top < 0) break;
            stack[top].cursor = word(ptr<u8>(stack[top].cursor), 0);
        }
    }
}

}
