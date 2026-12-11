#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/engine/frame_registry.h"

extern "C" gowc::u8 g_006cfd4c[0xc0];

namespace gowc::engine {

struct C26Obj;
void c26_obj_follow(C26Obj* o, void* node);

// @gow1 001aecf8
void c26_level_follow(ObjClass* l, void* node) {
    for (ObjLink* n = l->active.get(); n; n = n->next.get()) {
        u8* o = reinterpret_cast<u8*>(obj_from_active_link(n));
        if (o[0xc0] == 0) continue;
        c26_obj_follow(reinterpret_cast<C26Obj*>(o), node);
    }
}

// @gow1 001aedc4
void c26_levels_follow(void* level, void* node) {
    const u32 head = addr_of(level) + 0x3c;
    for (u32 r = *ptr<be<u32>>(head); r != head; r = *ptr<be<u32>>(r))
        c26_level_follow(ptr<ObjClass>(*ptr<be<u32>>(r + 8)), node);
}

void c26_obj_drop_ring(C26Obj* o);

// @gow1 001b0d1c
void c26_obj_unfollow(C26Obj* o, void* node) {
    auto* follow = reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(o) + 0x7c);
    if (u32(*follow) == addr_of(node)) c26_obj_drop_ring(o);
    *follow = 0u;
}

// @gow1 001b0d78
void c26_level_unfollow(ObjClass* l, void* node) {
    for (ObjLink* n = l->active.get(); n; n = n->next.get())
        c26_obj_unfollow(reinterpret_cast<C26Obj*>(obj_from_active_link(n)), node);
}

// @gow1 001b0dd4
void c26_levels_unfollow(void* level, void* node) {
    const u32 head = addr_of(level) + 0x3c;
    for (u32 r = *ptr<be<u32>>(head); r != head; r = *ptr<be<u32>>(r))
        c26_level_unfollow(ptr<ObjClass>(*ptr<be<u32>>(r + 8)), node);
}

// @gow1 001b0e38
void c26_node_destroy(const u8* set, ObjLink* node) {
    const u32 bank = *reinterpret_cast<const be<u32>*>(set + 0x44);
    const u32 slots = *ptr<be<u32>>(u32(*reinterpret_cast<const be<u32>*>(set + 0x24)) + bank * 0xc);
    const u32 l = *ptr<be<u32>>(slots + u32(*reinterpret_cast<const be<u32>*>(set + 0xd4)) * 4);
    c26_levels_unfollow(l ? ptr<u8>(l - 4) : nullptr, node);
    ObjLink* prev = node->prev.get();
    prev->next = node->next;
    ObjLink* next = node->next.get();
    node->next = nullptr;
    next->prev = prev;
    node->prev = nullptr;
    auto* count = reinterpret_cast<be<u32>*>(g_006cfd4c + 0xa8);
    *count = u32(*count) - 1;
    mem::free(node);
}

// @gow1 001b0560
void c26_obj_mark_attached(C26Obj* o) {
    u8* b = reinterpret_cast<u8*>(o);
    auto* flags = reinterpret_cast<be<u16>*>(b + 0xc2);
    *flags = u16(u16(*flags) | 4);
    const u32 head = addr_of(b + 0x74);
    for (u32 l = *ptr<be<u32>>(head); l != head; l = *ptr<be<u32>>(l)) {
        auto* f = ptr<be<u16>>((l ? l - 0x10 : 0) + 0x1a);
        *f = u16(u16(*f) | 0x4000);
    }
}

// @gow1 001b0210 @gow1 001b02d0
void c26_def_init(ObjDef* d, const char* name, f32 a, f32 b) {
    objdef_init(d, 0x1a, 0);
    u8* p = reinterpret_cast<u8*>(d);
    void* named = find_named(name);
    *reinterpret_cast<be<f32>*>(p + 0x48) = a;
    *reinterpret_cast<be<f32>*>(p + 0x4c) = b;
    *reinterpret_cast<be<u32>*>(p + 0x10) = addr_of(named);
    p[0x50] = 0;
    p[0x44] = 1;
    *reinterpret_cast<be<u16>*>(p + 0x46) = 0;
    for (u32 off = 0x14; off <= 0x40; off += 4) *reinterpret_cast<be<u32>*>(p + off) = 0u;
    p[0x45] = 0;
}

}

