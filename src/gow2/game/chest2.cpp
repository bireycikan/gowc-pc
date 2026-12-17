#include "gow1/core/behavior_types.h"
#include "gow1/core/trig.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
#include "gow1/game/listener.h"
#include "gow1/mem/heap.h"
#include "gow2/engine/dyna_desc.h"
#include "sdk/cxxrt.h"
#include "sdk/libc.h"
#include <cstdio>
#include "gow2/game/creature_slots2.h"
#include "gow2/game/saved_objs2.h"

namespace gowc::game { void actor_push2(gowc::u8* a, gowc::engine::Vec4 v, gowc::u32 hard); }   // 0x63d00
namespace gowc::game { gowc::s32 combat_collision_report2(); }   // 0xeed64
namespace gowc::game { void hero_item_pickup2(gowc::u8* p, gowc::u32 item, gowc::u32 note); }   // 0x8e75c
namespace gowc::rope { struct Creature; u32 creature_slot14(Creature*); }   // 0x3581e0
#define RET0 reinterpret_cast<void (*)()>(gowc::rope::creature_slot14)

extern "C" {
extern gowc::u8 g_0057755c[];
extern gowc::u8 g_0058bab8[];
extern gowc::u8 g_0058cc60[];
extern gowc::be<gowc::u32> g_005752dc;
extern gowc::be<gowc::u32> g_0057667c;
extern gowc::be<gowc::u32> g_00575200[15];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
void behaviour_base_destruct2(gowc::engine::Behaviour*); void behaviour_base_destroy2(gowc::engine::Behaviour*);
void phys_actor_set_time_none2(gowc::u8*, float); float phys_actor_f_zero2(const gowc::u8*); float phys_actor_f_two2(const gowc::u8*); float phys_actor_f_half2(const gowc::u8*);

}
namespace gowc::orb { void orb_emitter_spawn2(gowc::u8* em, gowc::u8* from, gowc::engine::Vec4 at, gowc::engine::Vec4 to, gowc::u32 no_weapon); }   // 0xc5c04
namespace gowc::game { void actor_place2(gowc::u8* a, const gowc::engine::Mat4* m); }   // 0x656b4
namespace gowc::game { void actor_destruct2(gowc::u8* a); }   // 0x67208
namespace gowc::game { gowc::engine::Vec4* phys_actor_aim_point2(gowc::engine::Vec4* out, gowc::u8* a, gowc::u32 head); }   // 0x6424c

namespace gowc::mem { Heap* heap_of(u32 addr); }   // 0x2624fc

namespace gowc::engine {
be<f32>* vec4_set_up(be<f32>* v);                          // 0x3a0e78
void* find_named2(const char* name, u8* level);            // 0x23301c
void* find_named_hash2(u32 hash, u8* level);               // 0x232f44
struct PushPullData;
PushPullData* push_pull_data(Hfsm* h);                     // 0xf901c
u32 anim_play_clip2(f32 blend, Obj* anim, u32 clip, be<u32>* out, u32, s32 a, s32 b);   // 0x20f384
f32 anim_player_time2(void* anim);                         // 0x20f250
f32 anim_player_length2(void* anim);                       // 0x20ea10
void anim_player_update2(Obj* anim);                       // 0x20e67c
void model_alloc_joint_flags2(Model* m);                   // 0x257b0c
}
namespace gowc::game {
s32 actor_hurt2(gowc::u8* c, gowc::f32 dmg);   // 0x66bbc
}
namespace gowc::game {
u8 hero_item_count2(u8* player, u32 item);                 // 0x89890
u32 hero_item_max2(u8* player, u32 item);                  // 0x89984
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);   // 0x1fc8c
}

namespace gowc::foe {
void enemy1_exit_none(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);   // 0x3add70
void enemy1_child_exit(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);  // 0x3add7c
}

namespace gowc::game {
struct SavedObj;
void saved_obj_save2(SavedObj* o);   // 0x39bb30
void saved_obj_load2(SavedObj* o);   // 0x39ba8c
void actor_construct2(u8* a, engine::Obj* owner, void* tmpl);   // 0x64a90
void actor_parts_init2(u8* a);                                  // 0x65b30
void actor_reset2(u8* a);                                       // 0x6733c
void actor_stop2(u8* a);                                        // 0x636ec
u32 coll_obj_set_query2(const be<u32>* q);                      // 0x22f7f0
s32 model_find_joint2(engine::Model* m, u32 hash);              // 0x256c6c
u8* visited_record_of2(u32 level);                              // 0xf4648

// @gow2 003a1158
u8* chest_grab_handles2(u8* c) { return ptr<u8>(u32(*reinterpret_cast<be<u32>*>(c + 0x1fc))); }
// @gow2 003a1130
u8* chest_slot33_2(u8* c) { return ptr<u8>(u32(*reinterpret_cast<be<u32>*>(c + 0x1e0))); }

namespace {
using VFn = void (*)();
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* rel(u8* at) {
    const u32 o = *reinterpret_cast<be<u32>*>(at);
    return o ? at + s32(o) : nullptr;
}
u8* world_current_level() {
    engine::ObjClass* wc = engine::obj_class_by_index(0x16);
    return p8(wc->vt->slot_48(wc));
}
void* pool_alloc_for(u8* desc, u8* level) {
    mem::Pool* pool = engine::dyna_pool_find(desc, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? mem::pool_alloc(pool) : nullptr;
}
template <class R = void, class... A>
R vcall(void* o, u32 slot, A... a) {
    auto* vt = ptr<const VFn>(u32(w(o, 0)));
    return reinterpret_cast<R (*)(void*, A...)>(vt[slot])(o, a...);
}

constexpr u32 kChestAlwaysOn = 0x80000000u;
constexpr u32 kChestFirstFrame = 0x10;
constexpr u32 kChestOpen = 2;
constexpr u32 kChestHasIdle = 1;
}

// @gow2 00224db8
// @lib gow2 00373190 stricmp
s32 anim_record_find_name2(u8* record, const char* name, s32 any_kind) {
    const u32 mask = any_kind == 0 ? 0x40u : 0x20u;
    const u16 groups = at<be<u16>>(record, 0x12);
    s32 first = 0;
    for (u32 g = 0; g < groups; ++g) {
        u8* grp = record + u32(w(record, 0x18 + 4 * g));
        const s32 n = s32(u32(w(grp, 0xc)));
        if ((mask & u32(w(grp, 8))) != 0 && n != 0) {
            for (s32 i = 0; i < n; ++i) {
                const char* a = reinterpret_cast<const char*>(grp + u32(w(grp, 0x34 + 4 * u32(i))) + 0x24);
                if (sdk::stricmp(a, name) == 0) return i + first;
            }
        }
        if (g + 1 == groups) break;
        first += s32(u32(w(grp, 0xc)));
    }
    return -1;
}

u8* move_hit_event2(u8* m, u32 vh, s32 kind, s32* out, s32 tied);   // 0xe6188
void move_note_hit2(u8* m, u32 vh, const u8* e, s32 r);             // 0xe33c8
void move_count_hit2(u8* m);                                        // 0xe3448

// @gow2 000783e4
u32 chest_attacked2(u8* c, u8* attacker, s32 kind) {
    u8* player = p8(w(attacker, 0x1c0));
    if (!player) return 0xb;
    u8* in = p8(w(c, 4));
    if (w(in, 0xb0) == w(attacker, 4)) return 0xb;
    u32 victim = 0;
    if (const u32 head = w(in, 0xf4)) {
        for (u32 n = w(p8(head), 0); n != head; n = w(p8(n), 0)) {
            if ((u32(w(p8(n), 8)) & 0xe0000000u) == 0) {
                victim = w(p8(n), 8);
                break;
            }
        }
    }
    u8* list = player + 0xa8;
    for (u32 n = w(list, 0); n != addr_of(list); n = w(p8(n), 0)) {
        u8* move = p8(w(p8(n), 8));
        s32 step = 0;
        const u8* e = move_hit_event2(move, victim, kind, &step, 0);
        if (!e) continue;
        move_note_hit2(move, victim, e, step);
        move_count_hit2(move);
        f(c, 0x200) = 1.0f;
        w(c, 0x210) = u32(w(c, 0x210)) | 8u;
        break;
    }
    return 0xb;
}

// @gow2 00077b9c
void chest_play2(u8* c, s32 which) {
    u8* anim = p8(w(c, 0x1f8));
    s32 clip = 0;
    if (which == 0 || which == 1 || which == 2) {
        u8* field = p8(w(c, 0x1e0)) + (which == 1 ? 0x10 : which == 0 ? 0xc : 0x14);
        clip = anim_record_find_name2(p8(w(anim, 0x1c)), reinterpret_cast<const char*>(rel(field)), 0);
        if (clip == -1) return;
    }
    engine::anim_play_clip2(-1.0f, reinterpret_cast<engine::Obj*>(anim), u32(clip), nullptr, 0, 1, 0);
    w(c, 0x1f0) = u32(which);
}

// @gow2 00077cb0
void chest_close2(u8* c) {
    if (p8(w(c, 0x1e0))[0x46] & 2) {
        be<u32> q[9] = {};
        q[0] = 0x303u;
        q[2] = u32(reinterpret_cast<uintptr_t>(&game::combat_collision_report2));
        q[5] = u32(w(c, 4));
        q[7] = addr_of(c);
        coll_obj_set_query2(q);
    }
    u8* in = p8(w(c, 4));
    w(in, 0xec) = u32(w(in, 0xec)) | 0x80400000u;
    if (u32(w(c, 0x210)) & kChestHasIdle) {
        chest_play2(c, 2);
        f(p8(w(c, 0x1f8)), 0x2c) = 1.0f;
        f(c, 0x200) = 1.0f;
    } else {
        chest_play2(c, 0);
        w(p8(w(c, 0x1f8)), 0x2c) = 0u;
        w(c, 0x200) = 0u;
    }
    w(c, 0x1f4) = 0u;
    w(c, 0x210) = u32(w(c, 0x210)) & 0x7ffffff1u;
    w(c, 0x20c) = 0u;
    w(c, 0x1e4) = 0u;
    w(c, 0x1e8) = 0u;
}

// @gow2 000e2960
void* grab_handles_alloc2(u8* level) { return pool_alloc_for(g_0058bab8, level); }

// @gow2 000e27d4
// @lib gow2 00373638 sprintf
void grab_handles_find2(u8* h, engine::Model* model) {
    w(h, 0x28) = 0u;
    for (s32 i = 0;; ++i) {
        char name[32];
        std::snprintf(name, sizeof name, "handle%1d", s32(u32(w(h, 0x28))) + 1);
        const s32 joint = model_find_joint2(model, engine::name_hash(name, 0));
        if (joint == -1 && i > 0) break;
        const u32 n = w(h, 0x28);
        w(h, 0x28) = n + 1;
        w(h, 8 + 4 * n) = u32(joint);
        if (i == 7) break;
    }
    if (u32(w(h, 0x28)) == 1 && s32(u32(w(h, 8))) == -1) w(h, 0x28) = 0u;
    f(h, 0x2c) = 1.0f;
    w(h, 0x38) = 0u;
    f(h, 0x30) = 2.0f;
    f(h, 0x34) = 0.3f;
}

// @gow2 000e2760
void grab_handles_set2(u8* h, u8* block) {
    w(h, 4) = addr_of(block);
    f(h, 0x2c) = f(block, 4);
    f(h, 0x30) = f(block, 8);
    f(h, 0x34) = math::sin_cos((f32(f(block, 0xc)) / 180.0f) * 3.1415927f, 1);
    f(h, 0x38) = f(block, 0x10);
}

namespace {
u16 instance_node_id(u8* in) { return at<be<u16>>(p8(w(in, 0x1c)), 0x20); }
s32 trunc_word(f32 v) { return s32(v); }
const VFn k_saved_chest_vt2[] = {
    reinterpret_cast<VFn>(gowc::game::saved_obj_dtor2), reinterpret_cast<VFn>(gowc::game::saved_chest_destroy2), reinterpret_cast<VFn>(gowc::game::saved_chest_kind2), reinterpret_cast<VFn>(gowc::game::saved_data_offset_14_2), reinterpret_cast<VFn>(gowc::game::saved_chest_data_size2),
    reinterpret_cast<VFn>(gowc::game::saved_obj_none_a2), reinterpret_cast<VFn>(gowc::game::saved_obj_none_b2), reinterpret_cast<VFn>(saved_obj_save2), reinterpret_cast<VFn>(gowc::game::saved_live_load2), nullptr, nullptr, nullptr};   // 0x5120e0
extern const VFn k_saved_obj_vt2[];
}

// @gow2 00019704
void* saved_chest_alloc2(u32) { return mem::pool_alloc(ptr<mem::Pool>(u32(g_00575200[5]))); }

// @gow2 0001ba84
bool saved_chest_matches2(u8* o, u8* in) {
    if (at<be<u16>>(o, 0x14) != instance_node_id(in)) return false;
    if (s16(at<be<u16>>(o, 0x16)) != s16(trunc_word(f(in, 0x50)))) return false;
    if (s16(at<be<u16>>(o, 0x18)) != s16(trunc_word(f(in, 0x54)))) return false;
    return ((u32(trunc_word(f(in, 0x58))) ^ at<be<u16>>(o, 0x1a)) & 0xffff) == 0;
}

// @gow2 0001bb2c @gow2 0001abb4
void saved_chest_construct2(u8* o, u8* in) {
    w(o, 4) = 0u;
    w(o, 8) = 0u;
    saved_obj_dtor2(o);
    w(o, 0) = addr_of(k_saved_chest_vt2);
    w(o, 0x10) = 0u;
    w(o, 0xc) = 0u;
    at<be<u16>>(o, 0x14) = instance_node_id(in);
    at<be<u16>>(o, 0x16) = u16(trunc_word(f(in, 0x50)));
    at<be<u16>>(o, 0x18) = u16(trunc_word(f(in, 0x54)));
    at<be<u16>>(o, 0x1a) = u16(trunc_word(f(in, 0x58)));
}

// @gow2 000f521c
u32 saved_chest_find2(u8* in, u8* state, u8* c) {
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, reinterpret_cast<engine::ObjHdr*>(in)));
    u8* r = visited_record_of2(w(lvl, 0x88));
    if (!r) return 0;
    u8* head = r + 0x58;
    for (u32 n = w(head, 0); n != addr_of(head); n = w(p8(n), 0)) {
        u8* o = n ? p8(n - 4) : nullptr;
        if (!saved_chest_matches2(o, in)) continue;
        w(o, 0xc) = addr_of(c);
        if (u32(w(o, 0x10)) == 0) return 0;
        *state = o[0x1c];
        return 1;
    }
    auto* o = static_cast<u8*>(saved_chest_alloc2(0x20));
    saved_chest_construct2(o, in);
    w(o, 0xc) = addr_of(c);
    const u32 tail = w(r, 0x5c);
    w(r, 0x5c) = addr_of(o + 4);
    w(o, 4) = addr_of(head);
    w(o, 8) = tail;
    w(p8(tail), 0) = addr_of(o + 4);
    return 0;
}

void chest_destruct2(u8* c);
void chest_delete2(u8* c);
void chest_reset2(u8* c, u32);
u32 chest_frame2(u8* c);

namespace {
const VFn k_chest_vt2[] = {
    reinterpret_cast<VFn>(chest_destruct2), reinterpret_cast<VFn>(chest_delete2), reinterpret_cast<VFn>(chest_frame2),
    reinterpret_cast<VFn>(chest_reset2), reinterpret_cast<VFn>(engine::vec4_set_up), reinterpret_cast<VFn>(gowc::game::actor_place2),
    reinterpret_cast<VFn>(actor_stop2), reinterpret_cast<VFn>(phys_actor_ret0_7_2), reinterpret_cast<VFn>(phys_actor_none_a2), reinterpret_cast<VFn>(phys_actor_nop_9_2), reinterpret_cast<VFn>(actor_hurt2), reinterpret_cast<VFn>(gowc::game::actor_push2),
    RET0, RET0, RET0, reinterpret_cast<VFn>(chest_grab_handles2), RET0, reinterpret_cast<VFn>(phys_actor_nop_17_2), reinterpret_cast<VFn>(phys_actor_nop_18_2), reinterpret_cast<VFn>(phys_actor_none_b2),
    reinterpret_cast<VFn>(phys_actor_ret0_20_2), reinterpret_cast<VFn>(phys_actor_can_act2), reinterpret_cast<VFn>(phys_actor_set_time_none2), reinterpret_cast<VFn>(phys_actor_f_zero2), reinterpret_cast<VFn>(phys_actor_f_two2), reinterpret_cast<VFn>(phys_actor_f_half2), reinterpret_cast<VFn>(phys_actor_zero_26_2), reinterpret_cast<VFn>(phys_actor_one_27_2),
    reinterpret_cast<VFn>(phys_actor_ret0_a2), reinterpret_cast<VFn>(phys_actor_ret0_b2), reinterpret_cast<VFn>(phys_actor_ret0_c2), reinterpret_cast<VFn>(phys_actor_ret0_d2), reinterpret_cast<VFn>(game::phys_actor_aim_point2), reinterpret_cast<VFn>(chest_slot33_2)};
}
void grab_handles_destruct2(u8* h);
void grab_handles_delete2(u8* h);
extern void (*const k_grab_handles_vt2[2])();
void (*const k_grab_handles_vt2[2])() = {reinterpret_cast<void (*)()>(grab_handles_destruct2),
                                         reinterpret_cast<void (*)()>(grab_handles_delete2)};   // 0x5119a0

// @gow2 000e2900
void grab_handles_free2(u8* h) {
    if (mem::Pool* pool = engine::dyna_pool_find(g_0058bab8, mem::heap_of(addr_of(h)))) mem::pool_free(pool, h);
}
// @gow2 003a1124
void grab_handles_destruct2(u8* h) { w(h, 0) = addr_of(k_grab_handles_vt2); }
// @gow2 003a10f4
void grab_handles_delete2(u8* h) {
    w(h, 0) = addr_of(k_grab_handles_vt2);
    grab_handles_free2(h);
}

// @gow2 00078100
void chest_load_template2(u8* c) {
    u8* t = p8(w(c, 0x1e0));
    grab_handles_set2(p8(w(c, 0x1fc)), t + 0x18);
    if (u8* anim = p8(w(c, 0x1f8))) {
        if (anim_record_find_name2(p8(w(anim, 0x1c)), reinterpret_cast<const char*>(rel(t + 0x14)), 0) != -1)
            w(c, 0x210) = u32(w(c, 0x210)) | kChestHasIdle;
    }
    w(c, 0x1f0) = 0xffffffffu;
}

// @gow2 000781a8
void chest_reset2(u8* c, u32) {
    actor_reset2(c);
    chest_load_template2(c);
}

// @gow2 000781dc
void chest_free2(u8* c) {
    mem::Pool* pool = engine::dyna_pool_find(g_0057755c, mem::heap_of(addr_of(c)));
    if (pool) mem::pool_free(pool, c);
}

// @gow2 000782b4 @gow2 00078324
void chest_destruct2(u8* c) {
    w(c, 0) = addr_of(k_chest_vt2);
    if (u8* h = p8(w(c, 0x1fc))) vcall(h, 1);
    game::actor_destruct2(c);
}

// @gow2 00078240
void chest_delete2(u8* c) {
    chest_destruct2(c);
    chest_free2(c);
}

// @gow2 00078394
void* chest_alloc2(u8* level) { return pool_alloc_for(g_0057755c, level); }

// @gow2 00077dc0
void chest_init2(u8* c, u8* t, u32 arg) {
    u8* in = p8(w(c, 4));
    w(in, 0xf8) = 0xffffffffu;
    actor_parts_init2(c);
    w(c, 0x1e0) = addr_of(t);
    auto* model = ptr<engine::Model>(u32(w(in, 0xfc)));
    w(c, 0x1f8) = w(model, 0x8c);
    for (u32 i = 0; i < 16; ++i) f(c, 0x10 + 4 * i) = f(in, 0x20 + 4 * i);
    if (u8* c32 = p8(w(c, 0x1ac))) f(c32, 0x130) = 4.0f;
    u8* h = p8(w(c, 0x1fc));
    if (!h) {
        h = static_cast<u8*>(grab_handles_alloc2(world_current_level()));
        w(h, 4) = 0u;
        w(h, 0) = addr_of(k_grab_handles_vt2);
        w(c, 0x1fc) = addr_of(h);
    }
    grab_handles_find2(h, model);
    w(c, 0x210) = u32(w(c, 0x210)) | kChestFirstFrame;
    vcall(c, 3, 0u);
    w(c, 0x20c) = 0u;
    w(c, 0x200) = 0u;
    w(c, 0x1ec) = arg & 0x7fff;
    w(c, 0x1f4) = 0u;
    w(c, 0x1e4) = 0u;
    w(c, 0x1e8) = 0u;
    const u8 type = t[0x45];
    w(c, 0x208) = 0xffffffffu;
    w(c, 0x204) = type == 6 ? 2u : u32(type);
    chest_close2(c);
    bool open = (arg & 0x8000) != 0;
    if (!open && !(u32(w(c, 0x210)) & kChestAlwaysOn)) {
        u8 saved = 0;
        open = saved_chest_find2(in, &saved, c) != 0 && saved != 0;
    }
    if (open) w(c, 0x210) = u32(w(c, 0x210)) | kChestOpen;
    w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 1;
}

namespace {
constexpr u32 kChestGiving = 4;
constexpr u32 kChestForceOpen = 8;
constexpr u32 kChestFull = 0x20;

struct ChestLight2 {
    const char* joint;
    s32 kind;
};
const ChestLight2 k_chest_lights2[9] = {
    {"magic", 3}, {"magic2", 3}, {"health", 2}, {"health2", 2}, {"power", 4},
    {"power2", 4}, {"subweapon", 5}, {"subweapon2", 5}, {"plain", 1},
};

f32 frame_dt() { return f32(g_0056bafc[0]) * f32(g_0056baf0); }
void instance_unpickable(u8* c) {
    u8* in = p8(w(c, 4));
    w(in, 0xec) = u32(w(in, 0xec)) & ~0x400000u;
}
u8* player_ent() { return p8(u32(g_00577968)); }
bool item_wanted(u8* c) {
    const s32 have = s32(hero_item_count2(player_ent(), p8(w(c, 0x1e0))[0x44]));
    return have < s32(hero_item_max2(player_ent(), p8(w(c, 0x1e0))[0x44]));
}
}

void stat_add2(u32 which, s32 n);   // 0xce150

// @gow2 000777cc
void chest_show_kind2(u8* c, s32 kind) {
    auto* m = ptr<engine::Model>(u32(w(p8(w(c, 4)), 0xfc)));
    for (const ChestLight2& l : k_chest_lights2) {
        const s32 j = model_find_joint2(m, engine::name_hash(l.joint, 0));
        if (j < 0) continue;
        if (!m->joint_flags) engine::model_alloc_joint_flags2(m);
        const s32 x = l.kind ^ kind;
        const s32 sign = x >> 31;
        m->joint_flags.get()[j] = u32((sign ^ x) - sign - 1) >> 31;
    }
}

// @gow2 000778b4
void chest_pick_kind2(u8* c) {
    u8* t = p8(w(c, 0x1e0));
    const u8 type = t[0x45];
    s32 kind;
    if (type == 6) {
        if (s32(u32(w(c, 0x18c))) < 0) {
            const f32 timer = f(c, 0x20c) - frame_dt();
            f(c, 0x20c) = timer;
            if (timer < 0.0f) {
                f(c, 0x20c) = f32(f(t, 0x40));
                kind = s32(u32(w(c, 0x204)));
                for (u32 n = 0; n < 4; ++n) {
                    const s32 k = (kind - 1) % 4;
                    kind = k + 2;
                    w(c, 0x204) = u32(kind);
                    if (rel(t + 0x2c + 4 * u32(k % 4))) break;
                }
                goto show;
            }
        }
    } else if (type != 0 && !(u32(w(c, 0x210)) & kChestFull)) {
        const u8 item = t[0x44];
        if ((item == 8 || item == 9) && g_00577968 && !item_wanted(c)) {
            kind = 4;
            w(c, 0x204) = 4u;
            w(c, 0x210) = u32(w(c, 0x210)) | kChestFull;
            goto show;
        }
    }
    kind = s32(u32(w(c, 0x204)));
show:
    if (s32(u32(w(c, 0x208))) == kind) return;
    w(c, 0x208) = u32(kind);
    if (kind != 0) chest_show_kind2(c, kind);
}

// @gow2 00077a7c
void chest_post_progress2(f32 t, f32 len, f32 speed, u8* c) {
    s32 pct;
    if (len <= 0.0f) {
        pct = 100;
    } else {
        pct = s32((t * 100.0f) / len + 0.5f);
        if (pct <= 0) {
            pct = 0;
        } else if (pct > 99) {
            pct = len <= t ? 100 : 99;
        }
    }
    const s32 sp = s32(speed * 100.0f);
    if (s32(u32(w(c, 0x1e4))) == pct && s32(u32(w(c, 0x1e8))) == sp) return;
    w(c, 0x1e4) = u32(pct);
    w(c, 0x1e8) = u32(sp);
    u32 inst = 0;
    if (u8* l = p8(w(c, 0x188))) inst = w(l, 4);
    w(c, 0x1f4) = inst;
    script_event_post2(0x3ff, w(c, 0x1ec), u32(pct), u32(sp), inst);
}

// @gow2 00077758
void chest_give_orbs2(u8* c, u8* orbs) {
    u8* in = p8(w(c, 4));
    engine::Vec4 pos;
    pos.x = f(in, 0x50);
    pos.y = f(in, 0x54);
    pos.z = f(in, 0x58);
    pos.w = f(in, 0x5c);
    gowc::orb::orb_emitter_spawn2(orbs, in, pos, pos, 0);
}

// @gow2 000785c4
u32 chest_frame2(u8* c) {
    {
        auto* hdr = ptr<engine::ObjHdr>(u32(w(c, 0x1f8)));
        if (!(u32(at<be<u16>>(hdr, 4)) & 4)) vcall(engine::obj_class_of(hdr), 6, hdr);
    }
    const u32 f0 = w(c, 0x210);
    if (f0 & kChestFirstFrame) {
        w(c, 0x210) = f0 & ~kChestFirstFrame;
        if (f0 & kChestOpen) {
            instance_unpickable(c);
            u8* anim = p8(w(c, 0x1f8));
            const char* anim2 = reinterpret_cast<const char*>(rel(p8(w(c, 0x1e0)) + 0x10));
            chest_play2(c, anim_record_find_name2(p8(w(anim, 0x1c)), anim2, 0) == -1 ? 0 : 1);
            f(p8(w(c, 0x1f8)), 0x2c) = 100.0f;
            engine::anim_player_update2(ptr<engine::Obj>(u32(w(c, 0x1f8))));
            chest_pick_kind2(c);
            return 0;
        }
    }
    const f32 t = engine::anim_player_time2(p8(w(c, 0x1f8)));
    const f32 len = engine::anim_player_length2(p8(w(c, 0x1f8)));

    if (u32(w(c, 0x210)) & kChestOpen) {
        if (!(t >= len) && !(u32(w(c, 0x210)) & kChestForceOpen)) return 0;
        instance_unpickable(c);
        f32 timer;
        bool tick;
        if (f(c, 0x200) > 0.0f) {
            u8* tm = p8(w(c, 0x1e0));
            if (tm[0x44] != 0) f(c, 0x200) = -f32(f(tm, 0x3c));
            timer = -0.5f;
            f(c, 0x20c) = timer;
            tick = true;
        } else {
            timer = f(c, 0x20c);
            tick = !(timer >= 0.0f);
        }
        if (tick) {
            const f32 nt = frame_dt() + timer;
            f(c, 0x20c) = nt;
            if (nt >= 0.0f) {
                chest_show_kind2(c, 1);
                w(c, 0x208) = 1u;
            }
        }
        if (!(u32(w(c, 0x210)) & kChestGiving)) return 0;
        const f32 sp = f(c, 0x200);
        if (sp >= 0.0f) return 0;
        const f32 ns = frame_dt() + sp;
        f(c, 0x200) = ns;
        if (!(ns >= 0.0f)) return 0;
        if (!(u32(w(c, 0x210)) & kChestFull)) {
            const u8 item = p8(w(c, 0x1e0))[0x44];
            if (item != 0 && g_00577968 && item_wanted(c))
                hero_item_pickup2(player_ent(), p8(w(c, 0x1e0))[0x44], w(c, 0x1ec));
        }
        w(c, 0x210) = u32(w(c, 0x210)) & ~kChestGiving;
        return 0;
    }

    chest_pick_kind2(c);
    s32 cur;
    if (s32(u32(w(c, 0x18c))) == -1) {
        if (t > 0.0f) {
            if (s32(u32(w(c, 0x1f0))) != 0) goto keep_playing;
            instance_unpickable(c);
            f(c, 0x200) = -4.0f;
        }
        cur = s32(u32(w(c, 0x1f0)));
    } else {
        if ((u32(w(c, 0x210)) & kChestHasIdle) && s32(u32(w(c, 0x1f0))) == 2) chest_play2(c, 0);
        cur = s32(u32(w(c, 0x1f0)));
        f(c, 0x200) = 1.0f;
    }
    if (cur == 0 && ((t >= len && f(c, 0x200) > 0.0f) || (u32(w(c, 0x210)) & kChestForceOpen))) {
        chest_play2(c, 1);
        w(c, 0x210) = u32(w(c, 0x210)) | kChestOpen;
        f(p8(w(c, 0x1f8)), 0x2c) = 1.0f;
        u8* orbs = nullptr;
        bool max_shards = (u32(w(c, 0x210)) & kChestFull) != 0;
        if (!max_shards && p8(w(c, 0x1e0))[0x44] != 0 && g_00577968) max_shards = !item_wanted(c);
        if (max_shards) orbs = static_cast<u8*>(engine::find_named2("ORBE_MaxShardChest", nullptr));
        if (!orbs) {
            u8* tm = p8(w(c, 0x1e0));
            const s32 i = tm[0x45] == 6 ? (s32(u32(w(c, 0x204))) - 2) % 4 : 0;
            orbs = rel(tm + 0x2c + 4 * i);
        }
        if (orbs) chest_give_orbs2(c, orbs);
        if (w(c, 0x204) != 0u) stat_add2(8, 1);
        w(c, 0x210) = u32(w(c, 0x210)) | kChestGiving;
        chest_post_progress2(1.01f, 1.0f, 1.0f, c);
        return 0;
    }
keep_playing: {
    f32 speed = f(c, 0x200);
    if (speed < 0.0f) {
        if (t == 0.0f) {
            u8* in = p8(w(c, 4));
            w(in, 0xec) = u32(w(in, 0xec)) | 0x80400000u;
            chest_post_progress2(t, len, f(c, 0x200), c);
            if (u32(w(c, 0x210)) & kChestHasIdle) {
                chest_play2(c, 2);
                speed = 1.0f;
            } else {
                speed = 0.0f;
            }
            f(c, 0x200) = speed;
        }
        f(p8(w(c, 0x1f8)), 0x2c) = speed;
        return 0;
    }
    f(p8(w(c, 0x1f8)), 0x2c) = speed;
    chest_post_progress2(t, len, f(c, 0x200), c);
    return 0;
}
}

// @gow2 00078bac @gow2 00078c48
void chest_construct2(u8* c, engine::Obj* owner, u8* t, u32 arg) {
    actor_construct2(c, owner, nullptr);
    w(c, 0) = addr_of(k_chest_vt2);
    w(c, 0x210) = (u32(g_005752dc) != 0 || u32(g_0057667c) != 0) ? kChestAlwaysOn : 0u;
    w(c, 0x1fc) = 0u;
    chest_init2(c, t, arg);
}

}
namespace gowc::game { u32 hfsm_used_up2(engine::Hfsm* h); }   // 0x20b6c

namespace gowc::engine {

void io_csm_listener_destruct2(u8* l);
void io_csm_listener_delete2(u8* l);
HfsmState* io_csm_closed_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* io_csm_opened_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);

namespace {
using VFn = void (*)();
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* world_current_level() {
    ObjClass* wc = obj_class_by_index(0x16);
    return p8(wc->vt->slot_48(wc));
}

struct IoCsm2 : Behaviour {
    bep<const ListenerFn> listener_vt;   // 0x04
    bep<u8> target;                      // 0x08
    be<u32> _0c;                         // 0x0c
    bep<u8> object;                      // 0x10
    HfsmState root;                      // 0x14
    HfsmChildState closed;               // 0x18
    HfsmChildState opened;               // 0x20
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(IoCsm2, root, 0x14);
GOWC_OFFSET(IoCsm2, opened, 0x20);
#pragma clang diagnostic pop
GOWC_SIZE(IoCsm2, 0x28);

struct IoCsmData2 {
    be<u32> hash;   // 0x00
    be<u32> arg;    // 0x04
};

HfsmState* io_csm_root_handle2(HfsmState*, Hfsm*, HfsmMsg*) { return nullptr; }
s32 io_csm_listener_slot_5(void*) { return 0; }

#define LF(f) reinterpret_cast<ListenerFn>(f)
const ListenerFn k_io_csm_listener_vt2[6] = {
    LF(io_csm_listener_destruct2), LF(io_csm_listener_delete2), LF(listener_slot_2), LF(listener_slot_4),
    LF(listener_slot_4), LF(io_csm_listener_slot_5)};   // 0x512628
#undef LF
const HfsmStateVt k_io_csm_root_vt2 = {io_csm_root_handle2, foe::enemy1_exit_none};   // 0x512648
const HfsmStateVt k_io_csm_closed_vt2 = {io_csm_closed_handle2, foe::enemy1_child_exit};   // 0x512658
const HfsmStateVt k_io_csm_opened_vt2 = {io_csm_opened_handle2, foe::enemy1_child_exit};   // 0x512668

void delete_owned(u8* chest) {
    if (chest) reinterpret_cast<void (*)(u8*)>(ptr<const VFn>(u32(w(chest, 0)))[1])(chest);
}
}

// @gow2 003ade34
void io_csm_listener_destruct2(u8* l) {
    u8* c = p8(w(l, 4));
    w(l, 0) = addr_of(k_io_csm_listener_vt2);
    delete_owned(c);
    w(l, 0) = addr_of(k_listener_base_vt);
}
// @gow2 003adea0
void io_csm_listener_delete2(u8* l) {
    io_csm_listener_destruct2(l);
    mem::free_checked(l);
}

void io_csm_destruct2(Behaviour* bb);
void io_csm_destroy2(Behaviour* bb);
HfsmState* io_csm_enter2(Behaviour* bb, Hfsm* h, HfsmMsg*);

namespace {
const BehaviourVt k_io_csm_vt2 = {io_csm_destruct2, io_csm_destroy2, io_csm_enter2};   // 0x5125f0
}
extern const BehaviourVt k_behaviour_base_vt2;
const BehaviourVt k_behaviour_base_vt2 = {behaviour_base_destruct2,
                                          behaviour_base_destroy2,
                                          reinterpret_cast<HfsmState* (*)(Behaviour*, Hfsm*, HfsmMsg*)>(
                                              sdk::pure_virtual_called)};   // 0x5122c8

// @gow2 003ae4b0
void io_csm_destruct2(Behaviour* bb) {
    auto* b = static_cast<IoCsm2*>(bb);
    b->vt = &k_io_csm_vt2;
    b->listener_vt = k_io_csm_listener_vt2;
    delete_owned(b->target.get());
    b->listener_vt = k_listener_base_vt;
    b->vt = &k_behaviour_base_vt2;
}

// @gow2 000f910c
void io_csm_free2(void* b) {
    if (mem::Pool* pool = dyna_pool_find(g_0058cc60 + 4, mem::heap_of(addr_of(b)))) mem::pool_free(pool, b);
}

// @gow2 003ae418
void io_csm_destroy2(Behaviour* bb) {
    io_csm_destruct2(bb);
    io_csm_free2(bb);
}

namespace {
void io_csm_start2(IoCsm2* b, Hfsm* h) {
    auto* data = reinterpret_cast<IoCsmData2*>(push_pull_data(h));
    const u32 arg = data->arg;
    auto* t = static_cast<u8*>(find_named_hash2(data->hash, nullptr));
    if (!t) t = static_cast<u8*>(find_named2("CSM_Default", nullptr));
    if (u8* c = b->object.get()) {
        game::chest_init2(c, t, arg);
    } else {
        auto* n = static_cast<u8*>(game::chest_alloc2(world_current_level()));
        game::chest_construct2(n, &h->obj, t, arg);
        b->object = n;
    }
    u8* c = b->object.get();
    b->target = c;
    if (c) w(c, 0x1b0) = addr_of(&b->listener_vt);
}
IoCsm2* io_csm_of(Hfsm* h) { return ptr<IoCsm2>(u32(w(h, 0x2c))); }
HfsmState* current_state(Hfsm* h) { return ptr<HfsmState>(u32(w(h, 0x30))); }
IoCsm2* io_csm_of_root(HfsmState* root) { return reinterpret_cast<IoCsm2*>(reinterpret_cast<u8*>(root) - 0x14); }
}

// @gow2 000f91c0
HfsmState* io_csm_enter2(Behaviour* bb, Hfsm* h, HfsmMsg*) {
    auto* b = static_cast<IoCsm2*>(bb);
    io_csm_start2(b, h);
    return &b->closed;
}

// @gow2 003ae118
HfsmState* io_csm_closed_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    IoCsm2* b = io_csm_of(h);
    HfsmState* parent = static_cast<HfsmChildState*>(self)->parent.get();
    const u16 type = msg->type;
    if (type == 100) {
        u8* c = b->target.get();
        reinterpret_cast<u32 (*)(u8*, u32)>(ptr<const ListenerFn>(u32(w(c, 0)))[2])(c, 1);
        return nullptr;
    }
    if (type == 0x3f7) {
        game::chest_close2(b->object.get());
        return nullptr;
    }
    if (type == 0x3f9) return nullptr;
    if (type == 0x40c || type == 0x3f1) {
        HfsmState* cur = current_state(h);
        cur->vt->exit(cur, self, h, msg);
        game::hfsm_used_up2(h);
        return &io_csm_of_root(parent)->opened;
    }
    if (type == 0x7c) {
        HfsmState* cur = current_state(h);
        cur->vt->exit(cur, self, h, msg);
        io_csm_start2(b, h);
        return &io_csm_of_root(parent)->closed;
    }
    return parent->vt->handle(parent, h, msg);
}

// @gow2 003adf24
HfsmState* io_csm_opened_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    IoCsm2* b = io_csm_of(h);
    HfsmState* parent = static_cast<HfsmChildState*>(self)->parent.get();
    if (u16(msg->type) != 0x7c) return parent->vt->handle(parent, h, msg);
    HfsmState* cur = current_state(h);
    cur->vt->exit(cur, self, h, msg);
    io_csm_start2(b, h);
    return &io_csm_of_root(parent)->closed;
}

// @gow2 000f9170
IoCsm2* io_csm_alloc2(u8* level) {
    mem::Pool* pool = dyna_pool_find(g_0058cc60 + 4, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? static_cast<IoCsm2*>(mem::pool_alloc(pool)) : nullptr;
}

// @gow2 000f9324
void* io_csm_create2(behavior::BehaviorType*) {
    IoCsm2* o = io_csm_alloc2(world_current_level());
    o->vt = &k_io_csm_vt2;
    o->listener_vt = k_listener_base_vt;
    o->_0c = 0;
    o->target = nullptr;
    o->listener_vt = k_io_csm_listener_vt2;
    o->object = nullptr;
    o->root.vt = &k_io_csm_root_vt2;
    o->closed.parent = &o->root;
    o->closed.vt = &k_io_csm_closed_vt2;
    o->opened.parent = &o->root;
    o->opened.vt = &k_io_csm_opened_vt2;
    return o;
}

}

namespace gowc::game {
u32 saved_chest_vt_addr2() { return addr_of(k_saved_chest_vt2); }
}
