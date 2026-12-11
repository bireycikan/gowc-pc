#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/pooled_server.h"
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"


namespace gowc::engine {

namespace {
LevelLinkRing* ring_head(NodeLevel* l) { return reinterpret_cast<LevelLinkRing*>(&l->ring_next); }

struct C4NodeRing {
    bep<C4NodeRing> next, prev;
    bep<void> node;
};
struct C4Node {
    ObjHdr hdr;                     // 0x00
    be<u32> _14, _18;               // 0x14
    bep<const ObjDef> def;          // 0x1c
    be<u32> _20;                    // 0x20
    bep<C4NodeRing> children;       // 0x24
};
GOWC_SIZE(C4Node, 0x28);
}

// @gow1 001b1b68 @gow1 001b1c08 @gow2 002a9dc0 @gow2 002a9e60
void c26_server_dtor(ObjClass* c) { pooled_server_release_nodes(static_cast<PooledServer*>(c)); }

// @gow1 001b1d20 @gow2 002a9ff8
void c26_server_destroy_self(ObjClass* c) {
    pooled_server_release_nodes(static_cast<PooledServer*>(c));
    mem::free_checked(c);
}

// @gow1 00381004 @gow2 0041268c
void level_server_dtor(ObjClass* c) { pooled_server_release_nodes(static_cast<PooledServer*>(c)); }

// @gow1 00381128 @gow2 004127a4
void level_server_destroy(ObjClass* c) {
    pooled_server_release_nodes(static_cast<PooledServer*>(c));
    mem::free_checked(c);
}

// @gow1 00380f88 @gow2 00412604
void level_server_slot_1c(ObjClass*, ObjHdr*) {}

// @gow1 00387758 @gow2 00420a08 @gow1 00384968 @gow2 0041ccc0
void node_level_dtor(ObjClass* c) {
    auto* l = reinterpret_cast<NodeLevel*>(c);
    LevelLinkRing* head = ring_head(l);
    for (LevelLinkRing* n = head->next; n != head;) {
        LevelLinkRing* next = n->next;
        mem::pool_free(mem::g_heaps.pool_12.get(), n);
        n = next;
    }
    head->prev = head;
    head->next = head;
    c->vt = &g_obj_class_root_vt;
}

// @gow1 003879e8 @gow2 0041fe7c @gow1 00384bbc @gow2 0041cd74
void node_level_destroy_self(ObjClass* c) {
    node_level_dtor(c);
    mem::free_checked(c);
}

// @gow1 00380d50 @gow2 00412478
void hfsm_class_dtor(ObjClass* c) { pooled_server_release_nodes(static_cast<PooledServer*>(c)); }

// @gow1 00380e38 @gow2 004123c0
void hfsm_class_destroy_self(ObjClass* c) {
    pooled_server_release_nodes(static_cast<PooledServer*>(c));
    mem::free_checked(c);
}

// @gow1 003863bc @gow2 0041e970
bool instance_obj_deactivate(ObjClass* c, ObjHdr* o) {
    if (!c->vt->can_deactivate(c, o)) return false;
    auto& parent = *reinterpret_cast<bep<LevelNode>*>(reinterpret_cast<u8*>(o) + 0xb0);
    LevelNodeRing* ring = parent->children.get();
    LevelNodeRing* n = ring->next.get();
    for (; n != ring; n = n->next.get())
        if (n->node.get() == static_cast<Instance*>(o)) break;
    if (n == ring) n = nullptr;
    LevelNodeRing* prev = n->prev.get();
    prev->next = n->next;
    LevelNodeRing* next = n->next.get();
    n->next = nullptr;
    next->prev = prev;
    n->prev = nullptr;
    mem::pool_free(mem::g_heaps.pool_12.get(), n);
    parent = nullptr;
    auto* l = reinterpret_cast<InstanceLevel*>(c);
    l->_70 = u32(l->_70) - 1;
    const u16 st = o->state;
    o->state = u16(st & ~(kObjStateKill | kObjStateActive));
    if (st & kObjStateDestroy) c->vt->destroy(c, o);
    return true;
}

// @gow1 00385884 @gow2 0041de34
void instance_obj_destroy(ObjClass* c, ObjHdr* o) {
    if (reinterpret_cast<bool (*)(ObjClass*, ObjHdr*)>(c->vt->can_free)(c, o)) c->vt->free(c, o);
}

// @gow1 0038465c @gow2 0041c930 @gow2 0041f1b0
bool c4_level_can_free(ObjClass* c, ObjHdr* o) {
    auto* l = o ? reinterpret_cast<NodeLevel*>(sub_of_hdr(o)) : nullptr;
    l->_74 = u32(l->_74) - 1;
    if (u32(l->_74) != 0) return false;
    level_free_common(c, o, reinterpret_cast<LevelLinkRing*>(&l->ring_next), s32(l->_20), l->def.get());
    return true;
}

// @gow1 003850e0 @gow2 0041d180
void c4_obj_shutdown(ObjClass* c) {
    auto* l = reinterpret_cast<NodeLevel*>(c);
    struct Frame {
        C4NodeRing* head;
        C4NodeRing* cursor;
    };
    Frame stack[16];
    s32 top = -1;
    auto start = [&] {
        top = -1;
        C4NodeRing* r = static_cast<C4Node*>(l->root.get())->children.get();
        if (r && r->next.get() != r) {
            top = 0;
            stack[0] = {r, r->next.get()};
        }
    };
    start();
    while (top >= 0) {
        ObjHdr* h = stack[top].cursor ? obj_from_active_link(reinterpret_cast<ObjLink*>(stack[top].cursor)) : nullptr;
        h->state = u16(u16(h->state) | kObjStateKill | kObjStateDestroy);
        if (c->vt->deactivate(c, h)) {
            start();
            continue;
        }
        C4NodeRing* kids = *reinterpret_cast<bep<C4NodeRing>*>(reinterpret_cast<u8*>(h) + 0x24);
        if (kids && kids->next.get() != kids) {
            ++top;
            stack[top] = {kids, kids->next.get()};
            continue;
        }
        stack[top].cursor = stack[top].cursor->next.get();
        while (stack[top].cursor == stack[top].head) {
            if (--top < 0) break;
            stack[top].cursor = stack[top].cursor->next.get();
        }
    }
    if (auto* root = static_cast<C4Node*>(l->root.get())) {
        if (C4NodeRing* ring = root->children.get()) mem::free_checked(ring);
        obj_detach(reinterpret_cast<Obj*>(root));
        mem::free_checked(root);
    }
    mem::free_checked(const_cast<ObjDef*>(l->root_def.get()));
    bep<ObjClass>& entry = g_006cffd0[obj_class(u32(c->hdr.id))];
    if (entry.get() == c) entry = nullptr;
}

}
