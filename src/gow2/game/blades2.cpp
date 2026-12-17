#include <cmath>
#include <cstring>
#include <initializer_list>

#include "gow1/engine/c13_part.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/engine/trail.h"
#include "gow2/engine/dyna_desc.h"
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"
#include "sdk/libc.h"

extern "C" {
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577658;
extern gowc::u8 g_0058b9e4[0x40];
extern gowc::u8 g_0058ba24[0x40];
extern gowc::u8 g_0058b9a0[];
extern gowc::u8 g_0058b9d0[];
extern gowc::be<gowc::u32> g_007eec74[];
}

namespace gowc::engine {
void* find_named(const char* name);   // 0x2b27b4
void* instance_cache_find_named2(const char* name);   // 0x24dc54
s32 instance_cache_free_named2(const char* name);   // 0x24dd14
void instance_cache_prefill_named2(const char* name, s32 count);   // 0x24eb9c
Instance* instance_from_name2(const char* name);   // 0x24ee58
void instance_attach2(Instance* in, Instance* child, s32 joint);   // 0x24caa0
void instance_detach2(Instance* in, Instance* child, u32 keep);   // 0x24d574
void instance_deactivate_class2(Instance* in, u32 cls);   // 0x24cb80
void instance_activate_class2(Instance* in, u32 cls);     // 0x24cd00
void instance_def_release2(Instance* in);   // 0x24ea98
void anim_player_update2(Obj* anim);   // 0x20e67c
f32 obj_time_rate2(ObjHdr* o, s32 group);   // 0x24be88
void trail_def_init2(u8* o, const u8* src, s32 n, u32 flags);   // 0x23c97c
void c13_part_set_layer_mode2(u8* o, s32 mode);   // 0x27c3e4
}

namespace gowc::game {
void hv_anims_follow2(u32 hv);   // 0xe7cdc
s32 model_find_joint2(engine::Model* m, u32 hash);   // 0x256c6c

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
be<s16>& h16(void* base, u32 off) { return at<be<s16>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u32 rel(u32 at_) {
    const u32 v = w(p8(at_), 0);
    return v != 0 ? u32(v + at_) : 0u;
}
u8* owner_of(u8* h) { return p8(w(p8(w(h, 8)), 0x10)); }
engine::Instance* owner_instance(u8* h) { return ptr<engine::Instance>(u32(w(owner_of(h), 4))); }
engine::Model* owner_model(u8* h) { return owner_instance(h)->model.get(); }
s16 joint_named(engine::Model* m, u32 name) {
    return s16(model_find_joint2(m, name ? engine::name_hash(ptr<const char>(name), 0) : 0u));
}
engine::ObjClass* class_of(const void* o) {
    return engine::class_by_type(u16(*reinterpret_cast<const be<u16>*>(static_cast<const u8*>(o) + 2)));
}
bool obj_active(engine::ObjHdr* o) { return (u16(o->state) & engine::kObjStateActive) != 0; }
void obj_deactivate_if_active(engine::ObjHdr* o) {
    if (!obj_active(o)) return;
    engine::ObjClass* c = class_of(o);
    c->vt->deactivate(c, o);
}
u8* child_link(engine::Instance* in, u32 cls) { return reinterpret_cast<u8*>(in->children[engine::child_slot(cls)].get()); }
void part_on(u8* b, u64 bits) {
    auto& set = at<be<u64>>(b, 0xc0);
    auto& clr = at<be<u64>>(b, 0xc8);
    set = u64(set) | bits;
    clr = u64(clr) & ~bits;
}
void part_off(u8* b, u64 bits) {
    auto& set = at<be<u64>>(b, 0xc0);
    auto& clr = at<be<u64>>(b, 0xc8);
    set = u64(set) & ~bits;
    clr = u64(clr) & ~bits;
}
u8* wad_level(const char* name) {
    u8* cls = reinterpret_cast<u8*>(engine::world_class());
    u8* entry = p8(w(p8(u32(w(cls, 0x24)) + u32(w(cls, 0x44)) * 12), 0));
    const u32 lw = w(entry, 4 * u32(w(cls, 0xd4)));
    auto* lc = lw ? ptr<engine::LevelClass>(lw - 4) : nullptr;
    return reinterpret_cast<u8*>(engine::level_class_find(lc, name));
}
void level_enter(u8* lvl) {
    engine::ObjClass* c = class_of(lvl + 4);
    c->vt->slot_40(c, reinterpret_cast<engine::ObjHdr*>(lvl + 4));
}
void world_leave() {
    engine::ObjClass* wc = engine::world_class();
    wc->vt->slot_44(wc);
}
}

// @gow2 000d03d8
void hand_clear2(u8* h) {
    w(h, 0x40) = 0u;
    w(h, 0x34) = 0u;
    w(h, 0x38) = 0u;
    w(h, 0x3c) = 0u;
}

// @gow2 000d03f0
void hand_reset2(u8* h) {
    h16(h, 0x16) = 0;
    hand_clear2(h);
}

// @gow2 000d03d4
void hand_nothing2(u8*) {}

// @gow2 000d06e0
void hand_ring_add2(u8* h, s32 list, void* obj) {
    const u32 off = u32(0x20 + list * 4);
    u8* head = p8(w(h, off));
    if (!head) {
        head = static_cast<u8*>(mem::alloc(8));
        w(head, 4) = addr_of(head);
        w(head, 0) = addr_of(head);
        w(h, off) = addr_of(head);
    }
    auto* n = static_cast<u8*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    w(n, 8) = addr_of(obj);
    w(n, 4) = 0u;
    const u32 last = w(head, 4);
    w(n, 0) = addr_of(head);
    w(head, 4) = addr_of(n);
    w(n, 4) = last;
    w(p8(last), 0) = addr_of(n);
}

// @gow2 000d0798
void hand_free_rings2(u8* h) {
    for (u32 off = 0x20; off <= 0x30; off += 4) {
        if (u8* head = p8(w(h, off))) {
            u8* n = p8(w(head, 0));
            while (n != head) {
                u8* after = p8(w(n, 0));
                mem::pool_free(mem::g_heaps.pool_12.get(), n);
                n = after;
            }
            w(head, 4) = addr_of(head);
            w(head, 0) = addr_of(head);
            mem::free_checked(head);
        }
        w(h, off) = 0u;
    }
}

// @gow2 000d2358
void weapon_drop2(u8* wp, engine::Instance* piece) {
    u32 idx = 0;
    if (w(p8(w(wp, 4)), 0xc) != addr_of(piece)) {
        if (w(p8(w(wp, 8)), 0xc) != addr_of(piece)) return;
        idx = 1;
    }
    const engine::Mat4* src = &piece->local;
    if (s16(piece->joint) != -1) {
        if (u64(piece->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(piece, engine::g_xform_stamp);
        src = &piece->world;
    }
    const engine::Mat4 m = *src;
    engine::instance_detach2(ptr<engine::Instance>(w(p8(w(wp, 0x10)), 4)), piece, 0);
    piece->local = m;
    engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
    piece->stamp = s16(piece->joint) == -1 ? u64(engine::g_xform_stamp) : u64(0);
    u8* h = p8(w(wp, 4 + idx * 4));
    w(h, 0xc) = 0u;
    hand_free_rings2(h);
}

// @gow2 000d04d0
void hand_hide_instance2(u8* , engine::Instance* in) {
    if (!in) return;
    for (u32 c : {0xfu, 0x20u, 0x10u, 0x19u}) engine::instance_deactivate_class2(in, c);
}

// @gow2 000d0584
void hand_show_instance2(u8* h, engine::Instance* in) {
    if ((u32(w(h, 0x1c)) & 1) || !in) return;
    for (u32 c : {0xfu, 0x20u, 0x10u, 0x19u}) engine::instance_activate_class2(in, c);
}

// @gow2 000d0604
// @gow2 000d10e8
void hand_hide_kept2(u8* h) {
    w(h, 0x1c) = u32(w(h, 0x1c)) | 1u;
    hand_hide_instance2(h, ptr<engine::Instance>(u32(w(h, 0xc))));
}

void hand_show2(u8* h) {
    hand_show_instance2(h, ptr<engine::Instance>(u32(w(h, 0xc))));
    w(h, 0x1c) = u32(w(h, 0x1c)) | 2u;
}

// @gow2 000d0544
void hand_hide2(u8* h) {
    hand_hide_instance2(h, ptr<engine::Instance>(u32(w(h, 0xc))));
    w(h, 0x1c) = u32(w(h, 0x1c)) & ~2u;
}

// @gow2 000d0640
void hand_attach2(u8* h, s32 joint) {
    auto* in = ptr<engine::Instance>(u32(w(h, 0xc)));
    if (!in || s32(s16(at<be<s16>>(in, 0x60))) == joint) return;
    engine::Instance* owner = owner_instance(h);
    if (u32(w(in, 0x18)) != 0) engine::instance_detach2(owner, in, 0);
    if (joint != -1) engine::instance_attach2(owner, in, joint);
}

// @gow2 0023be40
void trail_obj_set_on2(u8* o, u32 on) { w(o, 0x144) = on; }

// @gow2 000d12a4
void hand_trail_on2(u8* h, s32 which) {
    if (u32(w(h, 0x1c)) & 1) return;
    u8* head = p8(w(h, u32(0x20 + which * 4)));
    if (!head) return;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
        if (which == 4) {
            u8* l = p8(w(n, 8));
            auto* o = reinterpret_cast<engine::ObjHdr*>(l);
            if (!obj_active(o)) {
                engine::ObjClass* c = class_of(o);
                c->vt->activate(c, o);
            }
            const f32 was = f(l, 0xdc);
            const f32 rate = engine::obj_time_rate2(reinterpret_cast<engine::ObjHdr*>(owner_instance(h)), 0);
            f32 v = std::fmaf(rate, 4.0f, was);
            if (!(v > 0.0f)) v = 0.0f;
            else if (!(v < 1.0f)) v = 1.0f;
            if (!(u32(w(p8(w(h, 8)), 0x14)) & 8)) v = 0.0f;
            f(l, 0xdc) = v;
        } else {
            u8* t = p8(w(n, 8));
            if (engine::obj_type(w(t, 8)) == 0xb) {
                trail_obj_set_on2(t, u32(w(h, 0x1c)) & 0x10);
                continue;
            }
            auto* o = reinterpret_cast<engine::ObjHdr*>(t + 8);
            if (!obj_active(o)) {
                engine::ObjClass* c = class_of(o);
                c->vt->activate(c, o);
            }
        }
    }
}

// @gow2 000d14c4
void hand_trail_off2(u8* h, s32 which) {
    u8* head = p8(w(h, u32(0x20 + which * 4)));
    if (!head) return;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
        engine::ObjHdr* o;
        if (which == 4) {
            u8* l = p8(w(n, 8));
            const f32 was = f(l, 0xdc);
            const f32 rate = engine::obj_time_rate2(reinterpret_cast<engine::ObjHdr*>(owner_instance(h)), 0);
            const f32 v = rate * -2.0f + was;
            if (v > 0.0f) {
                f(l, 0xdc) = v < 1.0f ? v : 1.0f;
                continue;
            }
            f(l, 0xdc) = 0.0f;
            o = reinterpret_cast<engine::ObjHdr*>(l);
        } else {
            u8* t = p8(w(n, 8));
            if (engine::obj_type(w(t, 8)) == 0xb) {
                trail_obj_set_on2(t, 0);
                continue;
            }
            o = reinterpret_cast<engine::ObjHdr*>(t + 8);
        }
        obj_deactivate_if_active(o);
    }
}

// @gow2 000d1664
void hand_scan2(u8* h) {
    for (u32 off : {0x30u, 0x20u, 0x24u, 0x28u, 0x2cu}) w(h, off) = 0u;
    auto* in = ptr<engine::Instance>(u32(w(h, 0xc)));
    for (u8* link = child_link(in, 25); link; link = p8(w(link, 0))) {
        u8* o = link - 0x1c;
        if (engine::obj_type(w(o, 8)) == 0xb) hand_ring_add2(h, 0, o);
    }
    for (u8* link = child_link(in, 25); link; link = p8(w(link, 0))) {
        u8* o = addr_of(link) == 0x14 ? nullptr : link - 0x1c;
        if (engine::obj_type(w(o, 8)) > 10) continue;
        const char* name = ptr<const char>(u32(w(p8(w(o, 0xa0)), 0x1c)) + 0x28);
        if (sdk::strnicmp(name, "blooddrip", 9) == 0) hand_ring_add2(h, 1, o);
        else if (sdk::strnicmp(name, "bloodspray", 10) == 0) hand_ring_add2(h, 2, o);
        else if (sdk::strnicmp(name, "flame", 5) == 0) hand_ring_add2(h, 3, o);
    }
    hand_trail_off2(h, 0);
    hand_trail_off2(h, 3);
}

// @gow2 000ce2f0
void anim_ctl_add_player2(u8* ctl, u8* player) {
    w(player, 0x38) = 0xffffffffu;
    auto* n = static_cast<u8*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    u8* head = ctl + 0x94;
    w(n, 8) = addr_of(player);
    w(n, 4) = 0u;
    const u32 last = w(head, 4);
    w(n, 0) = addr_of(head);
    w(head, 4) = addr_of(n);
    w(n, 4) = last;
    w(p8(last), 0) = addr_of(n);
}

void hand_frame_vt2(u8* h, f32 scale, u32 out);   // 0xd1d1c
void chained_frame2(u8* e, f32 scale, u32);   // 0xdc370

void hand_destruct2(u8* h);   // 0xd0f74
void hand_delete2(u8* h);     // 0xd0e44
void record_links_free(u8* r);   // 0x23c7a8

namespace {
using VFn = void (*)();
const VFn k_hand_vt2[] = {   // 0x511f38
    reinterpret_cast<VFn>(hand_destruct2), reinterpret_cast<VFn>(hand_delete2), reinterpret_cast<VFn>(hand_frame_vt2), reinterpret_cast<VFn>(hand_reset2), reinterpret_cast<VFn>(hand_nothing2),
    reinterpret_cast<VFn>(hand_hide_kept2), reinterpret_cast<VFn>(hand_show2), reinterpret_cast<VFn>(hand_hide2)};
}

// @gow2 000cf2c0
void anim_ctl_forget2(u8* ctl, u32 anim) {
    u8* head = ctl + 0x94;
    u8* n = p8(w(head, 0));
    while (n != head && u32(w(n, 8)) != anim) n = p8(w(n, 0));
    const u32 prev = w(n, 4);
    w(p8(prev), 0) = u32(w(n, 0));
    const u32 next = w(n, 0);
    w(n, 0) = 0u;
    w(p8(next), 4) = prev;
    w(n, 4) = 0u;
    mem::pool_free(mem::g_heaps.pool_12.get(), n);
}

// @gow2 000d0c24 @gow2 000d0f74
void hand_destruct2(u8* h) {
    w(h, 0) = addr_of(k_hand_vt2);
    auto* in = ptr<engine::Instance>(u32(w(h, 0xc)));
    if (!in) return;
    if (u32(w(in, 0x18)) != 0) engine::instance_detach2(owner_instance(h), in, 0);
    if (p8(w(h, 4))[0x21] & 1) {
        u8* ctl = p8(engine::vcall<u32>(owner_of(h), 13));
        const u32 first = w(reinterpret_cast<u8*>(in), u32(g_007eec74[3]) * 4 + 0xb0 + 8);
        anim_ctl_forget2(ctl, first ? first - 0x14 : 0u);
    }
    engine::instance_def_release2(in);
    w(h, 0xc) = 0u;
    hand_free_rings2(h);
}

// @gow2 000d0900 @gow2 000d0d98
void hand_free2(u8* h) {
    if (mem::Pool* pool = engine::dyna_pool_find(g_0058b9a0, mem::heap_of(addr_of(h)))) mem::pool_free(pool, h);
}

// @gow2 000d0e44
void hand_delete2(u8* h) {
    hand_destruct2(h);
    hand_free2(h);
}

// @gow2 000d26ec @gow2 000d32d4
void hand_construct2(u8* h, u8* aura, s32 which, u32 rec, engine::Vec4 colour) {
    h16(h, 0x14) = -1;
    w(h, 0) = addr_of(k_hand_vt2);
    w(h, 4) = rec;
    w(h, 8) = addr_of(aura);
    h16(h, 0x10) = -1;
    h16(h, 0x12) = -1;
    engine::Model* model = owner_model(h);
    if (const u32 n = rel(rec + 4)) h16(h, 0x12) = joint_named(model, n);
    if (const u32 n = rel(rec + 8)) h16(h, 0x14) = joint_named(model, n);
    if (const u32 n = rel(rec + 0xc)) h16(h, 0x10) = joint_named(model, n);
    w(h, 0xc) = 0u;
    h16(h, 0x16) = 2;
    w(h, 0x1c) = 0x12u;
    h16(h, 0x18) = s16(which);
    hand_clear2(h);
    const u32 na = rel(rec);
    if (!na) return;
    const char* name = ptr<const char>(na);
    if (!name[0] || !engine::find_named(name)) return;
    if (engine::instance_cache_free_named2(name) == 0) engine::instance_cache_prefill_named2(name, 1);
    engine::Instance* in = engine::instance_from_name2(name);
    if (u8* link = child_link(in, 15)) {
        if (u8* part = link - 0x14) {
            auto& set = at<be<u64>>(link, 0xac);
            auto& clr = at<be<u64>>(link, 0xb4);
            set = u64(set) | 0x2000000000000000ull;
            clr = u64(clr) & ~0x2000000000000000ull;
            engine::c13_part_mask(reinterpret_cast<engine::C13Part*>(part), 0x40);
            f(link, 0x9c) = colour.x;
            f(link, 0xa0) = colour.y;
            f(link, 0xa4) = colour.z;
        }
    }
    w(in, 0xec) = u32(w(in, 0xec)) | (which != 0 ? 0x200u : 0x100u);
    w(h, 0xc) = addr_of(in);
    if (p8(rec)[0x21] & 1) {
        u8* owner = owner_of(h);
        u8* ctl = engine::vcall<u8*>(owner, 13);
        u8* link = child_link(in, 3);
        anim_ctl_add_player2(ctl, link ? link - 0x14 : nullptr);
        hv_anims_follow2(w(owner, 0x1c0));
    }
    if (u8* link = child_link(ptr<engine::Instance>(u32(w(h, 0xc))), 3))
        if (u8* player = link - 0x14) engine::anim_player_update2(reinterpret_cast<engine::Obj*>(player));
    hand_attach2(h, s32(s16(h16(h, 0x14))));
    hand_scan2(h);
}

namespace {
u8* batch_def_make2(void* material, u32 sub, u32 xform, u32 f10, u32 f2c, u32 f30, u32 f34) {
    auto* d = static_cast<u8*>(mem::alloc(0x38));
    w(d, 0) = 0x17u;
    w(d, 4) = 0u;
    auto* a = reinterpret_cast<engine::HeapArray*>(d + 0x14);
    engine::heap_array_init(a, &engine::g_class8_array_vt, 1);
    w(d, 8) = sub;
    w(d, 0xc) = xform;
    w(d, 0x10) = f10;
    w(d, 0x2c) = f2c;
    w(d, 0x30) = f30;
    w(d, 0x34) = f34;
    engine::heap_array_push(a, addr_of(material));
    return d;
}
u8* batch_create2(u8* d) {
    engine::ObjClass* c = class_of(d);
    return reinterpret_cast<u8*>(c->vt->create(c, reinterpret_cast<const engine::ObjDef*>(d)));
}
void batch_def_swap2(u8* holder, void* m) {
    auto* a = reinterpret_cast<engine::HeapArray*>(holder + 0x14);
    u8* data = a->data.get();
    u8* end = data + u32(a->count) * 4;
    if (end - 4 != data) std::memmove(data, data + 4, size_t(end - (data + 4)));   // @lib gow2 0036b3a4 memmove
    a->count = u32(a->count) - 1;
    engine::heap_array_push(a, addr_of(m));
}
void set_identity(u8* m) {
    for (u32 k = 0; k < 16; ++k) f(m, 4 * k) = (k % 5 == 0) ? 1.0f : 0.0f;
}
}

// @gow2 000d5c9c
void chained_halt2(u8* e) {
    obj_deactivate_if_active(ptr<engine::ObjHdr>(u32(w(e, 0x12c))));
    obj_deactivate_if_active(ptr<engine::ObjHdr>(u32(w(e, 0x134))));
    obj_deactivate_if_active(ptr<engine::ObjHdr>(u32(w(e, 0x144))));
}

// @gow2 000d5db0
void chained_stop2(u8* e) {
    w(e, 0x1c) = u32(w(e, 0x1c)) & ~0x10000u;
    chained_halt2(e);
}

// @gow2 000d5014
void chained_show_slot2(u8* e) {
    hand_show2(e);
    w(e, 0x1c) = u32(w(e, 0x1c)) | 0x10000u;
}

// @gow2 000d4ff4
void chained_chain_on2(u8* e) { w(e, 0x1c) = u32(w(e, 0x1c)) | 0x20000u; }

// @gow2 000d5f10
void chained_chain_off2(u8* e) {
    w(e, 0x1c) = u32(w(e, 0x1c)) & ~0x20000u;
    chained_halt2(e);
}

// @gow2 000d5edc
void chained_hide2(u8* e) {
    hand_hide2(e);
    chained_stop2(e);
}

// @gow2 000d6eac
void chained_rewind2(u8* e) {
    hand_reset2(e);
    set_identity(g_0058b9e4);
    set_identity(g_0058ba24);
    const s32 j = s16(h16(e, 0x10));
    f(e, 0x114) = 100.0f;
    f(e, 0x10c) = 1.0f;
    f(e, 0x110) = 1.0f;
    w(e, 0x1c) = u32(u16(at<be<u16>>(e, 0x1e)));
    if (j == -1) {
        set_identity(e + 0x44);
    } else {
        engine::Model* model = owner_model(e);
        if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
        std::memcpy(e + 0x44, &model->world_joints.get()[j], 0x40);
    }
    if (u8* light = p8(w(e, 0x118))) w(light, 0xdc) = 0u;
}

// @gow2 000d63a8
void chained_place2(u8* e) {
    hand_nothing2(e);
    const s32 j = s16(h16(e, 0x10 + 2 * u32(s32(s16(h16(e, 0x16))))));
    engine::Model* model = owner_model(e);
    if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
    std::memcpy(e + 0x44, &model->world_joints.get()[j], 0x40);
    engine::trail_reset(ptr<engine::Trail>(w(e, 0x120)));
    engine::vcall<void>(e, 2, 1.0f, 0u);
}

// @gow2 000d652c
void chained_set_look2(u8* e, const char* blade, const char* trail, const char* link, const char* glow) {
    void* m = engine::find_named(trail);
    batch_def_swap2(p8(w(p8(w(p8(w(e, 0x120)), 0x178)), 0x1c)), m);
    batch_def_swap2(p8(w(e, 0x128)), m);
    m = engine::find_named(link);
    batch_def_swap2(p8(w(p8(w(e, 0x12c)), 0x1c)), m);
    m = engine::find_named(glow);
    batch_def_swap2(p8(w(p8(w(e, 0x134)), 0x1c)), m);
    hand_free_rings2(e);
    auto* old = ptr<engine::Instance>(u32(w(e, 0xc)));
    alignas(16) u8 local[0x40];
    std::memcpy(local, reinterpret_cast<u8*>(old) + 0x20, 0x40);
    engine::instance_def_release2(old);
    level_enter(wad_level("WAD_R_Weapon"));
    if (engine::instance_cache_free_named2(blade) == 0) engine::instance_cache_prefill_named2(blade, 1);
    engine::Instance* in = engine::instance_from_name2(blade);
    world_leave();
    w(e, 0xc) = addr_of(in);
    engine::instance_attach2(owner_instance(e), in, -1);
    std::memcpy(reinterpret_cast<u8*>(in) + 0x20, local, 0x40);
    engine::node_touch(reinterpret_cast<engine::Node*>(in));
    if (!(u32(w(e, 0x1c)) & 2)) hand_hide_instance2(e, in);
    hand_scan2(e);
    hand_ring_add2(e, 0, p8(w(e, 0x120)));
    w(e, 0x118) = 0u;
    if (h16(e, 0x18) == 0) {
        w(e, 0x118) = addr_of(engine::find_named("LeftBladeLight"));
        w(in, 0xec) = u32(w(in, 0xec)) | 0x100u;
    } else {
        w(e, 0x118) = addr_of(engine::find_named("RightBladeLight"));
        w(in, 0xec) = u32(w(in, 0xec)) | 0x200u;
    }
    if (u8* light = p8(w(e, 0x118))) {
        hand_ring_add2(e, 4, light);
        w(light, 0xdc) = 0u;
        w(light, 0xc0) = u32(w(light, 0xc0)) | 0x40u;
    }
    w(e, 0x1c) = u32(w(e, 0x1c)) & ~1u;
}

// @gow2 000d6ca4
void chained_look_chaos2(u8* e) {
    level_enter(wad_level("WAD_R_Weapon"));
    chained_set_look2(e, "goMAIblade", "MAT_swordtrail", "MAT_chainlink", "MAT_chainglow");
    world_leave();
}

// @gow2 000d6da8
void chained_look_god2(u8* e) {
    level_enter(wad_level("WAD_R_Perm"));
    chained_set_look2(e, "goMAIblade", "MAT_godswordtrail", "MAT_godchainlink", "MAT_godchainglow");
    world_leave();
}

// @gow2 000d5dcc
void chained_put_away2(u8* e) {
    hand_hide_kept2(e);
    chained_stop2(e);
    chained_halt2(e);
    obj_deactivate_if_active(ptr<engine::ObjHdr>(u32(w(e, 0x120)) + 8));
    obj_deactivate_if_active(ptr<engine::ObjHdr>(u32(w(e, 0x124))));
    w(e, 0x1c) = u32(w(e, 0x1c)) | 1u;
}

void chained_destruct2(u8* e);   // 0xd7564
void chained_delete2(u8* e);     // 0xd5f2c

namespace {
const VFn k_chained_vt2[] = {   // 0x511f80
    reinterpret_cast<VFn>(chained_destruct2), reinterpret_cast<VFn>(chained_delete2), reinterpret_cast<VFn>(chained_frame2), reinterpret_cast<VFn>(chained_rewind2), reinterpret_cast<VFn>(chained_place2), reinterpret_cast<VFn>(chained_put_away2),
    reinterpret_cast<VFn>(chained_show_slot2), reinterpret_cast<VFn>(chained_hide2)};
}

// @gow2 000d7564 @gow2 000d70ec
void chained_destruct2(u8* e) {
    w(e, 0) = addr_of(k_chained_vt2);
    auto destroy = [](u8* o, bool active) {
        engine::ObjClass* c = class_of(reinterpret_cast<engine::ObjHdr*>(o));
        if (active) c->vt->deactivate(c, reinterpret_cast<engine::ObjHdr*>(o));
        c->vt->destroy(c, reinterpret_cast<engine::ObjHdr*>(o));
    };
    for (const u32 off : {0x144u, 0x134u, 0x12cu, 0x124u}) {
        u8* o = p8(w(e, off));
        destroy(o, (at<be<u16>>(o, 4) & 4) != 0);
        if (u8* hd = p8(w(e, off + 4))) {
            u8* x = hd + 0x14;
            w(x, 0) = 0x00511fc0u;
            if (const u32 buf = w(x, 8)) mem::free_checked(ptr<void>(buf));
            w(x, 0) = 0x00511fd0u;
            mem::free_checked(hd);
        }
    }
    {
        u8* r = p8(w(e, 0x120));
        destroy(r + 8, (at<be<u16>>(r, 0xc) & 4) != 0);
    }
    if (u8* r = p8(w(e, 0x11c))) {
        record_links_free(r);
        mem::free(r);
    }
    hand_destruct2(e);
}

// @gow2 000d50c0
void chained_free2(u8* e) {
    if (mem::Pool* pool = engine::dyna_pool_find(g_0058b9d0, mem::heap_of(addr_of(e)))) mem::pool_free(pool, e);
}

// @gow2 000d5f2c
void chained_delete2(u8* e) {
    chained_destruct2(e);
    chained_free2(e);
}

// @gow2 000d79dc @gow2 000d878c
void chained_construct2(u8* e, u8* aura, s32 which, u32 rec, engine::Vec4 colour) {
    hand_construct2(e, aura, which, rec, colour);
    w(e, 0) = addr_of(k_chained_vt2);
    engine::Model* model = owner_model(e);
    h16(e, 0x104) = joint_named(model, rel(rec + 0x24));
    h16(e, 0x106) = joint_named(model, rel(rec + 0x28));
    h16(e, 0x108) = s16(model_find_joint2(model, engine::name_hash("Pelvis", 0)));

    alignas(16) u8 def[0xa0] = {};
    at<be<u32>>(def, 0x00) = 0x000b0019u;
    at<be<s32>>(def, 0x04) = -1;
    at<be<s16>>(def, 0x08) = 0;
    at<be<s16>>(def, 0x0a) = -1;
    at<be<u32>>(def, 0x0c) = 0u;
    set_identity(def + 0x10);
    char name[0x18];
    std::strncpy(name, "MAT_swordtrail", sizeof name);   // @lib gow2 00372eec strncpy
    at<be<f32>>(def, 0x6c) = 0.32f;
    at<be<u32>>(def, 0x50) = 0xa0u;
    def[0x54] = 0;
    at<be<u32>>(def, 0x70) = 0u;
    name[0x17] = 0;
    std::memcpy(def + 0x84, name, sizeof name);
    at<be<u32>>(def, 0x9c) = 2u;
    at<be<f32>>(def, 0x80) = 1.0f;
    at<be<f32>>(def, 0x74) = 1.0f;
    at<be<f32>>(def, 0x78) = 1.0f;
    at<be<f32>>(def, 0x7c) = 1.0f;
    auto* trail = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), 0x8c, 0x10));
    engine::trail_def_init2(trail, def, 3, 0);
    w(e, 0x11c) = addr_of(trail);
    engine::ObjClass* tc = class_of(trail);
    auto* made = reinterpret_cast<u8*>(tc->vt->create(tc, reinterpret_cast<const engine::ObjDef*>(trail)));
    u8* hdr = nullptr;
    if (made) {
        w(e, 0x120) = addr_of(made) - 8;
        if (addr_of(made) - 8 != 0) hdr = made;
    } else {
        w(e, 0x120) = 0u;
    }
    engine::ObjClass* hc = class_of(hdr);
    hc->vt->activate(hc, reinterpret_cast<engine::ObjHdr*>(hdr));

    u8* gbl = p8(u32(g_00576790));
    const s32 n = s32(f32(f(gbl, 0x98)) / f32(f(gbl, 0x9c)));
    const s32 pts = n * 2 + 2;
    const s32 st = pts * 5 + 8;
    w(e, 0x13c) = u32(pts / 122 + 1);
    w(e, 0x14c) = u32(st / 244 + 1);
    w(e, 0x140) = u32(pts / s32(u32(w(e, 0x13c))));
    w(e, 0x150) = u32(st / s32(u32(w(e, 0x14c))));

    u8* bd = batch_def_make2(engine::find_named("MAT_stencil"), 1, 5, 0x44, 0x10, w(e, 0x150), w(e, 0x14c));
    w(e, 0x148) = addr_of(bd);
    u8* b = batch_create2(bd);
    w(e, 0x144) = addr_of(b);
    w(b, 0x148) = 1u;
    part_off(p8(w(e, 0x144)), 0x804);

    bd = batch_def_make2(engine::find_named("MAT_chainlink"), 9, 0x52, 0x54, 0x20, w(e, 0x140), w(e, 0x13c));
    w(e, 0x130) = addr_of(bd);
    b = batch_create2(bd);
    w(e, 0x12c) = addr_of(b);
    part_off(b, 0x804);
    part_on(p8(w(e, 0x12c)), 0x1000);
    part_on(p8(w(e, 0x12c)), 0x2000000000000000ull);
    engine::c13_part_mask(ptr<engine::C13Part>(u32(w(e, 0x12c))), 0x40);

    bd = batch_def_make2(engine::find_named("MAT_chainglow"), 9, 0x52, 0x54, 0x20, w(e, 0x140), w(e, 0x13c));
    w(e, 0x138) = addr_of(bd);
    b = batch_create2(bd);
    w(e, 0x134) = addr_of(b);
    part_off(b, 0x804);
    u8* g = p8(w(e, 0x134));
    part_on(g, 0x20000);
    part_off(g, 0x4);
    part_on(g, 0x1000);
    part_on(g, 0x2000000000000000ull);
    engine::c13_part_mask(reinterpret_cast<engine::C13Part*>(g), 0x40);
    g = p8(w(e, 0x134));
    w(g, 0xb8) = 0u;
    w(g, 0xb0) = 0u;
    w(g, 0xb4) = 0u;

    bd = batch_def_make2(engine::find_named("MAT_swordtrail"), 9, 0x52, 0x54, 0x20, 0x10, 1);
    w(e, 0x128) = addr_of(bd);
    b = batch_create2(bd);
    w(e, 0x124) = addr_of(b);
    part_off(b, 0x804);
    b = p8(w(e, 0x124));
    part_on(b, 0x20000);
    part_off(b, 0x4);
    part_on(b, 0x1000);
    w(b, 0xd4) = 3u;
    engine::c13_part_set_layer_mode2(p8(w(e, 0x124)), 2);
    w(e, 0x118) = 0u;
    chained_rewind2(e);
    if (u32(g_00577968) != 0 && (u32(g_00577658) & 0x200)) chained_look_god2(e);
    else chained_look_chaos2(e);
}

}
