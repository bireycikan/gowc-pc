#include "gow1/core/behavior_types.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/model.h"
#include "gow1/engine/model_obj.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
#include "gow1/mem/heap.h"
#include "gow1/game/listener.h"
#include "sdk/cxxrt.h"
#include "gow2/engine/dyna_desc.h"
#include <cmath>
#include <cstring>
#include "gow1/core/trig.h"
#include "gow1/render/view.h"
#include "gow2/game/saved_objs2.h"

namespace gowc::rope { struct Creature; u32 creature_slot14(Creature*); }   // 0x3581e0
#define RET0 reinterpret_cast<void (*)()>(gowc::rope::creature_slot14)

extern "C" {
extern gowc::u8 g_0058ccf0[];
extern gowc::u8 g_005775a4[];
extern gowc::u8 g_00577504[];
extern gowc::be<gowc::u32> g_005752dc;
extern gowc::be<gowc::u32> g_0057667c;
extern gowc::be<gowc::u32> g_00575200[15];
extern gowc::u8 g_00577abc[8];

extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];

}

namespace gowc::mem { Heap* heap_of(u32 addr); }   // 0x2624fc
namespace gowc::engine { struct Instance; void instance_def_release2(Instance* in); }   // 0x24ea98

namespace gowc::engine {
void* find_named_hash2(u32 hash, u8* level);               // 0x232f44
struct PushPullData;
PushPullData* push_pull_data(Hfsm* h);                     // 0xf901c
extern const BehaviourVt k_behaviour_base_vt2;             // 0x5122c8
}

namespace gowc::engine {
struct Actor;
void actor_set_164(Actor* a, f32 v);                       // 0x62228
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
}

namespace gowc::game {
struct SavedObj;
void saved_obj_save2(SavedObj* o);   // 0x39bb30
void saved_obj_load2(SavedObj* o);   // 0x39ba8c
void actor_sleep_tree2(u8* a);                             // 0x65c4c
u32 hfsm_used_up2(engine::Hfsm* h);                        // 0x20b6c
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);   // 0x1fc8c
void actor_effects_stop2(f32 a, f32 b, f32 c, u8* actor, s32 which, u8 flag);   // 0x62934
u8* actor_effects_start2(f32 a, f32 b, f32 c, u8* actor, s32 which);            // 0x62ae8
u32 hit_volumes_has_tag2(u8* hv, const char* name);        // 0xe44dc
void actor_wake_tree2(u8* a);                              // 0x65c4c
void actor_tree_deactivate_10_2(u8* a);                    // 0x66144
void actor_tree_activate_10_2(u8* a);                      // 0x664dc
void reactive_obj_sleep2(u8* o, u32 sleep);                // 0x98abc
u8* visited_record_of2(u32 level);                         // 0xf4648
void reactive_done_b177(u8* o);                            // 0x98804
void reactive8_frame2(u8* o, u32 mode);                    // 0x71b68
f32 damage_scale2(f32 v);                                  // 0x63bd4
f32 reactive_damage_rate2(u8* o, s32);                     // 0x9866c

namespace {
using VFn = void (*)();
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* rel(u8* at_) {
    const u32 o = *reinterpret_cast<be<u32>*>(at_);
    return o ? ptr<u8>(addr_of(at_) + o) : nullptr;
}
template <class R = void, class... A>
R vcall(void* o, u32 slot, A... a) {
    auto* vt = ptr<const VFn>(u32(w(o, 0)));
    return reinterpret_cast<R (*)(void*, A...)>(vt[slot])(o, a...);
}
u8* world_current_level() {
    engine::ObjClass* wc = engine::obj_class_by_index(0x16);
    return p8(wc->vt->slot_48(wc));
}
void* pool_alloc_for(u8* desc, u8* level) {
    mem::Pool* pool = engine::dyna_pool_find(desc, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? mem::pool_alloc(pool) : nullptr;
}
const VFn k_saved_reactive_vt2[] = {reinterpret_cast<VFn>(gowc::game::saved_obj_dtor2), reinterpret_cast<VFn>(gowc::game::saved_reactive_destroy2), reinterpret_cast<VFn>(gowc::game::saved_reactive_kind2), reinterpret_cast<VFn>(gowc::game::saved_data_offset_14_2), reinterpret_cast<VFn>(gowc::game::saved_reactive_data_size2),
                                    reinterpret_cast<VFn>(gowc::game::saved_obj_none_a2), reinterpret_cast<VFn>(gowc::game::saved_obj_none_b2), reinterpret_cast<VFn>(saved_obj_save2), reinterpret_cast<VFn>(gowc::game::saved_live_load2), nullptr};   // 0x512080
}

void reactive_obj_destruct2(u8* o);
void reactive_obj_free2(u8* o);   // 0x99244
void passive_ai_bind2(u8* o, engine::Obj* owner, u32 kind, u32 b);   // 0x8123c
u32 passive_ai_default_anim2(u8* o);                                 // 0x3a1a50
void passive_ai_set_2ee2(u8* o, u32 v);                              // 0x3a1ae4
u32 passive_ai_2ee2(u8* o);                                          // 0x3a1a44
u32 passive_ai_flag_8000_2(u8* o);                                   // 0x3a1b5c
u32 passive_ai_no_take2(u8* o);                                      // 0x3a1b24
void reactive8_bind2(u8* o, engine::Obj* owner, u32 kind, u32 b);    // 0x718b8
void reactive8_destruct2(u8* o);                                     // 0x3a0fb4
void reactive7_destruct2(u8* o);                                     // 0x3a1ab4
void reactive7_delete2(u8* o);                                       // 0x3a1a78
void reactive7_unbind2(u8* o);                                       // 0x80c50
void reactive8_delete2(u8* o);                                       // 0x3a0f78
void reactive8_unbind2(u8* o);                                       // 0x7157c
void creature_release_extra2(u8* c);                                 // 0x9ba40
u32 reactive8_byte_3e8_2(u8* o);                                     // 0x3a0f6c
void reactive8_set_byte_3e8_2(u8* o, u32 v);                         // 0x3a0fe4
void creature_set_state_byte2(u8* c, u32 v);                         // 0x9c27c
u32 reactive8_no_take2(u8* o);                                       // 0x3a100c
u32 reactive8_flag_8000_2(u8* o);                                    // 0x3a1044
void reactive8_setup2(u8* o);                                        // 0x717dc
u32 reactive8_can_leave2(u8* o, u32 state, be<u32>* ok);             // 0x71210
u32 reactive8_can_enter2(u8* o, u32 state, be<u32>* ok);             // 0x71220
u32 reactive8_enter2(u8* o, u32 state, be<u32>* ok);                 // 0x71480
void creature_movement_setup2(f32 scale, f32 shadow, u8* c, u32 flags);   // 0x9ce74
void* std_effects_alloc2(u8* level);                                 // 0xde344
void std_effects_construct2(u8* e);                                  // 0xdddb0
void* creature_alloc2(u8* level);                                    // 0x9b938
void creature_construct2(u8* c, engine::Obj* owner, u8* tmpl, void* brain, u32 player);   // 0x9f120
s32 model_find_joint2(engine::Model* m, u32 hash);                   // 0x256c6c
u32 passive_ai_self_anim2(u8* o);                                    // 0x3a1b0c
void passive_ai_setup2(u8* o);                                       // 0x80e34
void passive_ai_frame2(u8* o, u32 mode);                             // 0x80d20
u32 passive_ai_enter2(u8* o, u32 state, be<u32>* ok, u32 arg);       // 0x80fa0
u32 passive_ai_can_leave2(u8* o, u32 state, be<u32>* ok);            // 0x80ccc
u32 passive_ai_can_enter2(u8* o, u32 state, be<u32>* ok);            // 0x80f10

// @gow2 003a0f20
s32 reactive_slot3_2(u8* o) { return s32(vcall<u32>(o, 11)); }

namespace {
#define R(f) reinterpret_cast<VFn>(f)
const VFn k_reactive_obj_vt2[] = {
    R(reactive_obj_destruct2), R(reactive_obj_free2), R(reactive_damage_rate2), R(reactive_slot3_2), R(engine::listener_slot_4), R(sdk::pure_virtual_called), R(sdk::pure_virtual_called),
    RET0, R(sdk::pure_virtual_called), R(sdk::pure_virtual_called), RET0, RET0, RET0, RET0, R(sdk::pure_virtual_called),
    R(sdk::pure_virtual_called), R(sdk::pure_virtual_called), R(sdk::pure_virtual_called), R(sdk::pure_virtual_called)};   // 0x511d38
const VFn k_reactive7_vt2[] = {
    R(reactive7_destruct2), R(reactive7_delete2), R(reactive_damage_rate2), R(reactive_slot3_2), R(engine::listener_slot_4), R(passive_ai_bind2), R(reactive7_unbind2),
    R(passive_ai_default_anim2), R(passive_ai_set_2ee2), R(passive_ai_2ee2), RET0, R(passive_ai_flag_8000_2),
    R(passive_ai_no_take2), R(passive_ai_self_anim2), R(passive_ai_setup2), R(passive_ai_frame2), R(passive_ai_enter2),
    R(passive_ai_can_leave2), R(passive_ai_can_enter2)};   // 0x511ba0
const VFn k_reactive8_vt2[] = {
    R(reactive8_destruct2), R(reactive8_delete2), R(reactive_damage_rate2), R(reactive_slot3_2), R(engine::listener_slot_4), R(reactive8_bind2),
    R(reactive8_unbind2), RET0,
    R(reactive8_set_byte_3e8_2), R(reactive8_byte_3e8_2), RET0, R(reactive8_flag_8000_2), R(reactive8_no_take2), RET0,
    R(reactive8_setup2), R(reactive8_frame2), R(reactive8_enter2), R(reactive8_can_leave2), R(reactive8_can_enter2)};   // 0x5118a0
#undef R
}

// @gow2 0009866c
f32 reactive_damage_rate2(u8* o, s32) { return damage_scale2(f(rel(p8(w(o, 0xc)) + 8), 8)); }

// @gow2 00098e4c @gow2 00099178
void reactive_obj_construct2(u8* o) {
    w(o, 0) = 0x005113c8u;
    w(o, 8) = 0u;
    w(o, 0x1c) = 1u;
    w(o, 4) = 0u;
    w(o, 0) = addr_of(k_reactive_obj_vt2);
    w(o, 0x20) = 0u;
    w(o, 0x2c) = 0u;
    w(o, 0xc) = 0u;
    w(o, 0x24) = 0u;
    w(o, 0x28) = 0u;
    w(o, 0x18) = (u32(g_005752dc) != 0 || u32(g_0057667c) != 0) ? 5u : 4u;
    auto* n = static_cast<u8*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    u8* head = g_00577abc;
    w(n, 4) = 0u;
    w(n, 8) = addr_of(o);
    const u32 tail = w(head, 4);
    w(n, 0) = addr_of(head);
    w(head, 4) = addr_of(n);
    w(n, 4) = tail;
    w(p8(tail), 0) = addr_of(n);
}

// @gow2 0009931c @gow2 00098740
void reactive_obj_destruct2(u8* o) {
    w(o, 0) = addr_of(k_reactive_obj_vt2);
    u8* head = g_00577abc;
    u8* n = nullptr;
    for (u32 a = w(head, 0); a != addr_of(head); a = w(p8(a), 0)) {
        if (u32(w(p8(a), 8)) == addr_of(o)) {
            n = p8(a);
            break;
        }
    }
    const u32 prev = w(n, 4);
    w(p8(prev), 0) = w(n, 0);
    const u32 next = w(n, 0);
    w(n, 0) = 0u;
    w(p8(next), 4) = prev;
    w(n, 4) = 0u;
    mem::pool_free(mem::g_heaps.pool_12.get(), n);
    w(o, 0) = 0x005113c8u;
}

// @gow2 00099244
void reactive_obj_free2(u8* o) {
    reactive_obj_destruct2(o);
    mem::free_checked(o);
}

// @gow2 00080b34 @gow2 00080b6c
void reactive7_construct2(u8* o) {
    reactive_obj_construct2(o);
    w(o, 0) = addr_of(k_reactive7_vt2);
}

// @gow2 000715f8 @gow2 00071368
void reactive8_construct2(u8* o) {
    reactive_obj_construct2(o);
    w(o, 0) = addr_of(k_reactive8_vt2);
    w(o, 0x30 + 0x44) = 0u;   // 0x11a34
    w(o, 0x30) = 0u;
    at<be<f32>>(o, 0x20) = -1.0f;
    w(o, 0x78) = 0xffffffffu;
}

// @gow2 000981cc
void reactive_obj_set_template2(u8* o, u8* t) {
    w(o, 0xc) = addr_of(t);
    if (t) {
        w(o, 0x10) = addr_of(rel(t));
        w(o, 0x14) = addr_of(rel(t + 4));
        return;
    }
    w(o, 0x14) = 0u;
    w(o, 0x10) = 0u;
}

// @gow2 00099018
u8* reactive_obj_create2(u32 hash) {
    auto* t = static_cast<u8*>(engine::find_named_hash2(hash, nullptr));
    if (!t) return nullptr;
    const u8* kind = rel(t + 4);
    u8* o;
    if (*kind == 7) {
        o = static_cast<u8*>(pool_alloc_for(g_005775a4, world_current_level()));
        reactive7_construct2(o);
    } else if (*kind == 8) {
        o = static_cast<u8*>(pool_alloc_for(g_00577504, world_current_level()));
        reactive8_construct2(o);
        w(o, 0x18) = u32(w(o, 0x18)) | 2u;
    } else {
        return nullptr;
    }
    reactive_obj_set_template2(o, t);
    return o;
}

// @gow2 00098348
u32 reactive_obj_may_enter2(u8* o, u32 state) {
    be<u32> ok = 0u;
    if (!vcall<u32>(o, 18, state, &ok)) return 1;
    return ok;
}

// @gow2 00098288
u32 reactive_obj_may_leave2(u8* o, u32 state) {
    be<u32> ok = 0u;
    if (vcall<u32>(o, 17, state, &ok)) return ok;
    if (u32(w(o, 0x1c)) != 5) return 0;
    return vcall<u32>(o, 11);
}

// @gow2 000983a4
u32 reactive_obj_enter2(u8* o, u32 state, u32 arg) {
    be<u32> ok = 0u;
    if (!reactive_obj_may_enter2(o, state)) return 0;
    if (!vcall<u32>(o, 16, state, &ok, arg)) ok = 1u;
    if (u32(ok)) w(o, 0x1c) = state;
    return ok;
}

// @gow2 00098468
u32 reactive_obj_set_state2(u8* o, u32 state, u32 arg) {
    const s32 cur = s32(u32(w(o, 0x1c)));
    if (s32(state) == cur) return 1;
    if (cur == 4) {
        if (state == 6) return reactive_obj_enter2(o, state, arg);
        if (state != 3) return 0;
        if (!reactive_obj_may_leave2(o, 4)) return 0;
        return reactive_obj_enter2(o, state, arg);
    }
    if (cur > 4) {
        if (cur != 5 || state != 6) return 0;
        if (!reactive_obj_may_leave2(o, 5)) return 0;
        return reactive_obj_enter2(o, state, arg);
    }
    if (cur < 1) return 0;
    if (state == 4) {
        const u32 r = vcall<u32>(o, 12);
        if (!r) return r;
    }
    return reactive_obj_enter2(o, state, arg);
}

// @gow2 0009821c
void reactive_obj_delete2(u8* o) {
    vcall(o, 6);
    vcall(o, 1);
}

// @gow2 00098980
void reactive_obj_wake2(u8* o) {
    actor_wake_tree2(p8(w(o, 4)));
    w(p8(w(p8(w(o, 4)), 4)), 0xf8) = 0u;
    w(o, 0x18) = u32(w(o, 0x18)) | 0x40u;
}

// @gow2 000ec2e0
void hit_volumes_start_now2(f32 t, u8* hv, u32 drop, u8* set);   // 0xebfe8
void hit_volumes_queue2(f32 t, u8* hv, u8* set);                  // 0xe3afc
void hit_volumes_set2(f32 t, void* hv, u8* set, u32 now) {
    if (!set) return;
    auto* b = static_cast<u8*>(hv);
    b[0xba] = 0;
    b[0xb9] = 0xff;
    if (!now) {
        hit_volumes_queue2(1.0f, b, set);
        return;
    }
    hit_volumes_start_now2(t, b, 0, set);
}

u32 hit_volumes_find2(u8* hv, u32 set);   // 0xe46b0
void hit_volumes_drop2(u8* hv, u32 m);     // 0xe55ec

// @gow2 00098a2c
void reactive_obj_hit_move2(u8* o, u32 hash, s32 now) {
    if (void* set = engine::find_named_hash2(hash, nullptr))
        hit_volumes_set2(-1.0f, p8(w(p8(w(o, 4)), 0x1c0)), static_cast<u8*>(set), u32(now));
}

// @gow2 000989d8 @gow2 000464c0 @gow2 0008cb40
void reactive_obj_move_stop2(u8* o, u32 set) {
    u8* hv = p8(w(p8(w(o, 4)), 0x1c0));
    if (const u32 m = hit_volumes_find2(hv, set)) hit_volumes_drop2(hv, m);
}

// @gow2 000986bc
void reactive_obj_animate2(u8* o, u32 anim) {
    if (anim) {
        hit_volumes_set2(-1.0f, p8(w(p8(w(o, 4)), 0x1c0)), p8(anim), 1);
        w(o, 0x18) = u32(w(o, 0x18)) | 8u;
        return;
    }
    w(o, 0x2c) = 0u;
    w(o, 0x18) = u32(w(o, 0x18)) & ~8u;
}

// @gow2 00098a94
void reactive_obj_set_anim2(u8* o, u32 anim) {
    w(o, 0x2c) = anim;
    if (at<be<u16>>(p8(w(o, 0x14)), 2) & 0x4000) return;
    reactive_obj_animate2(o, anim);
}

// @gow2 00098abc
void reactive_obj_sleep2(u8* o, u32 sleep) {
    const u32 fl = w(o, 0x18);
    if (sleep ? (fl & 0x10) != 0 : (fl & 0x10) == 0) return;
    u8* a = p8(w(o, 4));
    u8* in = p8(w(a, 4));
    if (sleep) w(in, 0xec) = u32(w(in, 0xec)) & ((fl & 2) ? 0xfff7ffffu : 0xffffffffu);
    else w(in, 0xec) = u32(w(in, 0xec)) | (((fl >> 1) & 1u) << 19);
    const u32 link = w(in, 0xb8 + u32(g_007eec74[3]) * 4);
    if (link && link != 0x14) {
        auto* anim = ptr<engine::ObjHdr>(link - 0x14);
        engine::ObjClass* cls = engine::obj_class_of(anim);
        if (sleep) cls->vt->deactivate(cls, anim);
        else cls->vt->activate(cls, anim);
    }
    if (sleep) {
        actor_tree_deactivate_10_2(a);
        w(o, 0x18) = u32(w(o, 0x18)) | 0x10u;
    } else {
        actor_tree_activate_10_2(a);
        w(o, 0x18) = u32(w(o, 0x18)) & ~0x10u;
    }
}

// @gow2 00098c74
u32 reactive_obj_target2(u8* o) {
    u32 hero = 0;
    w(o, 0x24) = 0u;
    if (const u32 pl = g_00577968; pl && !(at<be<u16>>(p8(w(o, 0x14)), 2) & 0x2000)) {
        hero = w(p8(pl), 4);
        if (u8* head = p8(w(p8(w(p8(hero), 4)), 0xf4))) {
            for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
                if (!(u32(w(n, 8)) & 0xe0000000u)) {
                    w(o, 0x24) = u32(w(n, 8));
                    break;
                }
            }
        }
    }
    const u32 h = w(o, 0x24);
    u8* hv = p8(w(p8(w(o, 4)), 0x1c0));
    w(hv, 0x48) = h;
    if (h & 0xe0000000u) return hero;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    if (u32(w(e, 0)) != h) return hero;
    u8* t = p8(w(e, 8));
    if (!t) return hero;
    engine::Vec4 v;
    void* const* vt = reinterpret_cast<bep<void* const>*>(t)->get();
    reinterpret_cast<void (*)(engine::Vec4*, u8*, u32)>(vt[32])(&v, t, 0);
    f(hv, 0x20) = f32(v.x);
    f(hv, 0x24) = f32(v.y);
    f(hv, 0x28) = f32(v.z);
    f(hv, 0x2c) = f32(v.w);
    f(hv, 0x5c) = -1.0f;
    return hero;
}

// @gow2 000e3bcc @gow2 000e460c
u32 body_find_named2(u8* body, u32 hash) {
    return addr_of(engine::find_named_hash2(hash, p8(w(p8(w(body, 0x30)), 0xc))));
}

// @gow2 000196a4
void* saved_reactive_alloc2(u32) { return mem::pool_alloc(ptr<mem::Pool>(u32(g_00575200[3]))); }

// @gow2 000f4c34
u32 saved_reactive_find2(u8* in, u8* state, u8* o) {
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, reinterpret_cast<engine::ObjHdr*>(in)));
    u8* r = visited_record_of2(w(lvl, 0x88));
    if (!r) return 0;
    u8* head = r + 0x68;
    const u16 id = at<be<u16>>(p8(w(in, 0x1c)), 0x20);
    for (u32 n = w(head, 0); n != addr_of(head); n = w(p8(n), 0)) {
        u8* e = n ? p8(n - 4) : nullptr;
        if (at<be<u16>>(e, 0x14) != id) continue;
        w(e, 0xc) = addr_of(o);
        if (!u32(w(e, 0x10))) return 0;
        std::memcpy(state, e + 0x16, 20);
        return 1;
    }
    auto* e = static_cast<u8*>(saved_reactive_alloc2(0x2c));
    w(e, 8) = 0u;
    w(e, 4) = 0u;
    saved_obj_dtor2(e);
    w(e, 0xc) = addr_of(o);
    w(e, 0) = addr_of(k_saved_reactive_vt2);
    w(e, 0x10) = 0u;
    at<be<u16>>(e, 0x14) = id;
    const u32 tail = w(r, 0x6c);
    w(e, 4) = addr_of(head);
    w(r, 0x6c) = addr_of(e + 4);
    w(e, 8) = tail;
    w(p8(tail), 0) = addr_of(e + 4);
    return 0;
}

// @gow2 000993e0
void reactive_obj_restore2(u8* o) {
    u8* a = p8(w(o, 4));
    u8 state[20];
    if (!saved_reactive_find2(p8(w(a, 4)), state, o)) return;
    u8* in = p8(w(a, 4));
    auto* m = reinterpret_cast<be<f32>*>(in + 0x20);
    m[12] = at<be<f32>>(state, 0);
    m[13] = at<be<f32>>(state, 4);
    m[14] = at<be<f32>>(state, 8);
    m[15] = 1.0f;
    engine::node_touch(reinterpret_cast<engine::Node*>(in));
    engine::actor_set_164(reinterpret_cast<engine::Actor*>(a), f32(s32(at<be<s16>>(state, 0x12))));
    if (u32(w(o, 0x18)) & 1) return;
    if (!(u32(w(p8(w(a, 4)), 0xec)) & 0x800000)) return;
    if (!(f32(f(a, 0x170)) <= 0.0f)) return;
    if (at<be<u16>>(p8(w(o, 0x14)), 2) & 0x8000) return;
    u8 msg[0x14] = {};
    at<be<u16>>(msg, 0) = 0x405;
    engine::message_post2(engine::obj_class_by_index(0x13), p8(w(a, 4)), msg);
}

// @gow2 000995a8
void reactive_obj_frame2(u8* o, u32 arg) {
    u32 fl = w(o, 0x18);
    if (fl & 4) {
        w(o, 0x18) = fl & ~4u;
        if (!(fl & 1)) reactive_obj_restore2(o);
        if (at<be<u16>>(p8(w(o, 0x14)), 2) & 0x4000) reactive_obj_animate2(o, w(o, 0x2c));
        return;
    }
    if (fl & 0x60) {
        const u32 n = ((fl & 0x60) - 0x20) & 0x60;
        fl = (fl & ~0x60u) | n;
        w(o, 0x18) = fl;
        if (!n) {
            w(p8(w(p8(w(o, 4)), 4)), 0xf8) = 0xffffffffu;
            fl = w(o, 0x18);
        }
    }
    if (fl & 8) {
        if (u8* body = p8(w(p8(w(o, 4)), 0x1c0))) {
            if (u8* cur = p8(w(body, 0xb0))) {
                u8* p = p8(w(o, 0x2c));
                const u32 anim = p ? addr_of(rel(p)) : 0u;
                if (anim != u32(w(cur, 0x6c))) {
                    w(o, 0x2c) = 0u;
                    fl &= ~8u;
                    w(o, 0x18) = fl;
                }
            }
        }
    }
    if (fl & 0x10) return;
    vcall(o, 15, arg);
}

}

namespace gowc::engine {

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
using VFn = void (*)();
template <class R = void, class... A>
R rcall(void* o, u32 slot, A... a) {
    auto* vt = ptr<const VFn>(u32(w(o, 0)));
    return reinterpret_cast<R (*)(void*, A...)>(vt[slot])(o, a...);
}

struct Reactive2 : Behaviour {
    bep<u8> object;            // 0x04
    HfsmState root;            // 0x08
    HfsmChildState s[4];       // 0x0c
    HfsmState last;            // 0x2c
    be<u32> _30;               // 0x30
    bep<HfsmState> last_parent;   // 0x34
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Reactive2, root, 0x08);
GOWC_OFFSET(Reactive2, last, 0x2c);
#pragma clang diagnostic pop
GOWC_SIZE(Reactive2, 0x38);

using HandleFn = HfsmState* (*)(HfsmState*, Hfsm*, HfsmMsg*);
using ExitFn = void (*)(HfsmState*, HfsmState*, Hfsm*, HfsmMsg*);
#define HF(a) reinterpret_cast<HandleFn>(a)
#define EF(a) reinterpret_cast<ExitFn>(a)
}
}

namespace gowc::foe {
void enemy1_exit_none(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);   // 0x3add70
void enemy1_child_exit(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);  // 0x3add7c
void enemy1_data_child_exit(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);   // 0x3b331c
}

namespace gowc::game {
void reactive_obj_frame2(u8* o, u32 arg);   // 0x995a8
}

namespace gowc::engine {
HfsmState* reactive_root_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* reactive_idle_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* reactive_s1_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* reactive_s2_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* reactive_s3_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* reactive_done_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
void reactive_destruct2(Behaviour* b);
void reactive_destroy2(Behaviour* b);
HfsmState* reactive_enter2(Behaviour* b, Hfsm* h, HfsmMsg*);

namespace {
const BehaviourVt k_reactive_vt2 = {reactive_destruct2, reactive_destroy2, reactive_enter2};   // 0x512950
const HfsmStateVt k_reactive_root_vt2 = {reactive_root_handle2, foe::enemy1_exit_none};   // 0x512988
const HfsmStateVt k_reactive_state_vt2[5] = {
    {reactive_idle_handle2, foe::enemy1_child_exit},   // 0x512998
    {reactive_s1_handle2, foe::enemy1_child_exit},     // 0x5129a8
    {reactive_s2_handle2, foe::enemy1_child_exit},     // 0x5129b8
    {reactive_s3_handle2, foe::enemy1_child_exit},     // 0x5129c8
    {reactive_done_handle2, foe::enemy1_data_child_exit},   // 0x5129d8
};
}

namespace {
Reactive2* reactive_of(Hfsm* h) { return ptr<Reactive2>(u32(w(h, 0x2c))); }
void exit_current(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    HfsmState* cur = ptr<HfsmState>(u32(w(h, 0x30)));
    cur->vt->exit(cur, self, h, msg);
}
HfsmState* parent_of(HfsmState* self) { return static_cast<HfsmChildState*>(self)->parent.get(); }
HfsmState* sibling(HfsmState* root, u32 off) { return reinterpret_cast<HfsmState*>(reinterpret_cast<u8*>(root) + off); }
HfsmState* to_parent(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    HfsmState* p = parent_of(self);
    return p->vt->handle(p, h, msg);
}
u32 msg_word(HfsmMsg* msg, u32 off) { return w(msg, off); }
HfsmState* reactive_finish(HfsmState* self, u8* o) {
    HfsmState* root = parent_of(self);
    reinterpret_cast<u8*>(root)[0x28] = 4;
    game::reactive_done_b177(o);
    game::actor_tree_deactivate_10_2(p8(w(o, 4)));
    game::actor_sleep_tree2(p8(w(o, 4)));
    return sibling(root, 0x24);
}
}

// @gow2 003b3474
HfsmState* reactive_root_handle2(HfsmState*, Hfsm* h, HfsmMsg* msg) {
    u8* o = reactive_of(h)->object.get();
    switch (u16(msg->type)) {
    case 0x7a: {
        const u32 fl = w(o, 0x18);
        if ((fl & 4) && !(fl & 1)) game::reactive_obj_restore2(o);
        return nullptr;
    }
    case 0x415:
        w(o, 0x28) = msg_word(msg, 4);
        return nullptr;
    case 0x3fb: {
        u8* a = p8(w(o, 4));
        u8* body = p8(w(a, 0x1c0));
        if (rcall<u32>(a, 28)) return nullptr;
        if (!(at<be<u16>>(p8(w(o, 0x10)), 0xe) & 8)) {
            if (u32(w(body, 0xb0)) && f32(f(p8(w(body, 0x30)), 0x170)) <= 0.0f) return nullptr;
            if (game::hit_volumes_has_tag2(body, "SCR_ExplodeDeath")) return nullptr;
        }
        game::reactive_obj_hit_move2(o, msg_word(msg, 4), s32(msg_word(msg, 8)));
        return nullptr;
    }
    case 0x42f:
        game::reactive_obj_move_stop2(o, msg_word(msg, 4));
        return nullptr;
    case 0x433: {
        u8* a = p8(w(o, 4));
        w(a, 0x16c) = u32(w(a, 0x16c)) | 0x40000u;
        return nullptr;
    }
    case 0x434: {
        u8* a = p8(w(o, 4));
        w(a, 0x16c) = u32(w(a, 0x16c)) & ~0x40000u;
        return nullptr;
    }
    case 0x3f9:
    case 0x3fa:
        if (msg_word(msg, 0x10) != u32(w(p8(w(o, 4)), 4)) || msg_word(msg, 4) != addr_of(o))
            game::reactive_obj_sleep2(o, u16(msg->type) == 0x3f9 ? 1u : 0u);
        return nullptr;
    case 0x42a:
        game::actor_effects_start2(-1.0f, 0.0f, 0.0f, p8(w(o, 4)), s32(msg_word(msg, 4)) - 1);
        return nullptr;
    case 0x42c:
        game::actor_effects_stop2(-1.0f, 0.0f, 0.0f, p8(w(o, 4)), s32(msg_word(msg, 4)) - 1, 1);
        return nullptr;
    default:
        return nullptr;
    }
}

// @gow2 003b3378
HfsmState* reactive_idle_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) == 100 && game::reactive_obj_set_state2(reactive_of(h)->object.get(), 3, 0)) {
        exit_current(self, h, msg);
        return sibling(parent_of(self), 0xc);
    }
    return to_parent(self, h, msg);
}

// @gow2 003b3be0
HfsmState* reactive_s1_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* o = reactive_of(h)->object.get();
    const u16 type = msg->type;
    if (type == 100) {
        game::reactive_obj_frame2(o, 0);
        return nullptr;
    }
    if (type == 0x407) {
        if (game::reactive_obj_set_state2(o, 4, 0)) {
            exit_current(self, h, msg);
            return sibling(parent_of(self), 0x14);
        }
    } else if (type == 0x3f0 || type == 0x412) {
        if (game::reactive_obj_set_state2(o, 5, 0)) {
            exit_current(self, h, msg);
            o = reactive_of(h)->object.get();
            const u32 handle = w(o, 0x28);
            const u32 entry = u32(g_00577518) + (handle & 0x1ff) * 12 + 8;
            if (u32(*ptr<be<u32>>(entry)) == handle) {
                if (const u32 target = *ptr<be<u32>>(entry + 4)) {
                    u8 m[0x14] = {};
                    at<be<u16>>(m, 0) = 0x405;
                    message_post2(obj_class_by_index(0x13), ptr<void>(target), m);
                }
            }
            return sibling(parent_of(self), 0x1c);
        }
    } else if (type == 0x405) {
        if (game::reactive_obj_set_state2(o, 6, 0)) {
            exit_current(self, h, msg);
            return reactive_finish(self, reactive_of(h)->object.get());
        }
    }
    return to_parent(self, h, msg);
}

// @gow2 003b3804
HfsmState* reactive_s2_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* o = reactive_of(h)->object.get();
    const u16 type = msg->type;
    if (type == 100) {
        game::reactive_obj_frame2(o, 1);
        if (game::reactive_obj_set_state2(reactive_of(h)->object.get(), 3, 0)) {
            exit_current(self, h, msg);
            return sibling(parent_of(self), 0xc);
        }
    } else if (type == 0x3f0 || type == 0x405 || type == 0x412) {
        if (game::reactive_obj_set_state2(o, 6, 0)) {
            exit_current(self, h, msg);
            o = reactive_of(h)->object.get();
            game::script_event_post2(0x416, 0, 0, 0, w(p8(w(o, 4)), 4));
            return reactive_finish(self, reactive_of(h)->object.get());
        }
    }
    return to_parent(self, h, msg);
}

// @gow2 003b3ed8
HfsmState* reactive_s3_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) == 100) {
        game::reactive_obj_frame2(reactive_of(h)->object.get(), 2);
        if (game::reactive_obj_set_state2(reactive_of(h)->object.get(), 6, 0)) {
            exit_current(self, h, msg);
            return reactive_finish(self, reactive_of(h)->object.get());
        }
    }
    return to_parent(self, h, msg);
}

// @gow2 003b376c
HfsmState* reactive_done_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* st = reinterpret_cast<u8*>(self);
    if (u16(msg->type) != 100) {
        HfsmState* p = ptr<HfsmState>(u32(w(st, 8)));
        return p->vt->handle(p, h, msg);
    }
    if (!st[4]) game::hfsm_used_up2(h);
    st[4] = u8(st[4] - 1);
    return nullptr;
}

// @gow2 000faef4
void reactive_free2(Behaviour* b) {
    if (mem::Pool* pool = dyna_pool_find(g_0058ccf0 + 4, mem::heap_of(addr_of(b)))) mem::pool_free(pool, b);
}

// @gow2 003b3b7c
void reactive_destruct2(Behaviour* bb) {
    auto* b = static_cast<Reactive2*>(bb);
    b->vt = &k_reactive_vt2;
    if (u8* o = b->object.get()) game::reactive_obj_delete2(o);
    b->object = nullptr;
    b->vt = &k_behaviour_base_vt2;
}

// @gow2 003b3b08
void reactive_destroy2(Behaviour* b) {
    reactive_destruct2(b);
    reactive_free2(b);
}

// @gow2 000fb09c
HfsmState* reactive_enter2(Behaviour* bb, Hfsm* h, HfsmMsg*) {
    auto* b = static_cast<Reactive2*>(bb);
    auto* d = reinterpret_cast<u8*>(push_pull_data(h));
    u8* o = game::reactive_obj_create2(u32(w(d, 0)));
    b->object = o;
    d = reinterpret_cast<u8*>(push_pull_data(h));
    rcall(o, 5, &h->obj, u32(at<be<u16>>(d, 0xc)), u32(at<be<u16>>(d, 6)));
    d = reinterpret_cast<u8*>(push_pull_data(h));
    rcall(b->object.get(), 8, u32(d[0x16]));
    game::reactive_obj_wake2(b->object.get());
    o = b->object.get();
    if (!(u32(w(o, 0x18)) & 1)) {
        u8 state[20] = {};
        if (game::saved_reactive_find2(p8(w(p8(w(o, 4)), 4)), state, o)) {
            if (!(state[15] & 8)) return &b->s[0];
            o = b->object.get();
        } else {
            o = b->object.get();
        }
    }
    d = reinterpret_cast<u8*>(push_pull_data(h));
    u32 anim = game::body_find_named2(p8(w(p8(w(o, 4)), 0x1c0)), u32(w(d, 8)));
    if (!anim) anim = rcall<u32>(b->object.get(), 7);
    game::reactive_obj_set_anim2(b->object.get(), anim);
    return &b->s[0];
}

// @gow2 000faf58
Reactive2* reactive_alloc2(u8* level) {
    mem::Pool* pool = dyna_pool_find(g_0058ccf0 + 4, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? static_cast<Reactive2*>(mem::pool_alloc(pool)) : nullptr;
}

// @gow2 000fafa8
void* reactive_create2(behavior::BehaviorType*) {
    ObjClass* wc = obj_class_by_index(0x16);
    Reactive2* o = reactive_alloc2(p8(wc->vt->slot_48(wc)));
    o->root.vt = &k_reactive_root_vt2;
    o->vt = &k_reactive_vt2;
    o->object = nullptr;
    for (int i = 0; i < 4; ++i) {
        o->s[i].vt = &k_reactive_state_vt2[i];
        o->s[i].parent = &o->root;
    }
    o->last_parent = &o->root;
    o->last.vt = &k_reactive_state_vt2[4];
    return o;
}

}

namespace gowc::game {

// @gow2 00071230
void reactive8_pick_anim2(u8* o, s32 id) {
    u8* list = p8(w(o, 0x14)) + 0xc;
    const u32 word = w(list, 0);
    const u32 count = word & 0xfff;
    u8* table = word ? ptr<u8>(addr_of(list) + u32(s32(word) >> 12)) : nullptr;
    for (u32 i = 0; i < count; ++i) {
        u8* e = rel(table + 4 * i);
        if (s32(u32(w(e, 0))) != id) continue;
        w(o, 0x30) = addr_of(e);
        const char* name = reinterpret_cast<const char*>(rel(e + 4));
        if (name == nullptr || name[0] == 0) return;
        auto* model = ptr<engine::Model>(u32(w(p8(w(p8(w(o, 4)), 4)), 0xfc)));
        w(o, 0x78) = u32(model_find_joint2(model, engine::name_hash(name, 0)));
        return;
    }
}

// @gow2 000711c4
void reactive8_set_play2(u8* o, u32 play, f32 rate) {
    if (play) {
        w(o, 0x18) = (u32(w(o, 0x18)) | 0x100u) & ~0x200u;
        if (rate >= 0.0f) *reinterpret_cast<be<f32>*>(o + 0x20) = rate;
        return;
    }
    w(o, 0x18) = (u32(w(o, 0x18)) & ~0x100u) | 0x200u;
}

// @gow2 0007165c
void scr_grid_run2(engine::C4Obj* co) {
    u8* so = reinterpret_cast<u8*>(co);
    const u32 h = w(so, 0x64);
    u8* d = p8(w(so, 0x6c));
    u8* c = nullptr;
    if (!(h & 0xe0000000u)) {
        u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
        if (u32(w(e, 0)) == h) c = p8(w(e, 8));
    }
    u8* o = c ? p8(w(c, 0x1b0)) : nullptr;
    if (o) {
        switch (d[0x14]) {
        case 2: reactive8_set_play2(o, 1, f32(*reinterpret_cast<be<f32>*>(d + 0x10))); break;
        case 3: reactive8_set_play2(o, 0, -1.0f); break;
        case 1: {
            const f32 v = *reinterpret_cast<be<f32>*>(d + 0x10);
            reactive8_pick_anim2(o, (v == v && v < 2147483648.0f && v >= -2147483648.0f) ? s32(v)
                                                                                         : (v > 0.0f ? 0x7fffffff : s32(0x80000000u)));
            break;
        }
        default: break;
        }
    }
    *reinterpret_cast<be<s16>*>(so + 0x2a) = -1;
}

// @gow2 000718b8
void reactive8_bind2(u8* o, engine::Obj* owner, u32, u32 b) {
    u8* tmpl = p8(w(o, 0xc));
    u8* brain = static_cast<u8*>(std_effects_alloc2(world_current_level()));
    std_effects_construct2(brain);
    u8* c = static_cast<u8*>(creature_alloc2(world_current_level()));
    creature_construct2(c, owner, tmpl, brain, 0);
    w(o, 4) = addr_of(c);
    if (c) w(c, 0x1b0) = addr_of(o);
    u8* ac = p8(vcall<u32>(c, 13));
    ac[0xe6] = 0xff;
    const s8 n = s8(ac[0xe6] + 1);
    ac[0xe6] = u8(n);
    ac[0xe2 + n] = u8(b);
    w(c, 0x278) = 0x00a00000u;
    reactive8_pick_anim2(o, s32(u32(w(p8(w(o, 0x14)), 8))));
    w(o, 0x24) = 0u;
    vcall(o, 14);
    reactive_obj_set_state2(o, 2, 0);
}

// @gow2 003a0f6c
u32 reactive8_byte_3e8_2(u8* o) { return p8(w(o, 4))[0x3e8]; }
// @gow2 003a1044
u32 reactive8_flag_8000_2(u8* o) { return u32(w(p8(w(o, 4)), 0x16c)) & 0x8000u; }
// @gow2 003a100c
u32 reactive8_no_take2(u8* o) {
    return (u16(at<be<u16>>(rel(p8(w(p8(w(o, 4)), 8))), 0xe)) & 0x80) ? 0u : 1u;
}
// @gow2 00071210
u32 reactive8_can_leave2(u8*, u32, be<u32>* ok) {
    *ok = 1u;
    return 0;
}
// @gow2 00071220
u32 reactive8_can_enter2(u8*, u32, be<u32>* ok) {
    *ok = 1u;
    return 0;
}

// @gow2 000717dc
void reactive8_setup2(u8* o) {
    if (u8* b = rel(p8(w(o, 0xc)) + 8)) {
        const f32 v0 = f(b, 0), v1 = f(b, 4);
        f(p8(w(o, 4)), 0x174) = (v1 <= v0) ? v0 : v1;
        engine::actor_set_164(reinterpret_cast<engine::Actor*>(p8(w(o, 4))), v0);
    }
    u8* in = p8(w(p8(w(o, 4)), 4));
    const u32 low = (u16(at<be<u16>>(p8(w(o, 0x14)), 2)) & 1) ? 1u : 2u;
    w(in, 0xec) = (u32(w(in, 0xec)) & ~3u) | low;
    creature_movement_setup2(f(p8(w(o, 0x10)), 0x18), 4.0f, p8(w(o, 4)), 0);
}

// @gow2 00071480
u32 reactive8_enter2(u8* o, u32 state, be<u32>* ok) {
    *ok = 1u;
    if (state != 5) return 0;
    u8* c = p8(w(o, 4));
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x8000u;
    engine::actor_set_164(reinterpret_cast<engine::Actor*>(p8(w(o, 4))), 0.0f);
    if (u8* brain = p8(vcall<u32>(p8(w(o, 4)), 16))) vcall(brain, 6, p8(w(o, 4)));
    *ok = 1u;
    return 1;
}

// @gow2 003a0fe4
void reactive8_set_byte_3e8_2(u8* o, u32 v) { creature_set_state_byte2(p8(w(o, 4)), v); }

// @gow2 003a0fb4
void reactive8_destruct2(u8* o) {
    w(o, 0) = addr_of(k_reactive8_vt2);
    reactive_obj_destruct2(o);
}

// @gow2 00071420
void reactive8_free2(u8* o) {
    if (mem::Pool* pool = engine::dyna_pool_find(g_00577504, mem::heap_of(addr_of(o)))) mem::pool_free(pool, o);
}

// @gow2 003a0f78
void reactive8_delete2(u8* o) {
    w(o, 0) = addr_of(k_reactive8_vt2);
    reactive_obj_destruct2(o);
    reactive8_free2(o);
}

// @gow2 0007157c
void reactive8_unbind2(u8* o) {
    if (!w(o, 4)) return;
    creature_release_extra2(p8(w(o, 4)));
    if (u8* c = p8(w(o, 4))) vcall(c, 1);
    w(o, 4) = 0u;
}

// @gow2 003a1ab4
void reactive7_destruct2(u8* o) {
    w(o, 0) = addr_of(k_reactive7_vt2);
    reactive_obj_destruct2(o);
}

// @gow2 00080ba4
void reactive7_free2(u8* o) {
    if (mem::Pool* pool = engine::dyna_pool_find(g_005775a4, mem::heap_of(addr_of(o)))) mem::pool_free(pool, o);
}

// @gow2 003a1a78
void reactive7_delete2(u8* o) {
    reactive7_destruct2(o);
    reactive7_free2(o);
}

// @gow2 0007b830
void passive_release_extra2(u8* a) {
    if (const u32 in = w(a, 0x2d4)) {
        engine::instance_def_release2(ptr<engine::Instance>(in));
        w(a, 0x2d4) = 0u;
    }
}

// @gow2 00080c50
void reactive7_unbind2(u8* o) {
    if (!w(o, 4)) return;
    passive_release_extra2(p8(w(o, 4)));
    if (u8* c = p8(w(o, 4))) vcall(c, 1);
    w(o, 4) = 0u;
}

namespace {
u32 packed_base2(u8* word) {
    const s32 v = s32(u32(w(word, 0)));
    return v != 0 ? u32(v >> 12) + addr_of(word) : 0u;
}
u32 rel_slot2(u32 slot) {
    const u32 v = w(p8(slot), 0);
    return v != 0 ? v + slot : 0u;
}
f32 half_to_f32_2(u16 h) {
    const u32 bits = ((u32(h) << 16) & 0x80000000u) | ((u32(h) << 13) & 0x0fffe000u);
    f32 v;
    std::memcpy(&v, &bits, 4);
    const u32 k = 0x07800000u;
    f32 kf;
    std::memcpy(&kf, &k, 4);
    return v / kf;
}
}

// @gow2 00011a4c
void look_choice_add2(u8* choice, u8* node) {
    if (s32(u32(w(node, 4))) < 0) return;
    const u32 n = w(choice, 0x44);
    if (n > 15) return;
    w(choice + n * 4, 4) = addr_of(node);
    w(choice, 0x44) = n + 1;
}

// @gow2 00011a84
void look_node_frame2(const engine::Mat4* m, u8* node, engine::Mat4* out) {
    *out = *m;
    const f32 hx = half_to_f32_2(u16(at<be<u16>>(node, 0xa)));
    const f32 hy = half_to_f32_2(u16(at<be<u16>>(node, 0xc)));
    const f32 hz = half_to_f32_2(u16(at<be<u16>>(node, 0xe)));
    f32 a[16];
    for (int i = 0; i < 16; ++i) a[i] = f32(m->m[i]);
    const f32 x = std::fma(hz, a[8], std::fma(hx, a[0], hy * a[4]));
    const f32 y = std::fma(hz, a[9], std::fma(hx, a[1], hy * a[5]));
    const f32 z = std::fma(hz, a[10], std::fma(hx, a[2], hy * a[6]));
    out->m[12] = std::fma(x, 16.0f, a[12]);
    out->m[13] = std::fma(y, 16.0f, a[13]);
    out->m[14] = std::fma(z, 16.0f, a[14]);
    out->m[15] = a[15] + 0.0f;
}

// @gow2 00011c30
void look_node_test2(u8* choice, const engine::Mat4* m, engine::Vec4 tv, u8* node) {
    engine::Mat4 inv;
    render::mat4_inverse_affine(&inv, m);
    f32 v[16];
    for (int i = 0; i < 16; ++i) v[i] = f32(inv.m[i]);
    const struct { f32 x, y, z, w; } t = {f32(tv.x), f32(tv.y), f32(tv.z), f32(tv.w)};
    const f32 lx = std::fma(t.w, v[12], std::fma(t.z, v[8], std::fma(t.x, v[0], t.y * v[4])));
    const f32 lz = std::fma(t.w, v[14], std::fma(t.z, v[10], std::fma(t.x, v[2], t.y * v[6])));
    const u8 axes = node[9];
    f32 a = 0.0f, b = 0.0f;
    if (axes == 2 || axes == 3 || axes == 1) {
        if (axes == 2) {
            a = lx;
            b = std::fma(t.w, v[13], std::fma(t.z, v[9], std::fma(v[1], t.x, t.y * v[5])));
        } else if (axes == 3) {
            a = lx;
            b = lz;
        } else {
            a = lz;
            b = lx;
        }
        if (!(b >= 0.0f)) return;
    }
    const f32 depth = f32(f(node, 0x14)) * 16.0f;
    if (depth < b) return;
    const f32 half = f32(f(node, 0x10)) * 16.0f * 0.5f;
    if (-half > a) return;
    if (!(a <= half)) return;
    look_choice_add2(choice, node);
    f32 an = 0.0f, bn = 1.0f;
    const f32 len = std::sqrt(std::fma(b, b, a * a));
    if (len > 9.999999747378752e-05f) {
        an = a / len;
        bn = b / len;
    }
    const s32 cnt = s32(u32(w(node, 0x18)) & 0xfff);
    for (s32 i = 0; i < cnt; ++i) {
        const u32 slot = packed_base2(node + 0x18) + u32(i) * 4;
        u8* c = p8(rel_slot2(slot));
        if (c[0] == 2) {
            engine::Mat4 cm;
            look_node_frame2(m, c, &cm);
            look_node_test2(choice, &cm, tv, c);
            continue;
        }
        if (c[0] != 1) continue;
        bool in = false;
        if (node[8] == 0) {
            if (!(f32(f(c, 8)) * 16.0f <= b)) continue;
            in = b <= f32(f(c, 0xc)) * 16.0f;
        } else if (node[8] == 1) {
            const f32 t1 = f32(f(c, 8)) / 360.0f * 6.2831854820251465f;
            const f32 c1 = math::sin_cos(t1, 1);
            const f32 s1 = math::sin_cos(t1, 0);
            if (!(std::fma(an, c1, -(bn * s1)) >= 0.0f)) continue;
            const f32 t2 = f32(f(c, 0xc)) / 360.0f * 6.2831854820251465f;
            const f32 c2 = math::sin_cos(t2, 1);
            const f32 s2 = math::sin_cos(t2, 0);
            in = std::fma(bn, s2, -(an * c2)) >= 0.0f;
        } else {
            continue;
        }
        if (in) look_choice_add2(choice, c);
    }
}

// @gow2 0001205c
u8* look_choice2(u8* choice, const engine::Mat4* eye, engine::Vec4 t) {
    w(choice, 0x44) = 0u;
    u8* def = p8(w(choice, 0));
    engine::Mat4 m;
    look_node_frame2(eye, def + 8, &m);
    look_node_test2(choice, &m, t, def + 8);
    def = p8(w(choice, 0));
    const s32 nrules = s32(u32(w(def, 0x24)) & 0xfff);
    u8* best = nullptr;
    s32 best_n = 0;
    const u32 rules = packed_base2(def + 0x24);
    for (s32 i = 0; i < nrules; ++i) {
        u8* r = p8(rules + u32(i) * 8);
        const s32 need = s32(u32(w(r, 0)) & 0xfff);
        if (need <= 0) continue;
        const u32 ids = packed_base2(r);
        const u32 found = w(choice, 0x44);
        s32 j = 0;
        for (; j < need; ++j) {
            const u32 id = w(p8(ids + u32(j) * 4), 0);
            if (found == 0) break;
            u32 k = 0;
            for (; k < found; ++k)
                if (u32(w(p8(w(choice + k * 4, 4)), 4)) == id) break;
            if (k == found) break;
        }
        if (j != need) continue;
        if (need > best_n) {
            best = r;
            best_n = need;
        }
    }
    return best;
}

// @gow2 00071b68
void reactive8_frame2(u8* o, u32 mode) {
    u8* c = p8(w(o, 4));
    u8* hv = p8(w(c, 0x1c0));
    const u32 tgt = reactive_obj_target2(o);
    bool look = true;
    u8* head = hv + 0xa8;
    if (p8(w(head, 0)) != head) {
        u32 all = 8;
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) all &= p8(w(p8(w(n, 8)), 0x6c))[4];
        if (!all && !(u32(w(o, 0x18)) & 0x100)) look = false;
    }
    if (look && u32(g_00576758) == 0) {
        f(o, 0x20) = f32(f(o, 0x20)) - f32(g_0056bafc[0]) * f32(g_0056baf0);
        if (!(f32(f(o, 0x20)) >= 0.0f) && !(u32(w(o, 0x18)) & 0x200) && tgt) {
            engine::Mat4 m;
            const s32 j = s32(u32(w(o, 0x78)));
            if (j < 0) {
                m = at<engine::Mat4>(c, 0x50);
            } else {
                u8* model = p8(w(p8(w(c, 4)), 0xfc));
                if (u64(at<be<u64>>(model, 0x40)) == u64(engine::g_xform_stamp))
                    m = *ptr<engine::Mat4>(u32(w(model, 0x54)) + u32(j) * 0x40);
                else
                    engine::model_joint_world(&m, reinterpret_cast<engine::Model*>(model), j);
            }
            engine::Mat4 n;
            engine::mat4_orthonormalize(&n, &m);
            m = n;
            for (int k = 8; k < 12; ++k) m.m[k] = -f32(n.m[k]);
            engine::Vec4 tp;
            tp.x = f(p8(tgt), 0x80);
            tp.y = f(p8(tgt), 0x84);
            tp.z = f(p8(tgt), 0x88);
            tp.w = f(p8(tgt), 0x8c);
            u8* res = look_choice2(o + 0x30, &m, tp);
            if (!res) {
                f(o, 0x20) = -1.0f;
            } else {
                const s32 cnt = s32(u32(w(res, 4)) & 0xfff);
                u8* lw = res + 4;
                for (s32 i = 0; i < cnt; ++i) {
                    const s32 packed = s32(u32(w(lw, 0)));
                    const u32 list = packed != 0 ? u32(packed >> 12) + addr_of(lw) : 0u;
                    const u32 slot = list + u32(i) * 4;
                    const u32 r = w(p8(slot), 0);
                    u8* e = p8(r != 0 ? r + slot : 0u);
                    if (e[0] != 1) continue;
                    reactive_obj_hit_move2(o, w(e, 4), 1);
                    f(o, 0x20) = f(e, 8);
                }
                w(o, 0x18) = u32(w(o, 0x18)) & ~0x100u;
            }
        }
    }
    u8* b = p8(vcall<u32>(p8(w(o, 4)), 12));
    c = p8(w(o, 4));
    f(b, 0x20) = -f32(f(c, 0x70));
    f(b, 0x24) = -f32(f(c, 0x74));
    f(b, 0x28) = -f32(f(c, 0x78));
    w(b, 0x2c) = 0u;
    c = p8(w(o, 4));
    f(b, 0) = -f32(f(c, 0x70));
    f(b, 4) = -f32(f(c, 0x74));
    f(b, 8) = -f32(f(c, 0x78));
    f(b, 0xc) = -f32(f(c, 0x7c));
    for (u32 k = 0x10; k < 0x20; k += 4) w(b, k) = 0u;
    if (mode == 0) {
        vcall(p8(w(o, 4)), 2, 1u);
    } else if (mode == 1) {
        vcall(p8(w(o, 4)), 2, 4u);
    } else if (mode == 2) {
        if (vcall<s32>(p8(w(o, 4)), 2, 2u)) w(p8(w(o, 4)), 0x16c) = u32(w(p8(w(o, 4)), 0x16c)) | 0x8000u;
    }
}

// @gow2 000ec450
void hit_volumes_set_named2(u8* hv, u32 hash, s32 now) {
    u8* level = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(ptr<u8>(u32(*reinterpret_cast<be<u32>*>(hv + 0x30))) + 0xc)));
    auto* set = static_cast<u8*>(engine::find_named_hash2(hash, level));
    hit_volumes_set2(-1.0f, hv, set, u32(now));
}

}

namespace gowc::game {
u32 saved_reactive_vt_addr2() { return addr_of(k_saved_reactive_vt2); }
}

namespace gowc::game {
u32 object_level2(u32 obj);
void actor_show_marker2(u8* a, u32 on, s32 which);   // 0x66874

// @gow2 00098878
void reactive_level_gone2(engine::ObjClass* level) {
    u8* head = g_00577abc;
    for (u32 n = w(head, 0); n != addr_of(head);) {
        u8* o = p8(w(p8(n), 8));
        n = w(p8(n), 0);
        u8* actor = p8(w(o, 4));
        engine::vcall<void>(actor, 9, level);
        if (object_level2(w(actor, 4)) == addr_of(level)) actor_show_marker2(actor, 0, -1);
    }
}

}
