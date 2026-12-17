#include "gow1/engine/world_level.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/mem/heap.h"

extern "C" {
}

namespace gowc::engine {

namespace {

LevelNodeRing* tree_of(ObjClass* c) {
    return static_cast<LevelNode*>(reinterpret_cast<NodeLevel*>(c)->root.get())->children.get();
}
ObjHdr* hdr_of(Instance* in) { return reinterpret_cast<ObjHdr*>(in); }

}

// @gow1 003887ec
void node_level_pause_all(ObjClass* c) {
    for (NodeWalk w(tree_of(c)); !w.done(); w.advance()) {
        ObjHdr* h = hdr_of(w.node());
        const u16 s = h->state;
        h->state = u16(s | ((s >> 1) & kObjStatePaused));
    }
}

// @gow1 00388668
void node_level_resume_all(ObjClass* c) {
    for (NodeWalk w(tree_of(c)); !w.done(); w.advance()) {
        ObjHdr* h = hdr_of(w.node());
        h->state = u16(u16(h->state) & ~kObjStatePaused);
    }
}

// @gow1 00388974
void node_level_update_all(ObjClass* c) {
    for (NodeWalk w(tree_of(c)); !w.done();) {
        ObjHdr* h = hdr_of(w.node());
        w.advance();
        const u16 s = h->state;
        if (s & kObjStatePaused) continue;
        if (!(s & (kObjStateKill | kObjStateDestroy)))
            c->vt->update(c, h);
        else
            c->vt->deactivate(c, h);
    }
}

// @gow1 00386ed4
bool node_level_base_construct_obj(ObjClass* c, ObjHdr* o, const ObjDef* def) {
    return node_level_construct_obj(c, o, def);
}

// @gow1 003873a4 @gow2 0041f1b0
bool node_level_base_can_free(ObjClass* c, ObjHdr* o) {
    auto* l = o ? reinterpret_cast<NodeLevel*>(sub_of_hdr(o)) : nullptr;
    l->_74 = u32(l->_74) - 1;
    if (u32(l->_74) != 0) return false;
    level_free_common(c, o, reinterpret_cast<LevelLinkRing*>(&l->ring_next), s32(l->_20), l->def.get());
    return true;
}

// @gow1 0038593c @gow2 0041def0 @gow1 0038335c @gow2 0041b0c4
bool node_level_base_can_deactivate(ObjClass*, ObjHdr* o) {
    auto* l = o ? reinterpret_cast<NodeLevel*>(sub_of_hdr(o)) : nullptr;
    l->_78 = u32(l->_78) - 1;
    if (u32(l->_78) != 0) {
        if (u16(o->state) & kObjStateDestroy) l->_74 = u32(l->_74) - 1;
        return false;
    }
    auto* head = reinterpret_cast<LevelLinkRing*>(&l->ring_next);
    for (LevelLinkRing* n = head->next; n != head;) {
        ObjClass* child = n->object.get();
        n = n->next;
        ObjHdr* h = child ? &child->hdr : nullptr;
        if (h && (u16(h->state) & kObjStateActive)) {
            ObjClass* m = obj_class_of(h);
            m->vt->deactivate(m, h);
        }
    }
    return true;
}

// @gow1 0038663c @gow2 0041ed18 @gow1 00383260 @gow2 0041afc8
bool node_level_base_can_activate(ObjClass*, ObjHdr* o) {
    auto* l = o ? reinterpret_cast<NodeLevel*>(sub_of_hdr(o)) : nullptr;
    l->_78 = u32(l->_78) + 1;
    if (u16(o->state) & kObjStateActive) return false;
    auto* head = reinterpret_cast<LevelLinkRing*>(&l->ring_next);
    for (LevelLinkRing* n = head->next; n != head;) {
        ObjClass* child = n->object.get();
        n = n->next;
        ObjHdr* h = child ? &child->hdr : nullptr;
        if (!h) continue;
        ObjClass* m = obj_class_of(h);
        m->vt->activate(m, h);
    }
    return true;
}

// @gow1 00391ad8 @gow2 004297d0
bool world_level_base_can_free(ObjClass* c, ObjHdr* o) {
    WorldLevel* l = o ? reinterpret_cast<WorldLevel*>(sub_of_hdr(o)) : nullptr;
    l->_2c = u32(l->_2c) - 1;
    if (u32(l->_2c) != 0) return false;
    level_free_common(c, o, reinterpret_cast<LevelLinkRing*>(&l->ring), s32(l->_20), l->def.get());
    return true;
}

// @gow1 003919dc @gow2 004296d4
bool world_level_base_can_activate(ObjClass*, ObjHdr* o) {
    WorldLevel* l = o ? reinterpret_cast<WorldLevel*>(sub_of_hdr(o)) : nullptr;
    l->_30 = u32(l->_30) + 1;
    if (u16(o->state) & kObjStateActive) return false;
    auto* head = reinterpret_cast<LevelLinkRing*>(&l->ring);
    for (LevelLinkRing* n = head->next; n != head;) {
        ObjClass* child = n->object.get();
        n = n->next;
        ObjHdr* h = child ? &child->hdr : nullptr;
        if (!h) continue;
        ObjClass* m = obj_class_of(h);
        m->vt->activate(m, h);
    }
    return true;
}

static void world_ring_add(WorldLevel* l, ObjClass* object) {
    auto* head = reinterpret_cast<LevelLinkRing*>(&l->ring);
    auto* n = static_cast<LevelLinkRing*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    n->object = object;
    n->next = nullptr;
    LevelLinkRing* first = head->next;
    n->prev = head;
    head->next = n;
    n->next = first;
    first->prev = n;
}

#if GOWC_GAME == 1
// @gow1 003922fc
bool world_level_base_construct_obj(ObjClass* c, ObjHdr* o, const ObjDef* def) {
    auto* l = reinterpret_cast<WorldLevel*>(sub_of_hdr(o));
    auto* d = reinterpret_cast<LevelObjDef*>(const_cast<ObjDef*>(def));
    l->vt->register_class(reinterpret_cast<ObjClass*>(l));
    auto* lc = static_cast<LevelClass*>(c);
    ClassSet* w = ptr<ClassSet>(lc->world);
    ObjClass* ws = ptr<ObjClass>(lc->world);
    u32 slot;
    if (u32(w->free_count) == u32(w->free_used)) {
        Bank& b = w->banks.get()[u32(w->bank)];
        slot = b.count;
        b.items.get()[slot] = o;
        b.count = slot + 1;
    } else {
        slot = w->free_slots.get()[u32(w->free_used)];
        w->free_used = u32(w->free_used) + 1;
        w->banks.get()[u32(w->bank)].items.get()[slot] = o;
    }
    l->_20 = s32(slot);
    ObjClass* wc = world_class();
    l->parent = ptr<ObjClass>(wc->vt->slot_48(wc));
    l->hdr.slot = u16(c->hdr.slot);
    if (u32(d->unshared) == 0) d->level = o;
    l->def = d;
    if (d->parent[0] != 0 && ws->vt->slot_48(ws)) {
        WorldLevel* parent;
        if (d->parent[0] == '*') {
            LevelSet* ls = reinterpret_cast<LevelSet*>(w);
            parent = reinterpret_cast<WorldLevel*>(ls->levels[s32(ls->top)].get());
        } else {
            auto* pd = static_cast<LevelObjDef*>(find_named(d->parent));
            parent = pd && pd->level ? reinterpret_cast<WorldLevel*>(sub_of_hdr(pd->level.get())) : nullptr;
        }
        if (parent) world_ring_add(parent, reinterpret_cast<ObjClass*>(l));
    }
    auto* deps = static_cast<LevelLinkRing*>(d->deps.get());
    if (deps) {
        ws->vt->slot_40(ws, o);
        for (LevelLinkRing* n = deps->next; n != deps; n = n->next) {
            auto* od = reinterpret_cast<const ObjDef*>(n->object.get());
            ObjClass* m = g_006cffd0[obj_class(od->id)];
            ObjHdr* h = m->vt->create(m, od);
            if (s32(u32(od->id)) >= 0) {
                ObjClass* hm = obj_class_of(h);
                hm->vt->activate(hm, h);
            } else {
                world_ring_add(l, sub_of_hdr(h));
                if (obj_class(h->id) != obj_type(c->hdr.id)) {
                    ObjClass* hm = obj_class_of(h);
                    hm->vt->slot_40(hm, h);
                }
            }
        }
        ws->vt->slot_44(ws);
    }
    return true;
}
#endif

void set_dtor(ObjClass* c);                   // 0x3518b8
void instance_level_obj_register(ObjClass* c);   // 0x385c24
void c30_obj_dtor(ObjClass* c);               // 0x1d7d6c

static void to_root(ObjClass* c) { c->vt = &g_obj_class_root_vt; }

// @gow1 003876cc @gow2 0041fe68 @gow1 00387890 @gow2 0041fd14 @gow1 003a0864 @gow2 00430038 @gow1 00392d40 @gow2 0042a7d4 @gow1 0038d454 @gow2 004259f4 @gow1 00384a44 @gow2 0041cd60
void level_base_dtor_plain(ObjClass* c) { to_root(c); }

// @gow1 00387818 @gow2 0041fd28 @gow1 00387854 @gow2 0041fd64 @gow1 003a0828 @gow2 0043006c @gow1 00392d68 @gow2 0042a798 @gow1 00384a08 @gow2 0041ce2c
void level_base_destroy_plain(ObjClass* c) {
    to_root(c);
    mem::free_checked(c);
}

// @gow1 0038794c @gow2 0042096c
void node_level_base_dtor(ObjClass* c) { node_level_dtor(c); }

// @gow1 003878a4 @gow2 0041fda0
void node_level_base_destroy(ObjClass* c) {
    node_level_dtor(c);
    mem::free_checked(c);
}

// @gow1 00388574 @gow2 00420aa8 @gow1 003a0a58 @gow2 00430288
void level_set_mid_dtor(ObjClass* c) { set_dtor(c); }

// @gow1 003884ec @gow2 00420b9c @gow1 003a09d0 @gow2 00430200
void level_set_mid_destroy(ObjClass* c) {
    set_dtor(c);
    mem::free_checked(c);
}

// @gow1 003a092c @gow2 0043015c
void c30_level_base_dtor(ObjClass* c) {
    c30_obj_dtor(c);
    to_root(c);
}

// @gow1 003a0878 @gow2 004300a8
void c30_level_base_destroy(ObjClass* c) {
    c30_level_base_dtor(c);
    mem::free_checked(c);
}

struct C30Level;
void c30_type_lists_free(C30Level* l);

// @gow1 003a077c @gow2 0042ffac
void c30_type_base_dtor(ObjClass* c) {
    c30_type_lists_free(reinterpret_cast<C30Level*>(c));
    to_root(c);
}

// @gow1 003a0720 @gow2 0042ff50
void c30_type_base_destroy(ObjClass* c) {
    c30_type_base_dtor(c);
    mem::free_checked(c);
}

#if GOWC_GAME == 2
void instance_level_obj_register2(ObjClass* c);
#endif

// @gow1 003883e4 @gow2 0041e1c8
void node_level_base_register(ObjClass* c) {
#if GOWC_GAME == 2
    instance_level_obj_register2(c);
#else
    instance_level_obj_register(c);
#endif
    g_006cffd0[obj_type(u32(c->hdr.id))] = c;
}

template <class F>
static void c30_lists_walk(ObjClass* c, F f) {
    auto* lists = reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 0x24);
    for (u32 t = 0; t < 14; ++t) {
        u8* box = ptr<u8>(u32(lists[t]));
        if (!box) continue;
        for (ObjLink* l = reinterpret_cast<bep<ObjLink>*>(box + 4)->get(); l;) {
            ObjHdr* h = obj_from_active_link(l);
            l = l->next.get();
            f(h);
        }
    }
}

// @gow1 0039f068 @gow2 0042eaa0
void c30_level_pause_all(ObjClass* c) {
    c30_lists_walk(c, [](ObjHdr* h) {
        const u16 s = h->state;
        h->state = u16(s | ((s >> 1) & kObjStatePaused));
    });
}

// @gow1 0039ef84 @gow2 0042e614
void c30_level_resume_all(ObjClass* c) {
    c30_lists_walk(c, [](ObjHdr* h) { h->state = u16(u16(h->state) & ~kObjStatePaused); });
}

// @gow1 0039ec54 @gow2 0042e90c
void c30_level_base_update_all(ObjClass* c) {
    c30_lists_walk(c, [c](ObjHdr* h) {
        const u16 s = h->state;
        if (s & kObjStatePaused) return;
        if (s & 3) c->vt->deactivate(c, h);
        else c->vt->update(c, h);
    });
}

// @gow1 003856c0 @gow2 0041dc70
bool node_base_can_deactivate(ObjClass* c, ObjHdr* o) {
    if (!(u16(o->state) & kObjStateDestroy)) return true;
    const u32 head = *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(o) + 0xb4);
    if (!head) return true;
    for (u32 n = *ptr<be<u32>>(head); n != head;) {
        auto* k = ptr<ObjHdr>(*ptr<be<u32>>(n + 8));
        n = *ptr<be<u32>>(n);
        const u8* set = reinterpret_cast<const u8*>(g_006cffd0[u16(obj_class(k->id))].get());
        const u32 bank = *reinterpret_cast<const be<u32>*>(set + 0x44);
        const u32 slots = *ptr<be<u32>>(u32(*reinterpret_cast<const be<u32>*>(set + 0x24)) + bank * 0xc);
        if (u32(*ptr<be<u32>>(slots + u32(u16(k->slot)) * 4)) == 0) continue;
        k->state = u16(u16(k->state) | 3);
        c->vt->deactivate(c, k);
    }
    return true;
}

}
