#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/system21.h"
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"

namespace gowc::game {
void model_obj_reset_color2(u8* mo);   // 0x282f08
}

namespace gowc::engine {
struct C13Part;
void c13_part_release2(C13Part* o);   // 0x28bfec

void instance_deactivate_children2(Instance* in);   // 0x24d7e0

namespace {
s8& node_top2(u8* lvl) { return reinterpret_cast<s8*>(lvl)[0x6c]; }
bep<void>* node_stack2(u8* lvl) { return reinterpret_cast<bep<void>*>(lvl + 0x2c); }
be<u32>& word(void* p, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(p) + off); }

void node_matrix_now(Instance* n, Mat4* out) {
    const be<f32>* src;
    if (s16(n->joint) == kJointNone) {
        src = n->local.m;
    } else {
        if (u64(n->stamp) != u64(g_xform_stamp)) node_update_world(n, g_xform_stamp);
        src = n->world.m;
    }
    for (int k = 0; k < 16; ++k) out->m[k] = f32(src[k]);
}
}

// @gow2 002a3794
void c26_obj_release2(u8* o) {
    o[0xcf] = 0;
    *reinterpret_cast<be<u16>*>(o + 0xcc) = 0;
    auto& f = *reinterpret_cast<be<u16>*>(o + 0xba);
    f = u16(u16(f) & 0xf7ff);
}

// @gow2 002346f4
void message_forget2(ObjClass* sys, void* instance) {
    auto* s = reinterpret_cast<System21*>(sys);
    for (Queued21* q = s->queue; q != s->queue + u16(s->queued); ++q)
        if (q->target.get() == instance) q->target = nullptr;
    const u16 count = s->timed_count;
    if (!count) return;
    u16 seen = 0;
    for (int i = 0; i < 0x100; ++i) {
        if (seen >= count) return;
        Timed21& t = s->timed[i];
        if (!u32(t.id)) continue;
        ++seen;
        if (u32(t.id) != addr_of(instance)) continue;
        t.id = 0;
        s->timed_count = u16(u16(s->timed_count) - 1);
    }
}

// @gow2 0041a9d0
void node_unparent2(Instance*, Instance* child) {
    ObjClass* c = engine::obj_class_by_index(u32(child->id) & 0xffff);
    const u8* cb = reinterpret_cast<const u8*>(c);
    const u32 sets = *reinterpret_cast<const be<u32>*>(cb + 0x24);
    const u32 cur = *reinterpret_cast<const be<u32>*>(cb + 0x44);
    const u32 words = *ptr<be<u32>>(sets + cur * 12);
    if (u32(*ptr<be<u32>>(words + u32(u16(child->slot)) * 4)) == 0) return;
    auto* lvl = static_cast<u8*>(c->vt->slot_50(c, child));
    void* root = reinterpret_cast<bep<void>*>(lvl + 0x28)->get();
    if (u16(child->state) & kObjStateActive) {
        auto* head = ptr<DList>(word(ptr<u8>(u32(child->_b0)), 0xb4));
        DList* link = nullptr;
        for (DList* l = head->next; l != head; l = l->next) {
            if (l->value.get() == child) {
                link = l;
                break;
            }
        }
        DList* prev = link->prev;
        prev->next = link->next;
        link->next->prev = prev;
        link->next = nullptr;
        link->prev = nullptr;
        mem::pool_free(mem::g_heaps.pool_12, link);
        child->_b0 = 0u;
        const s8 top = s8(node_top2(lvl) + 1);
        node_top2(lvl) = top;
        node_stack2(lvl)[top] = root;
    } else {
        const s8 top = s8(node_top2(lvl) + 1);
        node_top2(lvl) = top;
        node_stack2(lvl)[top] = root;
        auto* lc = reinterpret_cast<ObjClass*>(lvl);
        lc->vt->can_activate(lc, child);
        child->state = u16(u16(child->state) | kObjStateActive);
        word(lvl, 0x70) = u32(word(lvl, 0x70)) + 1;
    }
    u8* parent = static_cast<u8*>(node_stack2(lvl)[node_top2(lvl)].get());
    auto* ring = ptr<DList>(word(parent, 0xb4));
    auto* n = static_cast<DList*>(mem::pool_alloc(mem::g_heaps.pool_12));
    n->value = child;
    n->prev = nullptr;
    n->next = ring;
    DList* tail = ring->prev;
    ring->prev = n;
    n->prev = tail;
    tail->next = n;
    child->_b0 = addr_of(node_stack2(lvl)[node_top2(lvl)].get());
    node_top2(lvl) = s8(node_top2(lvl) - 1);
}

// @gow2 0024d574
void instance_detach2(Instance* in, Instance* child, u32 keep) {
    Mat4 m;
    if (keep) node_matrix_now(child, &m);
    child->joint = -1;
    node_touch(child);
    node_unparent2(in, child);
    instance_remove_child(in, child);
    if (keep) {
        child->local = m;
        node_touch(child);
    }
}

// @gow2 0024e4b8
void instance_cache_put2(SkipMap* cache, Instance* in) {
    if (Instance* owner = static_cast<Instance*>(in->owner.get())) instance_detach2(owner, in, 0);
    if (u16(in->state) & kObjStateActive) {
        ObjClass* c = obj_class_of(in);
        c->vt->deactivate(c, in);
    }
    instance_deactivate_children2(in);
    if (void* link = in->children[child_slot(15)].get())
        if (u8* model = static_cast<u8*>(link) - 0x14) game::model_obj_reset_color2(model);
    message_forget2(engine::obj_class_by_index(19), in);
    for (void* link = in->children[child_slot(17)].get(); link; link = *static_cast<bep<void>*>(link)) {
        Obj* o = obj_from_link(link);
        if (obj_type(u32(o->id)) == 0) c13_part_release2(reinterpret_cast<C13Part*>(o));
    }
    for (void* link = in->children[child_slot(21)].get(); link; link = *static_cast<bep<void>*>(link))
        c26_obj_release2(reinterpret_cast<u8*>(obj_from_link(link)));

    auto* head = static_cast<DList*>(in->scene_list.get());
    if (head && head->next != head) {
        DList* cursor = head->next;
        for (;;) {
            auto* child = static_cast<Instance*>(cursor->value.get());
            cursor = cursor->next;
            const bool last = cursor == head;
            if (child->owner) {
                Mat4 m;
                node_matrix_now(child, &m);
                instance_detach2(in, child, 0);
                child->local = m;
                node_touch(child);
            }
            if (last) break;
        }
    }

    if (void* link = in->children[child_slot(3)].get())
        if (Obj* anim = obj_from_link(link)) anim_player_reset(anim, 0, 0);
    const be<u32> key = u32(addr_of(in->def.get()));
    auto* entry = static_cast<CacheEntry*>(skipmap_find(cache, &key));
    entry->free_count = s32(entry->free_count) + 1;
    auto* n = static_cast<DList*>(mem::pool_alloc(mem::g_heaps.pool_12));
    n->next = nullptr;
    n->value = in;
    DList* first = entry->list.next;
    n->prev = &entry->list;
    entry->list.next = n;
    n->next = first;
    first->prev = n;
}

// @gow2 0024ea98
void instance_def_release2(Instance* in) {
    ObjClass* c = engine::obj_class_by_index(1);
    auto* level = static_cast<u8*>(c->vt->slot_50(c, in));
    instance_cache_put2(reinterpret_cast<SkipMap*>(ptr<u8>(word(level, 0x88)) + 0x1c4), in);
}

}
