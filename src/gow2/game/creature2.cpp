#include <cstdio>
#include <cstdlib>
#include <array>
#include <cmath>
#include <cstring>

#include "gow1/render/video.h"
#include "gow1/engine/object.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/model.h"
#include "gow1/engine/model_obj.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/c13_part.h"
#include "gow1/render/view.h"
#ifdef _WIN32
extern "C" __declspec(dllimport) unsigned short __stdcall RtlCaptureStackBackTrace(unsigned long, unsigned long, void**, unsigned long*);
#else
#include <execinfo.h>
static inline unsigned short RtlCaptureStackBackTrace(unsigned long, unsigned long max_n, void** bt, unsigned long*) {
    int n = ::backtrace(bt, int(max_n));
    return n > 0 ? static_cast<unsigned short>(n) : 0;
}
#endif
namespace gowc::rope {
struct SkinnedRope;
void rope_anchor_remove(SkinnedRope* r, s32 n);   // 0x1312dc
}
#include "gow1/game/actor.h"
#include "gow1/foe/actor_util.h"
#include "gow1/foe/ai_brain.h"
#include "gow1/mem/heap.h"
#include "engine/game/obj_handles.h"
#include "gow1/game/creature_group_link.h"
#include "gow2/engine/dyna_desc.h"
#include "gow2/engine/coll2.h"
#include "sdk/cxxrt.h"
#include "gowc/arena.h"
#include "gow2/game/creature_slots2.h"

extern "C" {
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::u8 g_00577adc[];
extern gowc::u8 g_0058b98c[];
extern gowc::u8 g_0058baf8[];
extern gowc::u8 g_0058ba90[];
extern gowc::u8 g_0058b9b4[];
extern gowc::be<gowc::u32> g_0056bf7c;
extern gowc::be<gowc::u32> g_0056bcb8;
extern gowc::bep<void> g_00577518;
extern gowc::be<gowc::u32> g_00576834;
extern gowc::be<gowc::u32> g_0057676c;
extern gowc::u8 g_0058baa4[];
extern gowc::u8 g_0056bc90[0x30];
extern gowc::u8 g_00577ac8[];
extern gowc::u8 g_00577af0[];
extern gowc::u8 g_00575300;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577658;
extern gowc::be<gowc::u32> g_005774f0;
extern gowc::be<gowc::u32> g_00577500;
extern gowc::be<gowc::u32> g_00576838;
extern gowc::be<gowc::s32> g_00577de8;
extern gowc::be<gowc::u32> g_00576850;
extern gowc::be<gowc::u32> g_00576854;
extern gowc::be<gowc::u32> g_0057685c;
extern gowc::be<gowc::u32> g_006b9ce8;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_005701b0;
extern gowc::be<gowc::u16> g_005434a0;

extern "C++" { namespace gowc::game {
u32 phys_actor_sound_base2(u8* a, u32 hash);   // 0x628c8
}

namespace gowc::game { void creature_slide_start2(gowc::u8* c); } }   // 0xa5788
extern "C++" { namespace gowc::game { void anim_ctl_clear_a4_2(gowc::u8* ac); } }   // 0xce2e4

}
namespace gowc::game { gowc::u32 phys_actor_sound2(gowc::u8* a, gowc::u32 hash); }   // 0x683b4

namespace gowc::game { gowc::s32 combat_collision_report2(); }
namespace gowc::game { void walker_set_matrix2(gowc::u8* w, const gowc::engine::Mat4* m); }   // 0xe1e98
namespace gowc::engine { void group_member_remove2(gowc::u8* g, gowc::u8* c); void group_member_add2(gowc::u8* g, gowc::u8* c); }   // 0x2ecd8
namespace gowc::game { void move_events2(gowc::u8* m); gowc::engine::Vec4* phys_actor_up2(gowc::engine::Vec4* out, gowc::u8* a); }   // 0xea0ec

namespace gowc::engine {
void* find_named2(const char* name, u8* level);        // 0x23301c
void* find_named_hash2(u32 hash, u8* level);           // 0x232f44
void c26_obj_kill_all2(ObjHdr* o);          // 0x2a4b10
void class3_pose_joint_matrix2(Mat4* out, u8* e, s32 j);   // 0x21fa9c
void instance_def_release2(Instance* in);   // 0x24ea98
Instance* instance_from_name2(const char* name);   // 0x24ee58
Instance* instance_from_def2(const ObjDef* def);   // 0x24ec34
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
s32 instance_cache_free_named2(const char* name);  // 0x24dd14
void instance_cache_prefill_named2(const char* name, s32 count);   // 0x24eb9c
void instance_attach2(Instance* in, Instance* child, s32 joint);   // 0x24caa0
Instance* instance_from_hash2(u32 hash);    // 0x24edd8
void instance_set_time_group2(Instance* in, s16 group);   // 0x24c484
void instance_activate_class2(Instance* in, u32 cls);     // 0x24cd00
void instance_deactivate_class2(Instance* in, u32 cls);   // 0x24cb80
f32 obj_time_rate2(ObjHdr* o, s32 group);   // 0x24be88
void actor_root_destruct(void* a);        // 0x3a0e6c
void actor_root_destroy(void* a);         // 0x3a0e3c
be<f32>* vec4_set_up(be<f32>* v);          // 0x3a0e78
void model_alloc_world_joints2(Model* m);                  // 0x257a44
void c26_def_init2(void* p, f32 a, f32 b, u8 kind);        // 0x2a4878
void emitter_set_98(u8* e, s32 v);                         // 0x2a3674
}

namespace gowc::render {
void material_instance_fill2(u8* b, u8* o, u32 n, u32 no_copy);   // 0x2da754
void material_instance_release2(u8* b, u8* o);                     // 0x2da658
}

namespace gowc::behavior {
int find2(const char* type_name);   // 0x25bb7c
}

namespace gowc::game {
void creature_knock_down2(u8* c);   // 0x9f8c0
s32 actor_hurt2(u8* c, f32 dmg);   // 0x66bbc
void actor_push2(u8* a, engine::Vec4 v, u32 hard);      // 0x63d00
void creature_push2(u8* c, engine::Vec4 v, u32 hard);   // 0x3a2548
void stat_add2(u32 which, s32 n);   // 0xce150
}
namespace gowc::game {
void hud_slot_set2(u32 slot, s32 v);   // 0xb3e38
engine::Vec4* phys_actor_aim_point2(engine::Vec4* out, u8* a, u32 head);   // 0x6424c
engine::Vec4* creature_aim_point2(engine::Vec4* out, u8* c, u32 head);     // 0x9c30c
void creature_fall_move2(u8* c);   // 0xb1498
void creature_settle2(u8* c);   // 0x99ac8
void creature_moves_none2(u8* c);   // 0xa4a50
void hit_volumes_off2(u8* hv, u32 m);   // 0xe555c
void hit_volumes_set2(f32 t, void* hv, u8* set, u32 now);   // 0xec2e0
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);   // 0x1fc8c
u8* follow_list_add2(u8* list, s32 prio);                    // 0x60c70
void follow_entry_setup2(u8* e, u8* instance, u8* fx);       // 0x61930
void follow_entry_fade_out2(f32 a, f32 b, f32 c, u8* e, u8 keep);   // 0x60fcc
void follow_entry_fade2(f32 a, f32 b, f32 c, u8* e);         // 0x60918

namespace {
using VFn = void (*)();
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* rel(u8* at) {
    const u32 o = *reinterpret_cast<be<u32>*>(at);
    return o ? ptr<u8>(addr_of(at) + o) : nullptr;
}
u8* rel12(u8* at) {
    const s32 o = s32(u32(*reinterpret_cast<be<u32>*>(at)));
    return o ? at + (o >> 12) : nullptr;
}
u32 slot_of(u32 cls) { return g_007eec74[cls]; }
u8* child_obj(u8* in, u32 cls) {
    const u32 link = w(in, 0xb8 + 4 * slot_of(cls));
    return link ? p8(link - 0x14) : nullptr;
}
engine::ObjClass* class_of(const void* o) {
    return engine::obj_class_by_index(u16(*reinterpret_cast<const be<u16>*>(static_cast<const u8*>(o) + 2)));
}
u8* world_current_level() {
    engine::ObjClass* wc = engine::obj_class_by_index(0x16);
    return p8(wc->vt->slot_48(wc));
}
u8* world_default_level() {
    u8* wo = reinterpret_cast<u8*>(engine::obj_class_by_index(0x16));
    const u32 bank = w(wo, 0x44);
    u8* items = p8(w(p8(w(wo, 0x24) + bank * 0xc), 0));
    const u32 item = w(items, 4 * u32(w(wo, 0xd4)));
    return item ? p8(item - 4) : nullptr;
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
template <class... A>
void vcall_out(void* o, u32 slot, be<f32>* out, A... a) {
    auto* vt = ptr<const VFn>(u32(w(o, 0)));
    reinterpret_cast<void (*)(be<f32>*, void*, A...)>(vt[slot])(out, o, a...);
}
}

void creature_reset2(u8* c, u32 how);   // 0x9fe1c
u8* creature_motion_record2(u8* c);     // 0x9bcc8
u8* creature_block_370_2(u8* c);         // 0x3a218c
u32 creature_anim_ctl2(u8* c);          // 0x3a2198
f32 creature_tmpl_1c2(u8* c);           // 0x3a21b8
f32 creature_ratio_308_2(u8* c);        // 0x3a21c4
s32 creature_308_zero2(u8* c);          // 0x3a21d4
void actor_stop2(u8* a);                // 0x636ec
void inst_list_reset2(u8* o);           // 0x10698
void creature_stop2(u8* c);             // 0x9a5d8
void creature_hurt_note2(u8* c, f32 amount, const be<f32>* normal, u32 fx, u32 full);   // 0x9b83c
s32 creature_may_choose2(u8* c);   // 0x3a2250
u8* creature_state_record2(u8* c, const u8* list, s32 state);   // 0x9a830
u8* creature_state_entry2(u8* c, const u8* buf, s32 state);   // 0x9bd8c
// @gow2 003a21a0 @gow2 003a21a8 @gow2 003a21b0
u32 creature_aura2(u8* c) { return w(c, 0x3c4); }
void creature_level_gone2(u8* c, u32 level);   // 0x9bebc
u32 creature_none2(u8*) { return 0; }
u32 creature_brain2(u8* c) { return w(c, 0x3c8); }
// @gow2 003a2504
u8* creature_block2(u8* c) { return p8(w(c, 0x3ac)); }
// @gow2 003a21f4
u32 creature_rope2(u8* c) {
    const u32 h = w(c, 0x310);
    u8* ent = p8(addr_of(g_00577518.get()) + (h & 0x1ff) * 0xc);
    if ((h & 0xe0000000u) != 0x20000000u || u32(w(ent, 8)) != h) return 0;
    return w(ent, 0x10);
}
void phys_actor_reset2(u8* a);          // 0x67e64
void actor_reset2(u8* a);               // 0x6733c
void actor_destruct2(u8* a);            // 0x670d4
void actor_effects_stop2(f32 a, f32 b, f32 c, u8* actor, s32 which, u8 flag);   // 0x62934
void actor_delete2(u8* a);              // 0x66f88
void phys_actor_destruct2(u8* a);       // 0x3a0ee0
void actor_place2(u8* a, const engine::Mat4* m);        // 0x656b4
void trail_pair_reset2(u8* pair);                       // 0xd0118
void script_player_jumped2();                           // 0x1bec8
void player_note_placed2(u32 hero);                     // 0x97208
void phys_actor_place2(u8* a, const engine::Mat4* m);   // 0x67dcc
void creature_place2(u8* a, const engine::Mat4* m);     // 0x9b9e0
void creature_drop_rope2(u8* c, u32 stand);            // 0xac2cc
u8* creature_spawn_object2(u8* a);                    // 0x9f278
void creature_destruct2(u8* c);                        // 0x9d138
void creature_delete2(u8* c);                          // 0x9cf44
s32 creature_update2(u8* c, u32 arg);                   // 0xa33e0
void phys_actor_delete2(u8* a);         // 0x3a0e9c

}
namespace gowc::engine {
const ActorFn k_actor_root_vt[5] = {reinterpret_cast<ActorFn>(actor_root_destruct),
                                    reinterpret_cast<ActorFn>(actor_root_destroy), nullptr, nullptr, nullptr};
}
namespace gowc::game {
namespace {
const VFn* const k_actor_root_vt2 = engine::k_actor_root_vt;   // 0x5117f0
const VFn k_actor_vt2[] = {
    reinterpret_cast<VFn>(actor_destruct2), reinterpret_cast<VFn>(actor_delete2), sdk::pure_virtual_called,
    reinterpret_cast<VFn>(actor_reset2),
    reinterpret_cast<VFn>(engine::vec4_set_up), reinterpret_cast<VFn>(actor_place2), reinterpret_cast<VFn>(actor_stop2),
    reinterpret_cast<VFn>(phys_actor_ret0_7_2), reinterpret_cast<VFn>(phys_actor_none_a2), reinterpret_cast<VFn>(phys_actor_nop_9_2), reinterpret_cast<VFn>(actor_hurt2), reinterpret_cast<VFn>(actor_push2), sdk::pure_virtual_called,
    sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called,
    reinterpret_cast<VFn>(phys_actor_nop_17_2), reinterpret_cast<VFn>(phys_actor_nop_18_2), reinterpret_cast<VFn>(phys_actor_none_b2), reinterpret_cast<VFn>(phys_actor_ret0_20_2), reinterpret_cast<VFn>(phys_actor_can_act2), sdk::pure_virtual_called,
    sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called, reinterpret_cast<VFn>(phys_actor_zero_26_2), reinterpret_cast<VFn>(phys_actor_one_27_2),
    reinterpret_cast<VFn>(phys_actor_ret0_a2), reinterpret_cast<VFn>(phys_actor_ret0_b2), reinterpret_cast<VFn>(phys_actor_ret0_c2), reinterpret_cast<VFn>(phys_actor_ret0_d2), reinterpret_cast<VFn>(phys_actor_aim_point2), reinterpret_cast<VFn>(phys_actor_ret0_e2), reinterpret_cast<VFn>(phys_actor_ret0_f2), reinterpret_cast<VFn>(phys_actor_ret0_g2),
    reinterpret_cast<VFn>(phys_actor_ret0_h2), reinterpret_cast<VFn>(game::phys_actor_sound_base2)};
const VFn k_phys_actor_vt2[] = {
    reinterpret_cast<VFn>(phys_actor_destruct2), reinterpret_cast<VFn>(phys_actor_delete2), sdk::pure_virtual_called, reinterpret_cast<VFn>(phys_actor_reset2), reinterpret_cast<VFn>(phys_actor_up2), reinterpret_cast<VFn>(phys_actor_place2), reinterpret_cast<VFn>(actor_stop2),
    reinterpret_cast<VFn>(phys_actor_ret0_7_2), reinterpret_cast<VFn>(phys_actor_none_a2), reinterpret_cast<VFn>(phys_actor_nop_9_2), reinterpret_cast<VFn>(actor_hurt2), reinterpret_cast<VFn>(actor_push2), sdk::pure_virtual_called,
    sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called,
    reinterpret_cast<VFn>(phys_actor_nop_17_2), reinterpret_cast<VFn>(phys_actor_nop_18_2), reinterpret_cast<VFn>(phys_actor_none_b2), reinterpret_cast<VFn>(phys_actor_ret0_20_2), reinterpret_cast<VFn>(phys_actor_can_act2), sdk::pure_virtual_called,
    sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called, reinterpret_cast<VFn>(phys_actor_zero_26_2), reinterpret_cast<VFn>(phys_actor_one_27_2),
    reinterpret_cast<VFn>(phys_actor_ret0_a2), reinterpret_cast<VFn>(phys_actor_ret0_b2), reinterpret_cast<VFn>(phys_actor_ret0_c2), reinterpret_cast<VFn>(phys_actor_ret0_d2), reinterpret_cast<VFn>(phys_actor_aim_point2), reinterpret_cast<VFn>(phys_actor_ret0_e2), reinterpret_cast<VFn>(phys_actor_ret0_f2), reinterpret_cast<VFn>(phys_actor_ret0_g2),
    reinterpret_cast<VFn>(phys_actor_ret0_h2), reinterpret_cast<VFn>(gowc::game::phys_actor_sound2)};
const VFn k_creature_vt2[] = {
    reinterpret_cast<VFn>(creature_destruct2), reinterpret_cast<VFn>(creature_delete2), reinterpret_cast<VFn>(creature_update2), reinterpret_cast<VFn>(creature_reset2), reinterpret_cast<VFn>(phys_actor_up2), reinterpret_cast<VFn>(creature_place2),
    reinterpret_cast<VFn>(creature_stop2), reinterpret_cast<VFn>(creature_rope2),
    reinterpret_cast<VFn>(phys_actor_none_a2), reinterpret_cast<VFn>(creature_level_gone2), reinterpret_cast<VFn>(actor_hurt2), reinterpret_cast<VFn>(creature_push2), reinterpret_cast<VFn>(creature_block_370_2), reinterpret_cast<VFn>(creature_anim_ctl2), reinterpret_cast<VFn>(creature_aura2), reinterpret_cast<VFn>(creature_none2),
    reinterpret_cast<VFn>(creature_brain2), reinterpret_cast<VFn>(creature_sleep2), reinterpret_cast<VFn>(creature_wake2), reinterpret_cast<VFn>(phys_actor_none_b2), reinterpret_cast<VFn>(creature_may_choose2), reinterpret_cast<VFn>(phys_actor_can_act2), reinterpret_cast<VFn>(creature_hurt_note2), reinterpret_cast<VFn>(creature_tmpl_1c2),
    reinterpret_cast<VFn>(creature_tmpl_28_2), reinterpret_cast<VFn>(creature_radius2), reinterpret_cast<VFn>(creature_308_over2), reinterpret_cast<VFn>(creature_ratio_308_2), reinterpret_cast<VFn>(creature_308_zero2), reinterpret_cast<VFn>(creature_spawn_object2), reinterpret_cast<VFn>(creature_tmpl_rel2), reinterpret_cast<VFn>(phys_actor_ret0_d2),
    reinterpret_cast<VFn>(creature_aim_point2), reinterpret_cast<VFn>(creature_block2), reinterpret_cast<VFn>(creature_state_record2), reinterpret_cast<VFn>(creature_state_entry2), reinterpret_cast<VFn>(creature_motion_record2), reinterpret_cast<VFn>(gowc::game::phys_actor_sound2)};
static_assert(sizeof k_actor_vt2 == 38 * sizeof(VFn) && sizeof k_phys_actor_vt2 == sizeof k_actor_vt2 &&
              sizeof k_creature_vt2 == sizeof k_actor_vt2);
}

// PC: identifies Creature objects in the actor handle table (g_00577518)
bool is_creature_vt2(u32 vt) { return vt == addr_of(k_creature_vt2); }

// @gow2 00061ffc
void actor_fields_clear2(u8* a) {
    w(a, 0x16c) = 0u;
    w(a, 0x168) = 0u;
    for (u32 i = 0; i < 4; i++) f(a, 0xf0 + 4 * i) = 0.0f;
    for (u32 i = 0; i < 4; i++) f(a, 0xe0 + 4 * i) = 0.0f;
    f(a, 0x164) = 1.0f;
    w(a, 0x18c) = 0xffffffffu;
    f(a, 0x198) = 0.0f;
    f(a, 0x1dc) = -1.0f;
    f(a, 0x160) = 1.0f;
    f(a, 0x15c) = 0.0f;
    for (u32 off : {0x184u, 0x188u, 0x1b8u, 0x1b4u, 0x190u, 0x1a0u, 0x1a4u, 0x1b0u}) w(a, off) = 0u;
    f(a, 0x174) = 0.0f;
    f(a, 0x194) = 0.0f;
    for (u32 off : {0x1d8u, 0x19cu, 0x1c0u, 0x1c4u, 0x1c8u, 0x8u, 0xcu}) w(a, off) = 0u;
}

// @gow2 002babc4
u8* frame_tree_find2(u8* node, const char* name) {
    if (engine::frame_has(p8(w(node, 0x4c)), name)) return node;
    for (u32 i = 0; i < 16; i++) {
        const u32 child = w(node, 0x50 + 4 * i);
        if (!child) break;
        if (u8* r = frame_tree_find2(p8(child), name)) return r;
    }
    return nullptr;
}

// @gow2 00064574
u8* actor_make_body2(engine::Instance* in, u8* src) {
    alignas(16) u8 def[0x58];
    if (src)
        engine::c26_def_init2(def, f(src, 0xbc), f(src, 0xc0), src[0xb8]);
    else
        engine::c26_def_init2(def, 8.0f, 30.0f, 1);
    engine::ObjClass* m = class_of(def);
    auto* n = reinterpret_cast<engine::Node*>(m->vt->create(m, reinterpret_cast<const engine::ObjDef*>(def)));
    engine::emitter_set_98(reinterpret_cast<u8*>(n), 0x400);
    if (src) {
        n->joint = s16(reinterpret_cast<engine::Node*>(src)->joint);
        engine::node_touch(n);
        n->local = reinterpret_cast<engine::Node*>(src)->local;
        engine::node_touch(n);
    } else {
        n->joint = s16(-3);
        engine::node_touch(n);
    }
    engine::instance_add_child(in, n);
    engine::ObjClass* m2 = class_of(n);
    m2->vt->activate(m2, n);
    return reinterpret_cast<u8*>(n);
}

// @gow2 00064840
void actor_bind_instance2(u8* a, engine::Instance* in) {
    w(a, 4) = addr_of(in);
    engine::ObjClass* c = engine::obj_class_by_index(1);
    u8* level = static_cast<u8*>(c->vt->slot_50(c, reinterpret_cast<engine::ObjHdr*>(in)));
    const char* name = reinterpret_cast<const char*>(p8(w(in, 0x1c) + 8));
    w(a, 0x1bc) = addr_of(frame_tree_find2(p8(w(level, 0x88)), name));
    if (u8* body = child_obj(reinterpret_cast<u8*>(in), 0x15))
        w(a, 0x1a0) = addr_of(body);
    else
        w(a, 0x1a0) = addr_of(actor_make_body2(in, nullptr));
    be<u32> handle;
    engine::obj_handle_create(&handle, static_cast<engine::HandleTable*>(g_00577518.get()), in, a, 0);
}

// @gow2 002bb48c
u8* level_record_of2(u8* level, void* data) {
    const u32 heap = addr_of(mem::heap_of(addr_of(data)));
    for (u32 n = w(level, 0x24); n; n = w(p8(n), 0)) {
        u8* r = n == 8 ? nullptr : p8(n - 0xc);
        if (u32(w(r, 0x9c)) == heap) return r;
    }
    return nullptr;
}

// @gow2 00064a90 @gow2 0006498c
void actor_construct2(u8* a, engine::Obj* owner, void* tmpl) {
    w(a, 0) = addr_of(k_actor_root_vt2);
    auto* in = ptr<engine::Instance>(u32(at<be<u32>>(owner, 0x18)));
    w(a, 4) = addr_of(in);
    w(a, 0) = addr_of(k_actor_vt2);
    at<be<u16>>(in, 0xf0) = 2;
    engine::model_alloc_world_joints2(ptr<engine::Instance>(u32(at<be<u32>>(owner, 0x18)))->model.get());
    actor_fields_clear2(a);
    actor_bind_instance2(a, ptr<engine::Instance>(u32(w(a, 4))));
    w(a, 8) = addr_of(tmpl);
    if (tmpl) w(a, 0xc) = addr_of(level_record_of2(world_default_level(), tmpl));
}

// @gow2 00067594
void phys_actor_fields_clear2(u8* a) {
    for (u32 off : {0x274u, 0x278u, 0x258u, 0x264u}) w(a, off) = 0u;
    for (u32 off : {0x240u, 0x244u, 0x24cu, 0x248u}) f(a, off) = 0.0f;
    w(a, 0x254) = 0u;
    w(a, 0x260) = 0u;
    for (u32 off : {0x230u, 0x234u, 0x23cu, 0x238u}) f(a, off) = 0.0f;
    w(a, 0x26c) = 0u;
    w(a, 0x270) = 0xffffffffu;
    w(a, 0x268) = 0u;
    w(a, 0x250) = u32(g_0056bcb8);
    w(a, 0x25c) = 0u;
    for (u32 i = 0; i < 20; i++) f(a, 0x1e0 + 4 * i) = (i % 5) == 0 ? 1.0f : 0.0f;   // 0x1e0
    at<be<u16>>(a, 0x27c) = 0xffff;
}

// @gow2 00067acc @gow2 00067a90
void phys_actor_construct2(u8* a, engine::Obj* owner, void* tmpl) {
    actor_construct2(a, owner, tmpl);
    w(a, 0) = addr_of(k_phys_actor_vt2);
    phys_actor_fields_clear2(a);
}

// @gow2 0009b938
void* creature_alloc2(u8* level) { return pool_alloc_for(g_00577adc, level); }

// @gow2 000620a0
void actor_template_list2(u8* a) {
    a[0x1cc] = 0;
    w(a, 0x1d4) = 0u;
    if (!w(a, 8)) return;
    u8* l = rel(p8(w(a, 8)) + 0x10);
    if (!l) return;
    const u32 n = u32(w(l, 0)) & 0xfff;
    a[0x1cc] = u8(n);
    for (u32 i = 0; i < n; i++) {
        u8* tab = rel12(l);
        u8* e = rel(tab + 4 * i);
        a[0x1cd + i] = e[4];
    }
}

// @gow2 0027c620
void c13_part_set_alpha2(engine::C13Part* o, f32 alpha) {
    if (alpha >= 1.0f) {
        const u64 c0 = u64(o->bits_c0);
        o->bits_c0 = c0 & ~u64(0x20004);
        if (c0 & 0x800)
            o->bits_c8 = u64(o->bits_c8) | 0x20004;
        else
            o->bits_c8 = (u64(o->bits_c8) | 0x20000) & ~u64(4);
    } else {
        const u64 c0 = u64(o->bits_c0);
        o->bits_c8 = u64(o->bits_c8) & ~u64(0x21004);
        o->bits_c0 = (((c0 | 0x20000) & ~u64(4)) | 0x1000);
    }
    o->color[3] = alpha;
}

// @gow2 0006264c
void instance_set_alpha2(u8* in, f32 alpha) {
    for (u32 link = w(in, 0xb8 + 4 * slot_of(15)); link; link = w(p8(link), 0))
        c13_part_set_alpha2(ptr<engine::C13Part>(link - 0x14), alpha);
}

void instance_tree_set_alpha2(u8* in, f32 alpha) {
    u8* ring = p8(w(in, 0xb4));
    if (!ring) return;
    for (u32 n = w(ring, 0); n != addr_of(ring); n = w(p8(n), 0)) {
        u8* child = p8(w(p8(n), 8));
        instance_set_alpha2(child, alpha);
        instance_tree_set_alpha2(child, alpha);
    }
}
// @gow2 00065964
void actor_set_alpha2(f32 alpha, u8* a) {
    instance_set_alpha2(p8(w(a, 4)), alpha);
    instance_tree_set_alpha2(p8(w(a, 4)), alpha);
}

// @gow2 00065b30
void actor_parts_init2(u8* a) {
    u8* in = p8(w(a, 4));
    u8* mo = child_obj(in, 15);
    w(a, 0x1a8) = addr_of(mo);
    at<be<u64>>(mo, 0xc0) = u64(at<be<u64>>(mo, 0xc0)) | 0x2000000000000000ull;
    at<be<u64>>(mo, 0xc8) = u64(at<be<u64>>(mo, 0xc8)) & ~0x2000000000000000ull;
    engine::c13_part_mask(ptr<engine::C13Part>(u32(w(a, 0x1a8))), 0x40);
    actor_set_alpha2(1.0f, a);
    w(a, 0x1ac) = addr_of(child_obj(p8(w(a, 4)), 32));
    actor_template_list2(a);
}

// @gow2 00099cb0
void creature_set_template2(u8* c, u8* tmpl) {
    w(c, 8) = addr_of(tmpl);
    w(c, 0xc) = addr_of(level_record_of2(world_default_level(), tmpl));
    w(c, 0x3ac) = addr_of(rel(tmpl));
}

// @gow2 000ceb34
void* anim_ctl_alloc2(u8* level) { return pool_alloc_for(g_0058b98c, level); }

// @gow2 00256c6c
s32 model_find_joint2(engine::Model* m, u32 hash) {
    const be<u32>* ids = m->def->joint_ids.get();
    for (u32 i = 0; i < u32(u16(m->num_joints)); i++)
        if (u32(ids[i]) == hash) return s32(i);
    return -1;
}

// @gow2 000cecfc
s32 anim_ctl_bank_index2(u8* ac, u32 hash) {
    u8* src = p8(w(ac, 0x88));
    void* bank = engine::find_named_hash2(hash, p8(w(src, 0xc)));
    if (!bank) return -1;
    u8* rec = p8(w(p8(w(ac, 0x88)), 8));
    u8* list = rel12(rec + 0x1c);
    const u32 n = u32(w(rec, 0x1c)) & 0xfff;
    for (u32 i = 0; i < n; i++)
        if (addr_of(rel(list + 4 * i)) == addr_of(bank)) return s8(i);
    return -1;
}

// @gow2 000cf5a4
void anim_ctl_reset2(u8* ac) {
    w(ac, 0xa0) = 0xffffffffu;
    w(ac, 0x9c) = 0u;
    if (at<be<s16>>(ac, 0xcc) != 0) w(p8(w(ac, 0xac)), 0x44) = 0u;
    at<be<u16>>(ac, 0xcc) = 0;
    for (u32 i = 0; i < 8; i++) w(ac, 0xac + 4 * i) = 0u;
    w(ac, 0xa8) = 0u;
    f(ac, 0xa4) = 0.0f;
    for (u32 i = 0; i < 16; i++) f(ac, 0x48 + 4 * i) = (i % 5) == 0 ? 1.0f : 0.0f;
    at<be<u16>>(ac, 0xd4) = 0xffff;
    at<be<u16>>(ac, 0xd0) = 0xffff;
    at<be<u16>>(ac, 0xd2) = 0xffff;
    at<be<u16>>(ac, 0xce) = 0xffff;
    f(ac, 0xd8) = 0.0f;
    f(ac, 0xdc) = 0.0f;
    engine::anim_player_reset(ptr<engine::Obj>(u32(w(ac, 0x90))), 0, 1);
    engine::anim_player_restart(ptr<engine::Obj>(u32(w(ac, 0x90))));
    w(ac, 0x100) = 0u;
    f(ac, 0xf8) = 0.0f;
    f(ac, 0xf4) = 0.0f;
    w(ac, 0xfc) = 0u;
}

// @gow2 000cfaa8 @gow2 000d0000
void anim_ctl_root_motion2(u8* ac) {
    const s32 zj = at<be<s16>>(ac, 0xe8);
    w(ac, 0xa8) = u32(w(ac, 0xa8)) + 1;
    if (zj == -1 || s32(at<be<s16>>(ac, 0xec)) == -1) return;
    const s32 n = at<be<s16>>(ac, 0xcc);
    u8* owner = p8(w(ac, 0x88));
    if (n <= 0 || (w(owner, 0x168) & 0x2000)) {
        if (!(w(owner, 0x168) & 0x2000)) return;
        u8* model = p8(w(p8(w(owner, 4)), 0xfc));
        auto* z = reinterpret_cast<engine::Mat4*>(p8(w(model, 0x50) + u32(zj) * 0x40));
        for (int i = 0; i < 16; ++i) z->m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
        return;
    }
    auto weight = [](u8* ch) { return f(ch, 0x1c) * f(ch, 0x20) * f(ch, 0x28); };
    u8* ch = p8(w(ac, 0xac));
    if (n > 1) {
        f32 best = weight(ch);
        for (s32 i = 0; i < n - 1; ++i) {
            u8* c = p8(w(ac, 0xb0 + u32(i) * 4));
            const f32 wt = weight(c);
            if (wt >= best) {
                best = wt;
                ch = c;
            }
        }
    }
    u8* model = p8(w(p8(w(owner, 4)), 0xfc));
    auto* last = reinterpret_cast<engine::Mat4*>(ac + 8);
    auto* motion = reinterpret_cast<engine::Mat4*>(ac + 0x48);
    engine::Mat4 a, inv;
    engine::class3_pose_joint_matrix2(&a, ch, zj);
    render::mat4_inverse_affine(&inv, &a);
    if (s32(u32(w(ac, 0xa8))) > 1) {
        engine::Mat4 d;
        render::mat4_mul(&d, &a, last);
        *motion = d;
    }
    const f32 k = f(ac, 0xf0);
    motion->m[15] = 1.0f;
    for (int c = 0; c < 3; ++c) motion->m[12 + c] = k * f32(motion->m[12 + c]);
    *last = inv;
    auto* joints = reinterpret_cast<engine::Mat4*>(p8(w(model, 0x50)));
    engine::Mat4& z = joints[zj];
    for (int i = 0; i < 16; ++i) z.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    const s32 sj = at<be<s16>>(ac, 0xec);
    engine::Mat4 b, out;
    engine::class3_pose_joint_matrix2(&b, ch, sj);
    render::mat4_mul(&out, &b, last);
    joints[sj] = out;
    {   // PC: GOWC_PAIRLOG=1: the zero and synch joints' poses of the paired creatures
        static const bool on = std::getenv("GOWC_PAIRLOG") != nullptr;
        if (on && (sj == 121 || sj == 76))
            std::fprintf(stderr, "rootlog sj %d zj %d n %d time %.3f/%.3f a r2 %.2f %.2f %.2f t %.1f %.1f %.1f b r2 %.2f %.2f %.2f t %.1f %.1f %.1f mo %.1f %.1f %.1f\n",
                         sj, zj, n, f32(f(ch, 0xc)), f32(f(ch, 0x10)), f32(a.m[8]), f32(a.m[9]), f32(a.m[10]),
                         f32(a.m[12]), f32(a.m[13]), f32(a.m[14]), f32(b.m[8]), f32(b.m[9]), f32(b.m[10]),
                         f32(b.m[12]), f32(b.m[13]), f32(b.m[14]), f32(motion->m[12]), f32(motion->m[13]),
                         f32(motion->m[14]));
    }
    engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
    *reinterpret_cast<be<u64>*>(model + 0x40) = 0;
}

namespace {
// @gow2 003a6790
void anim_ctl_listener_root_motion2(u8* l) { anim_ctl_root_motion2(l - 4); }

void node_ring_free(u8* head) {
    for (u32 n = w(head, 0); n != addr_of(head);) {
        const u32 next = w(p8(n), 0);
        mem::pool_free(mem::g_heaps.pool_12.get(), p8(n));
        n = next;
    }
    w(head, 0) = addr_of(head);
    w(head, 4) = addr_of(head);
}

void anim_ctl_destruct2(u8* ac);
// @gow2 000ce2e4
void anim_ctl_clear_a4_2(u8* ac) { *reinterpret_cast<be<u32>*>(ac + 0xa4) = 0u; }
void anim_ctl_delete2(u8* ac);

const VFn k_anim_ctl_base_vt2[] = {sdk::pure_virtual_called};                       // 0x511f28
const VFn k_anim_ctl_vt2[] = {reinterpret_cast<VFn>(anim_ctl_clear_a4_2), reinterpret_cast<VFn>(anim_ctl_destruct2), reinterpret_cast<VFn>(anim_ctl_delete2), reinterpret_cast<VFn>(anim_ctl_root_motion2)};   // 0x511f00
const VFn k_anim_ctl_listener_vt2[] = {reinterpret_cast<VFn>(anim_ctl_listener_root_motion2)};                  // 0x511f18
void group_link_dtor2(u8* l);
void group_link_destroy2(u8* l);
const VFn k_group_link_vt2[] = {reinterpret_cast<VFn>(group_link_dtor2), reinterpret_cast<VFn>(group_link_destroy2)};   // 0x512060
}

namespace {
// @gow2 000cf218 @gow2 000cf4fc
void anim_ctl_destruct2(u8* ac) {
    w(ac, 0) = addr_of(k_anim_ctl_vt2);
    w(ac, 4) = addr_of(k_anim_ctl_listener_vt2);
    w(p8(w(ac, 0x90)), 0x30) = 0u;
    if (u16(at<be<u16>>(ac, 0xcc))) w(p8(w(ac, 0xac)), 0x44) = 0u;
    node_ring_free(ac + 0x94);
}

// @gow2 000cf368 @gow2 000ceb80
void anim_ctl_delete2(u8* ac) {
    anim_ctl_destruct2(ac);
    if (mem::Pool* pool = engine::dyna_pool_find(g_0058b98c, mem::heap_of(addr_of(ac)))) mem::pool_free(pool, ac);
}
}

// @gow2 000cf6d8 @gow2 000cf8c0
void anim_ctl_construct2(u8* ac, u8* owner, u16 kind, u32 , void* extra, u8* ) {
    w(ac, 4) = addr_of(k_anim_ctl_base_vt2);
    w(ac, 4) = addr_of(k_anim_ctl_listener_vt2);
    w(ac, 0) = addr_of(k_anim_ctl_vt2);
    w(ac, 0x90) = 0u;
    gow2::empty_list(ac + 0x94);
    ac[0xe6] = 0xff;
    at<be<u16>>(ac, 0xcc) = 0;
    for (u32 i = 0; i < 8; i++) w(ac, 0xac + 4 * i) = 0u;
    w(ac, 0x88) = addr_of(owner);
    auto* m = ptr<engine::Model>(u32(w(p8(w(owner, 4)), 0xfc)));
    u8* mb = reinterpret_cast<u8*>(m);
    w(ac, 0x90) = u32(w(mb, 0x8c));
    w(p8(w(ac, 0x90)), 0x30) = addr_of(ac + 4);
    at<be<u16>>(p8(w(ac, 0x90)), 0x28) = u16(at<be<u16>>(p8(w(ac, 0x90)), 0x28) | 1);
    engine::anim_player_notify_all(ptr<engine::Obj>(u32(w(ac, 0x90))), 1);
    at<be<s16>>(ac, 0xe8) = s16(model_find_joint2(m, engine::name_hash("zeroJoint", 0)));
    at<be<s16>>(ac, 0xec) = s16(model_find_joint2(m, engine::name_hash("synchJoint", 0)));
    at<be<s16>>(ac, 0xea) = s16(model_find_joint2(m, engine::name_hash("linkJoint", 0)));
    const u8* root = mb;
    if (s32(u32(w(p8(w(mb, 0x64)), 0x18))) < 0) root = p8(w(mb, 0x50) + u32(at<be<u16>>(mb, 0x8a)) * 0x40);
    const f32 x = *reinterpret_cast<const be<f32>*>(root), y = *reinterpret_cast<const be<f32>*>(root + 4),
              z = *reinterpret_cast<const be<f32>*>(root + 8);
    ac[0xe6] = 0xff;
    w(ac, 0x8c) = addr_of(extra);
    at<be<u16>>(ac, 0xe0) = kind;
    f(ac, 0xf0) = std::sqrt(std::fma(z, z, std::fma(x, x, y * y)));
    const s8 top = s8(ac[0xe6] + 1);
    ac[0xe6] = u8(top);
    ac[0xe2 + top] = 0;
    anim_ctl_reset2(ac);
}

// @gow2 000d0960
void aura_free2(void* a) {
    mem::Pool* pool = engine::dyna_pool_find(g_0058b9b4, mem::heap_of(addr_of(a)));
    if (pool) mem::pool_free(pool, a);
}

// @gow2 000d01a8
void aura_release2(u8* a) {
    for (u32 off = 4; off != 0xc; off += 4) {
        if (u8* e = p8(w(a, off))) vcall(e, 1);
        w(a, off) = 0u;
    }
    w(a, 0x14) = u32(w(a, 0x14)) & ~1u;
}

// @gow2 000d0254
u32 aura_put_away2(const u8* a) { return u32(*reinterpret_cast<const be<u32>*>(a + 0x14)) & 2; }

// @gow2 000d1100
void aura_put_away_all2(u8* a) {
    w(a, 0x14) = u32(w(a, 0x14)) | 2u;
    for (u32 off = 4; off != 0xc; off += 4)
        if (u8* e = p8(w(a, off))) vcall(e, 5);
}

// @gow2 000d1188
u32 aura_attached_to2(u8* a, const char* name) {
    void* o = engine::find_named2(name, p8(w(p8(w(a, 0x10)), 0xc)));
    return addr_of(o) == u32(w(a, 0xc)) ? 1u : 0u;
}

// @gow2 000d0a1c
void aura_attach2(u8* a, const char* name) {
    w(a, 0xc) = addr_of(engine::find_named2(name, p8(w(p8(w(a, 0x10)), 0xc))));
    aura_release2(a);
}

void aura_destruct2(u8* a);
void aura_destroy2(u8* a);

namespace {
const VFn k_aura_vt2[] = {reinterpret_cast<VFn>(aura_destruct2), reinterpret_cast<VFn>(aura_destroy2)};   // 0x511f60
}

// @gow2 000d09fc @gow2 000d0a0c
void aura_destruct2(u8* a) {
    w(a, 0) = addr_of(k_aura_vt2);
    aura_release2(a);
}

// @gow2 000d09c4
void aura_destroy2(u8* a) {
    w(a, 0) = addr_of(k_aura_vt2);
    aura_release2(a);
    aura_free2(a);
}

// @gow2 000d08b0
void* aura_alloc2(u8* level) { return pool_alloc_for(g_0058b9b4, level); }

// @gow2 000d122c @gow2 000d0004
void aura_construct2(u8* a, u8* creature) {
    w(a, 0x10) = addr_of(creature);
    w(a, 0) = addr_of(k_aura_vt2);
    u8* t = rel(p8(w(creature, 8)));
    u8* list = rel12(t + 0x10);
    w(a, 0xc) = addr_of(rel(list));
    w(a, 8) = 0u;
    w(a, 0x14) = 0u;
    w(a, 4) = 0u;
}

// @gow2 0009c0d8
void creature_set_aura2(u8* c, u32 on) {
    if (on) {
        c[0x3e8] = u8(c[0x3e8] | 1);
        if ((u32(w(p8(w(c, 0x3ac)), 0x10)) & 0xfff) && !w(c, 0x3c4)) {
            u8* a = static_cast<u8*>(aura_alloc2(world_current_level()));
            aura_construct2(a, c);
            w(c, 0x3c4) = addr_of(a);
        }
        return;
    }
    u8* a = p8(w(c, 0x3c4));
    c[0x3e8] = u8(c[0x3e8] & 0xfe);
    if (a) {
        vcall(a, 1);
        w(c, 0x3c4) = 0u;
    }
    u8* hv = p8(w(c, 0x1c0));
    u8* set = rel(p8(w(c, 0x3ac)) + 0x70);
    if (!set || !hv) return;
    const u32 cur = w(hv, 0xb0) ? u32(w(p8(w(hv, 0xb0)), 0x6c)) : 0u;
    if (cur != addr_of(rel(set))) gowc::game::hit_volumes_set2(-1.0f, hv, set, 1);
}

// @gow2 000e448c
void* hit_volumes_alloc2(u8* level) { return pool_alloc_for(g_0058baf8, level); }

// @gow2 0022f7f0
u32 coll_obj_set_query2(const be<u32>* q) {
    u8* in = p8(q[5]);
    if (!in) return 1;
    const u32 link = w(in, 0xb8 + 4 * slot_of(16));
    if (!link || link - 0x14 == 0) return 1;
    u8* o = p8(link - 0x14);
    for (u32 i = 0; i < 9; i++) w(o, 0x20 + 4 * i) = u32(q[i]);
    return 0;
}

// @gow2 000e56a0
void hit_volumes_clear2(u8* hv) {
    for (u32 n = w(hv, 0xa8); n != addr_of(hv + 0xa8);) {
        const u32 next = w(p8(n), 0);
        hit_volumes_off2(hv, w(p8(n), 8));
        n = next;
    }
}

// @gow2 000e5704
void hit_volumes_reset2(u8* hv) {
    u8* tmpl = p8(w(p8(w(hv, 0x30)), 8));
    w(hv, 0x40) = addr_of(tmpl);
    w(hv, 0x44) = addr_of(rel(tmpl + 8));
    hit_volumes_clear2(hv);
    hv[0xba] = 0;
    hv[0xb9] = 0xff;
    w(hv, 0x3c) = 0u;
    f(hv, 0x34) = 1.0f;
    f(hv, 0x38) = 1.0f;
    w(hv, 0x48) = 0u;
    u8* table = static_cast<u8*>(g_00577518.get());
    if (!w(table, 8)) {
        if (u8* o = p8(w(table, 0x10))) {
            alignas(16) be<f32> v[4];
            vcall_out(o, 32, v, 0u);
            for (u32 i = 0; i < 4; i++) f(hv, 0x20 + 4 * i) = v[i];
            f(hv, 0x5c) = -1.0f;
        }
    }
    f(hv, 0x50) = 0.0f;
    f(hv, 0x64) = 0.0f;
    w(hv, 0x4c) = 0u;
    for (u32 i = 0; i < 4; i++) f(hv, 0x10 + 4 * i) = 0.0f;
    for (u32 i = 0; i < 4; i++) f(hv, 4 * i) = 0.0f;
    u8* data = p8(w(hv, 0x44));
    f(hv, 0x60) = 0.0f;
    f(hv, 0x5c) = -1.0f;
    f(hv, 0x54) = 0.0f;
    f(hv, 0x58) = 0.0f;
    f(hv, 0x68) = f(data, 0x3c);
    f(hv, 0x6c) = f(data, 0x3c);
    f(hv, 0x70) = f(data, 0x4c);
    g_00575300 = 0;
}

// @gow2 000e5894 @gow2 000e595c
void hit_volumes_construct2(u8* v, u8* creature) {
    gow2::empty_list(v + 0xa0);
    gow2::empty_list(v + 0xa8);
    v[0xb8] = 4;
    v[0xb9] = 0xff;
    v[0xba] = 0;
    w(v, 0xb4) = addr_of(v + 0xbc);
    v[0xbb] = 0;
    w(v, 0xb0) = 0u;
    w(v, 0x30) = addr_of(creature);
    hit_volumes_reset2(v);
    be<u32> q[9] = {};
    q[0] = 0x00100303u;
    q[2] = u32(reinterpret_cast<uintptr_t>(&game::combat_collision_report2));
    q[5] = u32(w(creature, 4));
    coll_obj_set_query2(q);
}

// @gow2 000e1b8c
void* group_link_alloc2(u8* level) { return pool_alloc_for(g_0058ba90, level); }

void group_link_set2(u8* l, u8* g);   // 0xe194c
namespace {
// @gow2 003a6c80
void group_link_dtor2(u8* l) {
    w(l, 0) = addr_of(k_group_link_vt2);
    group_link_set2(l, nullptr);
}
// @gow2 003a6c44 @gow2 000e1b2c
void group_link_destroy2(u8* l) {
    group_link_dtor2(l);
    if (mem::Pool* pool = engine::dyna_pool_find(g_0058ba90, mem::heap_of(addr_of(l)))) mem::pool_free(pool, l);
}
}

u8* group_link_tdata2(u8* l) { return rel(p8(w(p8(w(l, 4)), 8))); }
u8* difficulty_row2() {
    u8* at = p8(u32(g_00576790) + 0xc4);
    return rel12(at) + s32(s16(u16(g_005434a0))) * 0x38;
}

// @gow2 000e1620
void group_link_load_16_2(u8* l) {
    const f32 n = f32(s16(u16(at<be<u16>>(group_link_tdata2(l), 0x1e8))));
    at<be<u16>>(l, 0x16) = u16(s32(n * f32(f(difficulty_row2(), 0x28))));
}

// @gow2 000e16c4
void group_link_load_18_2(u8* l) {
    const f32 n = f32(s16(u16(at<be<u16>>(group_link_tdata2(l), 0x1ea))));
    at<be<u16>>(l, 0x18) = u16(s32(n * f32(f(difficulty_row2(), 0x2c))));
}

// @gow2 000e194c
void group_link_set2(u8* l, u8* g) {
    u8* cur = p8(w(l, 0xc));
    if (cur == g) return;
    if (cur) engine::group_member_remove2(cur, p8(w(l, 4)));
    w(l, 0xc) = addr_of(g);
    if (g) engine::group_member_add2(g, p8(w(l, 4)));
}

// @gow2 000e1768
bool group_link_fits2(u8* l, u32 n) {
    const f32 have = f32(s32(u32(u16(at<be<u16>>(l, 0x10))) + (n & 0xffff)));
    const f32 limit = f32(s16(u16(at<be<u16>>(group_link_tdata2(l), 0x1e6))));
    return have <= limit * f32(f(difficulty_row2(), 0x24));
}

// @gow2 000e19cc
void group_link_reset2(u8* l) {
    if (u8* o = p8(w(l, 8))) w(o, 0x74) = 0u;
    if (w(l, 0xc)) group_link_set2(l, nullptr);
    at<be<u16>>(l, 0x10) = 0;
    at<be<u16>>(l, 0x12) = 0;
    at<be<u16>>(l, 0x14) = 0;
    if (group_link_tdata2(l)[0xc] != 1) return;
    group_link_load_16_2(l);
    group_link_load_18_2(l);
}

// @gow2 000e1a90 @gow2 000e1ab4
void group_link_construct2(u8* l, u8* owner) {
    w(l, 0) = addr_of(k_group_link_vt2);
    w(l, 4) = addr_of(owner);
    w(l, 0xc) = 0u;
    w(l, 8) = 0u;
    l[0x1a] = 0;
    group_link_reset2(l);
}

// @gow2 00282f34
void model_obj_material_bind2(u8* mo, u32 a, s32 b) {
    if (u8* mi = p8(w(mo, 0x108))) {
        render::material_instance_fill2(mi, mo, a, u32(b));
        return;
    }
    u8* mi = static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(w(engine::model_obj_level(reinterpret_cast<engine::ModelObj*>(mo)), 0x68)))));
    w(mi, 4) = 0u;
    w(mi, 0x20) = 0xffffffffu;
    w(mo, 0x108) = addr_of(mi);
    render::material_instance_fill2(mi, mo, a, u32(b));
}

// @gow2 00282e9c
void model_obj_material_drop2(u8* mo) {
    if (!w(mo, 0x108)) return;
    render::material_instance_release2(p8(w(mo, 0x108)), mo);
    mem::pool_free(ptr<mem::Pool>(u32(w(engine::model_obj_level(reinterpret_cast<engine::ModelObj*>(mo)), 0x68))), p8(w(mo, 0x108)));
    w(mo, 0x108) = 0u;
}

// @gow2 00282f08
void model_obj_reset_color2(u8* mo) {
    f(mo, 0xb0) = 1.0f;
    f(mo, 0xb4) = 1.0f;
    f(mo, 0xb8) = 1.0f;
    f(mo, 0xbc) = 1.0f;
    model_obj_material_drop2(mo);
}

namespace {
extern const VFn k_helper_a_vt2[2];
extern const VFn k_helper_b_vt2[2];
extern const VFn k_helper_c_vt2[2];

void helper_free2(u8* desc, u8* o) {
    if (mem::Pool* pool = engine::dyna_pool_find(desc, mem::heap_of(addr_of(o)))) mem::pool_free(pool, o);
}

// @gow2 003a24c0 @gow2 003a24f8 @gow2 003a24dc
void helper_a_destruct2(u8* o) { w(o, 0) = addr_of(k_helper_a_vt2); }
void helper_b_destruct2(u8* o) { w(o, 0) = addr_of(k_helper_b_vt2); }
void helper_c_destruct2(u8* o) { w(o, 0) = addr_of(k_helper_c_vt2); }

// @gow2 003a2490 @gow2 003a24e8 @gow2 003a24cc
void helper_a_delete2(u8* o) {
    helper_a_destruct2(o);
    helper_free2(g_0058baa4, o);
}
void helper_b_delete2(u8* o) {
    helper_b_destruct2(o);
    helper_free2(g_00577ac8, o);
}
void helper_c_delete2(u8* o) {
    helper_c_destruct2(o);
    helper_free2(g_00577af0, o);
}

#define HR(f) reinterpret_cast<VFn>(f)
const VFn k_helper_a_vt2[2] = {HR(helper_a_destruct2), HR(helper_a_delete2)};   // 0x511e30
const VFn k_helper_b_vt2[2] = {HR(helper_b_destruct2), HR(helper_b_delete2)};   // 0x511e40
const VFn k_helper_c_vt2[2] = {HR(helper_c_destruct2), HR(helper_c_delete2)};   // 0x511e50
#undef HR
}

// @gow2 00099760
void creature_size_set2(u8* c) {
    u8* b = p8(w(c, 0x3ac));
    const f32 s = f(c, 0x160);
    f32 a = f32(f(b, 0x24)) * 16.0f;
    const f32 h = s * (f32(f(b, 0x28)) * 16.0f);
    const f32 k = s * (f32(f(b, 0x30)) * 16.0f);
    const f32 m = s * (f32(f(b, 0x34)) * 16.0f);
    a = a + a;
    const f32 wd = s * a;
    f(c, 0x120) = wd;
    f(c, 0x124) = h;
    f(c, 0x128) = wd;
    f(c, 0x12c) = 0.0f;
    f(c, 0x130) = 0.0f;
    f(c, 0x13c) = 0.0f;
    f(c, 0x134) = k;
    f(c, 0x138) = 0.0f;
    f(c, 0x144) = m;
    f(c, 0x140) = f32(f(c, 0x124)) - k;
}

// @gow2 0009c99c
void creature_set_joint2(u8* c, const char* name, u32 which) {
    if (!*name) return;
    auto* m = ptr<engine::Model>(u32(w(p8(w(c, 4)), 0xfc)));
    const s16 j = s16(model_find_joint2(m, engine::name_hash(name, 0)));
    auto& slot = at<be<s16>>(c, 0x3d0 + 2 * which);
    if (s16(slot) == j) return;
    slot = j;
    engine::model_reset_pose(m);
}

// @gow2 000677b4
void phys_actor_set_turn2(f32 a, f32 b, u8* c, s16 joint) {
    f(c, 0x280) = a;
    at<be<s16>>(c, 0x27c) = joint;
    w(c, 0x288) = 0u;
    f(c, 0x284) = b;
    w(c, 0x28c) = 0u;
}

// @gow2 000e1d18 @gow2 0009a7e0 @gow2 0009a790
void* creature_helper_a_alloc2(u8* level) { return pool_alloc_for(g_0058baa4, level); }
void* creature_helper_b_alloc2(u8* level) { return pool_alloc_for(g_00577ac8, level); }
void* creature_helper_c_alloc2(u8* level) { return pool_alloc_for(g_00577af0, level); }

// @gow2 0009ca60
void creature_movement_init2(u8* c) {
    creature_size_set2(c);
    u32 fl = w(c, 0x36c);
    if (!(fl & 4)) {
        if (u8* h = p8(w(c, 0x3b4))) {
            vcall(h, 1);
            w(c, 0x3b4) = 0u;
            fl = w(c, 0x36c);
        }
    } else if (!w(c, 0x3b4)) {
        u8* h = static_cast<u8*>(creature_helper_a_alloc2(world_current_level()));
        w(h, 0) = addr_of(k_helper_a_vt2);
        w(c, 0x3b4) = addr_of(h);
        fl = w(c, 0x36c);
    }
    if (!(fl & 0x8000)) {
        if (u8* h = p8(w(c, 0x3b8))) {
            vcall(h, 1);
            w(c, 0x3b8) = 0u;
            fl = w(c, 0x36c);
        }
    } else if (!w(c, 0x3b8)) {
        u8* h = static_cast<u8*>(creature_helper_b_alloc2(world_current_level()));
        for (u32 i = 0; i < 4; i++) f(h, 0x14 + 4 * i) = 0.0f;
        w(h, 0) = addr_of(k_helper_b_vt2);
        for (u32 i = 0; i < 4; i++) f(h, 4 + 4 * i) = 0.0f;
        for (u32 off : {0x34u, 0x24u, 0x28u, 0x2cu, 0x30u}) w(h, off) = 0u;
        w(c, 0x3b8) = addr_of(h);
        fl = w(c, 0x36c);
    }
    if (!(fl & 0x200000)) {
        if (u8* h = p8(w(c, 0x3bc))) {
            vcall(h, 1);
            w(c, 0x3bc) = 0u;
        }
    } else if (!w(c, 0x3bc)) {
        u8* h = static_cast<u8*>(creature_helper_c_alloc2(world_current_level()));
        w(h, 4) = 0u;
        w(h, 0) = addr_of(k_helper_c_vt2);
        w(c, 0x3bc) = addr_of(h);
    }
    creature_set_joint2(c, reinterpret_cast<const char*>(rel(p8(w(c, 0x3ac)) + 0x1ec)), 0);
    creature_set_joint2(c, reinterpret_cast<const char*>(rel(p8(w(c, 0x3ac)) + 0x1f0)), 1);
    auto* m = ptr<engine::Model>(u32(w(p8(w(c, 4)), 0xfc)));
    const char* own = reinterpret_cast<const char*>(rel(rel(p8(w(c, 8)) + 8) + 0x14));
    at<be<s16>>(c, 0x3dc) = *own ? s16(model_find_joint2(m, engine::name_hash(own, 0))) : s16(-1);
    u8* b = p8(w(c, 0x3ac));
    const char* pivot = reinterpret_cast<const char*>(rel(b + 0x60));
    s32 joint = -1;
    if (*pivot) {
        joint = model_find_joint2(m, engine::name_hash(pivot, 0));
        b = p8(w(c, 0x3ac));
    }
    const f32 a = (f32(f(b, 0x64)) / 180.0f) * 3.14159274f;
    const f32 h = ((f32(f(b, 0x68)) * 0.5f) / 180.0f) * 3.14159274f;
    phys_actor_set_turn2(a, h, c, s16(joint));
}

// @gow2 0009ce74
void creature_movement_setup2(f32 scale, f32 shadow, u8* c, u32 flags) {
    if (u8* o = p8(w(c, 0x1ac))) {
        f(o, 0x130) = shadow;
        if (u32(w(c, 0x16c)) & 0x200000u) {
            f(o, 0x140) = 3.2f;
            f(o, 0x144) = 6.4f;
            w(o, 0x138) = u32(w(o, 0x138)) & ~2u;
        } else {
            if (u16(at<be<u16>>(p8(w(c, 0x3ac)), 0xe)) & 0x100) w(o, 0x138) = u32(w(o, 0x138)) & ~2u;
            if (u16(at<be<u16>>(p8(w(c, 0x3ac)), 0xe)) & 0x200) {
                f(o, 0x140) = 2.4f;
                f(o, 0x144) = 8.0f;
            }
        }
    }
    f(c, 0x160) = scale;
    w(c, 0x36c) = flags;
    creature_movement_init2(c);
}

// @gow2 00066874
void actor_show_marker2(u8* a, u32 on, s32 which) {
    if (std::getenv("GOWC_MARKLOG") && (on || w(a, 0x1d8)))
        std::fprintf(stderr, "[mark] %s %d hp %.1f shown %u ra %p self %p\n", on ? "on" : "off", which, f32(f(a, 0x170)),
                     u32(w(a, 0x1d8)) != 0, __builtin_return_address(0), reinterpret_cast<void*>(&actor_show_marker2));
    if (on && u32(g_00577968) != 0 && !(u32(g_00577658) & 0x10000)) {
        if (w(a, 0x1d8)) return;
        u8* rec = rel(p8(w(a, 8)) + 8);
        u8* lst = rec + 0x28;
        if (s32(u32(w(lst, 0)) & 0xfff) <= which) return;
        u8* e = rel(rel12(lst) + u32(which) * 4);
        const f32 scale = f(e, 0), x = f(e, 4), y = f(e, 8), z = f(e, 0xc);
        const f32 lift = engine::vcall<f32>(a, 24);
        engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
        auto* il = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(u32(w(a, 4)))));
        u8* level = p8(w(il, 0x88));
        engine::ObjClass* lc = engine::obj_class_by_index(u16(at<be<u16>>(level, 6)));
        lc->vt->slot_40(lc, reinterpret_cast<engine::ObjHdr*>(level + 4));
        engine::Instance* n = engine::instance_from_name2("goMiniGameCircle");
        w(a, 0x1d8) = addr_of(n);
        engine::ObjClass* world = engine::obj_class_by_index(0x16);
        world->vt->slot_44(world);
        if (n) {
            const f32 r = scale * 0.0625f;
            const f32 zero = r * 0.0f;
            be<f32>* m = n->local.m;
            m[0] = r;    m[1] = zero; m[2] = zero;  m[3] = 0.0f;
            m[4] = zero; m[5] = r;    m[6] = zero;  m[7] = 0.0f;
            m[8] = zero; m[9] = zero; m[10] = r;    m[11] = 0.0f;
            m[12] = x;   m[13] = y + lift; m[14] = z; m[15] = 1.0f;
            engine::node_touch(n);
            engine::instance_attach2(ptr<engine::Instance>(u32(w(a, 4))), n, -3);
        }
        f(a, 0x1dc) = f(e, 0x10);
        vcall(a, 19, 1u);
        return;
    }
    if (!w(a, 0x1d8)) return;
    engine::instance_def_release2(ptr<engine::Instance>(u32(w(a, 0x1d8))));
    w(a, 0x1d8) = 0u;
    vcall(a, 19, 0u);
}

u32 actor_tie_what2(u8* o, u8 kind) {
    switch (kind) {
    case 1: case 2: case 4: case 8: return w(o, 0x2b8);
    case 0x10: return w(o, 0x1f0);
    case 0x20: case 0x40: return w(o, 0x1ec);
    default: return 0;
    }
}

// @gow2 00063124
void actor_tie2(u8* a, u8* o, s32 joint, u32 kind) {
    w(a, 0x184) = addr_of(o);
    w(a, 0x16c) = u32(w(a, 0x16c)) | 4u;
    w(a, 0x190) = kind;
    if (!o) return;
    engine::instance_set_time_group2(ptr<engine::Instance>(u32(w(o, 4))), 2);
    w(o, 0x16c) = u32(w(o, 0x16c)) | 8u;
    w(o, 0x190) = kind;
    w(o, 0x18c) = u32(joint);
    w(o, 0x188) = addr_of(a);
    if (!(u32(w(a, 0x16c)) & 0x200000u)) return;
    const u8 k = a[0x193];
    u32 icon = 0;
    if (k == 2) {
        icon = w(p8(w(o, 0x290)), 8);
    } else if (k == 0x10) {
        const u8* t = p8(w(o, 0x1e0));
        if ((t[0x71] & 2) && t[0x70] == 1) icon = engine::name_hash("PB_CircleBtnSmash", 0);
    }
    script_event_post2(0x418, actor_tie_what2(o, k), 0, 0, u32(w(a, 4)));
    if (icon) hud_slot_set2(2, s32(icon));
}

// @gow2 0006226c
void actor_untie2(u8* a) {
    u8* o = p8(w(a, 0x184));
    if (o) {
        engine::instance_set_time_group2(ptr<engine::Instance>(u32(w(o, 4))), 1);
        w(o, 0x190) = 0u;
        w(o, 0x16c) = u32(w(o, 0x16c)) & ~8u;
        w(o, 0x188) = 0u;
        w(o, 0x18c) = 0xffffffffu;
        if (u32(w(a, 0x16c)) & 0x200000u) {
            script_event_post2(0x419, actor_tie_what2(o, a[0x193]), 0, 0, u32(w(a, 4)));
            hud_slot_set2(2, 0);
        }
    }
    w(a, 0x190) = 0u;
    w(a, 0x16c) = u32(w(a, 0x16c)) & ~4u;
    w(a, 0x184) = 0u;
}

// @gow2 0007240c
u32 g_watch_handle2 = 0;   // PC: a handle [mevtie] watches; its release is printed with a backtrace
void handle_release2(u32 t, u32 handle) {
    const u32 index = handle & 0x1ff;
    if (g_watch_handle2 && handle == g_watch_handle2 && t == addr_of(g_00577518.get())) {   // PC: test aid
        void* bt[16];
        const unsigned short n = RtlCaptureStackBackTrace(0, 16, bt, nullptr);
        std::fprintf(stderr, "[hrel] handle %08x frame %u bt", handle, u32(gowc::render::g_video.frame));
        for (unsigned short i = 0; i < n; i++) std::fprintf(stderr, " %p", bt[i]);
        std::fprintf(stderr, "\n");
    }
    auto& eh = *ptr<be<u32>>(t + 8 + index * 0xc);
    const u32 inst = *ptr<be<u32>>(t + 8 + index * 0xc + 4);
    if (u32(eh) == handle && inst != 0) {
        const u32 ring = *ptr<be<u32>>(inst + 0xf4);
        u32 n = *ptr<be<u32>>(ring);
        while (n != ring && u32(*ptr<be<u32>>(n + 8)) != handle) n = *ptr<be<u32>>(n);
        if (n != ring) {
            const u32 next = *ptr<be<u32>>(n);
            const u32 prev = *ptr<be<u32>>(n + 4);
            *ptr<be<u32>>(prev) = next;
            *ptr<be<u32>>(n) = 0u;
            *ptr<be<u32>>(next + 4) = prev;
            *ptr<be<u32>>(n + 4) = 0u;
            mem::pool_free(mem::g_heaps.pool_12.get(), ptr<void>(n));
        }
    }
    eh = (u32(eh) & 0x1fffffffu) | 0xc0000000u;
    auto& free_head = *ptr<be<u32>>(t + 4);
    eh = (u32(eh) & 0xe0000000u) | (u32(free_head) & 0x1fffffffu);
    free_head = index;
}

// @gow2 000641a0
void actor_release_handle2(u8* a) {
    const u32 t = addr_of(g_00577518.get());
    if (const u32 ring = w(p8(w(a, 4)), 0xf4)) {
        for (u32 n = *ptr<be<u32>>(ring); n != ring; n = *ptr<be<u32>>(n)) {
            const u32 h = *ptr<be<u32>>(n + 8);
            if ((h & 0xe0000000u) == 0) {
                handle_release2(t, h);
                return;
            }
        }
    }
    handle_release2(t, 0);
}

namespace {
void actor_teardown2(u8* a) {
    w(a, 0) = addr_of(k_actor_vt2);
    actor_effects_stop2(0.0f, 0.0f, 0.0f, a, -1, 1);
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    auto* il = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(u32(w(a, 4)))));
    if (!(u16(*ptr<be<u16>>(u32(w(il, 0x88)) + 8)) & 2)) actor_show_marker2(a, 0, 0);
    if (u32(w(a, 0x16c)) & 4) actor_untie2(a);
    if (u32(w(a, 0x16c)) & 8) actor_untie2(p8(w(a, 0x188)));
    actor_release_handle2(a);
    w(a, 0) = addr_of(k_actor_root_vt2);
}
}

// @gow2 00063d00
void actor_push2(u8* a, engine::Vec4 v, u32 hard) {
    if (u8* hv = p8(w(a, 0x1c0))) {
        u32 hold = u32(w(p8(w(hv, 0x44)), 0x5c)) & 0x80;
        u8* head = hv + 0xa8;
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) hold |= u32(w(p8(w(n, 8)), 0x2b0)) & 0x80;
        if (hold) return;
    }
    f(a, 0xf0) = f32(v.x);
    f(a, 0xf4) = f32(v.y);
    f(a, 0xf8) = f32(v.z);
    f(a, 0xfc) = f32(v.w);
    const u32 fl = w(a, 0x16c);
    w(a, 0x16c) = fl | 0x2000000u;
    if (hard) w(a, 0x16c) = fl | 0x6000000u;
}

// @gow2 003a2548
void creature_push2(u8* c, engine::Vec4 v, u32 hard) {
    if (u16(at<be<u16>>(p8(w(c, 0x3ac)), 0xe)) & 4) return;
    actor_push2(c, v, hard);
}

// @gow2 00066bbc
s32 actor_hurt2(u8* c, f32 dmg) {
    if (u32(g_0057676c) != 0) {
        if (u32(w(c, 0x16c)) & 0x200000) return 0;
    } else if (u32(w(c, 0x16c)) & 0x200000) {
        stat_add2(3, s32(dmg));
    }
    const u32 h = w(c, 0x1b8);
    const f32 hp = f(c, 0x170);
    bool plain = false;
    if (!(h & 0xe0000000u)) {
        u8* ent = p8(addr_of(g_00577518.get()) + 8 + (h & 0x1ff) * 0xc);
        if (u32(w(ent, 0)) == h) {
            if (u8* o = p8(w(ent, 8))) {
                if ((u32(w(o, 0x168)) & 0x2000) && (u16(at<be<u16>>(rel(p8(w(c, 8))), 0xe)) & 0x40)) plain = true;
            }
        }
    }
    s32 shown = 0;
    const f32 left = hp - dmg;
    if (!plain && w(c, 0x1c0) != 0u && dmg >= 0.0f) {
        u8* rec = rel(p8(w(c, 8)) + 8);
        u8* lst = rec + 0x2c;
        const s32 n = s32(u32(w(lst, 0)) & 0xfff);
        for (s32 i = 0; i < n; ++i) {
            const s32 lv = s32(u32(w(lst, 0)));
            u8* list = lv ? ptr<u8>(addr_of(lst) + u32(lv >> 12)) : nullptr;
            u8* mark = rel(list + u32(i) * 4);
            const f32 at_hp = f(mark, 0);
            if (!(hp >= at_hp)) continue;
            if (left >= at_hp) continue;
            shown = 1;
            actor_show_marker2(c, 1, s8(mark[4]));
        }
    }
    engine::actor_set_164(reinterpret_cast<engine::Actor*>(c), left);
    w(c, 0x198) = 0u;
    return shown;
}

// @gow2 000670d4 @gow2 00067208
void actor_destruct2(u8* a) { actor_teardown2(a); }

// @gow2 00066f88
void actor_delete2(u8* a) {
    actor_teardown2(a);
    mem::free(a);
}

void creature_half_rate_leave2(u8* c);   // 0x99850
void creature_free_1c4_2(u8* c);        // 0x99914
void footprints_free2(u8* l);           // 0x11124

namespace {
void vslot_if(u8* c, u32 off, u32 slot) {
    if (u8* o = p8(w(c, off))) vcall(o, slot);
}
}

// @gow2 000e5a24 @gow2 000e5b8c
void hit_volumes_destruct2(u8* hv) {
    hit_volumes_clear2(hv);
    be<u32> q[9] = {};
    q[5] = u32(w(p8(w(hv, 0x30)), 4));
    coll_obj_set_query2(q);
    node_ring_free(hv + 0xa0);
    if (hv[0xbb] && w(hv, 0xb4)) mem::free_checked(p8(w(hv, 0xb4)));
    node_ring_free(hv + 0xa8);
    node_ring_free(hv + 0xa0);
}

// @gow2 000e42c8
void hit_volumes_free2(u8* hv) {
    if (mem::Pool* pool = engine::dyna_pool_find(g_0058baf8, mem::heap_of(addr_of(hv)))) mem::pool_free(pool, hv);
}

// @gow2 0009a664
void creature_free2(u8* c) {
    if (mem::Pool* pool = engine::dyna_pool_find(g_00577adc, mem::heap_of(addr_of(c)))) mem::pool_free(pool, c);
}

// @gow2 0009d138 @gow2 0009bad8
void creature_destruct2(u8* c) {
    w(c, 0) = addr_of(k_creature_vt2);
    creature_half_rate_leave2(c);
    creature_drop_rope2(c, 0);
    creature_free_1c4_2(c);
    footprints_free2(p8(w(c, 0x3c0)));
    vslot_if(c, 0x3b8, 1);
    vslot_if(c, 0x3bc, 1);
    vslot_if(c, 0x3b4, 1);
    if (u8* hv = p8(w(c, 0x1c0))) {
        hit_volumes_destruct2(hv);
        hit_volumes_free2(hv);
    }
    vslot_if(c, 0x3c4, 1);
    vslot_if(c, 0x3b0, 2);
    vslot_if(c, 0x3c8, 1);
    w(c, 0) = addr_of(k_phys_actor_vt2);
    actor_destruct2(c);
}

// @gow2 0009cf44
void creature_delete2(u8* c) {
    creature_destruct2(c);
    creature_free2(c);
}

// @gow2 003a0ee0
void phys_actor_destruct2(u8* a) {
    w(a, 0) = addr_of(k_phys_actor_vt2);
    actor_destruct2(a);
}

// @gow2 003a0e9c
void phys_actor_delete2(u8* a) {
    w(a, 0) = addr_of(k_phys_actor_vt2);
    actor_destruct2(a);
    mem::free(a);
}

// @gow2 00060ed4
u8* effect_find2(const be<u32>* list, u32 instance, u32 data) {
    for (u8* e = p8(*list); e; e = p8(w(e, 0))) {
        const u32 st = w(e, 0x48);
        if (st == 3 || st == 0) continue;
        const u32 h = w(e, 0x18);
        u8* ent = p8(addr_of(g_00577518.get()) + (h & 0x1ff) * 0xc);
        if (u32(w(ent, 8)) == h ? u32(w(ent, 0xc)) == instance : instance == 0)
            if (u32(w(e, 0x44)) == data) return e;
    }
    return nullptr;
}

// @gow2 00062934
void actor_effects_stop2(f32 a, f32 b, f32 c, u8* actor, s32 which, u8 flag) {
    if (!w(actor, 8)) return;
    u8* blk = rel(p8(w(actor, 8)));
    s32 end = which + 1;
    if (which < 0) {
        end = s32(u32(w(blk, 0x14)) & 0xfff);
        which = 0;
    }
    for (s32 i = which; i < end; i++) {
        const u32 bit = 1u << u32(i);
        if (!(u32(w(actor, 0x19c)) & bit)) continue;
        u8* fx = rel12(rel(p8(w(actor, 8))) + 0x14) + u32(i) * 0x4c;
        if (u8* e = effect_find2(&g_005774f0, u32(w(actor, 4)), addr_of(fx))) {
            f32 x = a, y = b, z = c;
            if (x < 0.0f) {
                z = f(fx, 0x40);
                x = f(fx, 0x38);
                y = f(fx, 0x3c);
            }
            follow_entry_fade_out2(x, y, z, e, flag);
        }
        w(actor, 0x19c) = u32(w(actor, 0x19c)) & ~bit;
    }
}

// @gow2 00062ae8
u8* actor_effects_start2(f32 a, f32 b, f32 c, u8* actor, s32 which) {
    if (!w(actor, 8)) return nullptr;
    u8* blk = rel(p8(w(actor, 8)));
    s32 end = which + 1;
    if (which < 0) {
        end = s32(u32(w(blk, 0x14)) & 0xfff);
        which = 0;
    }
    u8* last = nullptr;
    for (s32 i = which; i < end; i++) {
        const u32 bit = 1u << u32(i);
        if (u32(w(actor, 0x19c)) & bit) continue;
        u8* fx = rel12(rel(p8(w(actor, 8))) + 0x14) + u32(i) * 0x4c;
        const u32 in = w(actor, 4);
        last = follow_list_add2(reinterpret_cast<u8*>(&g_005774f0), s16(u16(at<be<u16>>(fx, 0x28))));
        if (!last) continue;
        if (a < 0.0f) {
            a = f(fx, 0x2c);
            b = f(fx, 0x30);
            c = f(fx, 0x34);
        }
        follow_entry_setup2(last, p8(in), fx);
        follow_entry_fade2(a, b, c, last);
        w(actor, 0x19c) = u32(w(actor, 0x19c)) | bit;
    }
    return last;
}

// @gow2 00062ccc
[[maybe_unused]] void actor_effects_start_mask2(u8* actor, u32 mask) {
    for (s32 i = 0; mask; i++) {
        mask >>= 1;
        actor_effects_start2(0.0f, 0.0f, 0.0f, actor, i);
    }
}

// @gow2 0006733c
void actor_reset2(u8* a) {
    if (u32(w(a, 0x16c)) & 0x200000u) {
        if (w(a, 0x1a0)) engine::c26_obj_kill_all2(ptr<engine::ObjHdr>(u32(w(a, 0x1a0))));
        if (w(a, 0x1a4)) engine::c26_obj_kill_all2(ptr<engine::ObjHdr>(u32(w(a, 0x1a4))));
    }
    actor_show_marker2(a, 0, 0);
    auto* in = ptr<engine::Instance>(u32(w(a, 4)));
    std::memcpy(reinterpret_cast<u8*>(in) + 0x20, a + 0x10, 0x40);
    engine::node_touch(in);
    engine::actor_set_xform(reinterpret_cast<engine::Actor*>(a), reinterpret_cast<const engine::Mat4*>(a + 0x10));
    std::memcpy(a + 0x110, a + 0x40, 0x10);
    for (u32 off : {0xf0u, 0xe0u, 0x100u})
        for (u32 i = 0; i < 4; i++) f(a, off + 4 * i) = 0.0f;
    actor_untie2(a);
    if (u8* o = p8(w(a, 0x188))) actor_untie2(o);
    engine::actor_set_164(reinterpret_cast<engine::Actor*>(a), f(a, 0x174));
    f(a, 0x180) = 0.0f;
    w(a, 0x16c) = u32(w(a, 0x16c)) & 0xff7e7fffu;
    actor_effects_stop2(0.0f, 0.0f, 0.0f, a, -1, 1);
    w(a, 0x17c) = 0u;
}

// @gow2 00067e64
void phys_actor_reset2(u8* a) {
    actor_reset2(a);
    w(a, 0x258) = 0u;
    w(a, 0x264) = 0u;
    for (u32 i = 0; i < 4; i++) f(a, 0x240 + 4 * i) = 0.0f;
    w(a, 0x254) = 0u;
    w(a, 0x260) = 0u;
    for (u32 i = 0; i < 4; i++) f(a, 0x230 + 4 * i) = 0.0f;
    w(a, 0x26c) = 0u;
    w(a, 0x270) = 0u;
    w(a, 0x250) = u32(g_0056bcb8);
    w(a, 0x268) = 0u;
    w(a, 0x25c) = 0u;
}

// @gow2 000d0118
void trail_pair_reset2(u8* pair) {
    if (u8* t = p8(w(pair, 4))) engine::vcall<void>(t, 4);
    if (u8* t = p8(w(pair, 8))) engine::vcall<void>(t, 4);
}

// @gow2 000656b4
void actor_place2(u8* a, const engine::Mat4* m) {
    engine::Mat4 on;
    engine::mat4_orthonormalize(&on, m);
    const engine::Mat4 xf = on;
    engine::actor_set_xform(reinterpret_cast<engine::Actor*>(a), &xf);
    actor_untie2(a);
    if (u8* l = p8(w(a, 0x188))) actor_untie2(l);
    const f32 lift = f(a, 0x134);
    for (u32 i = 0; i < 4; i++) f(a, 0x110 + 4 * i) = lift * f(a, 0x60 + 4 * i) + f32(m->m[12 + i]);
    auto* in = ptr<engine::Instance>(u32(w(a, 4)));
    std::memcpy(reinterpret_cast<u8*>(in) + 0x20, m, sizeof *m);
    engine::node_touch(in);
    if (engine::vcall<u32>(a, 14) != 0) trail_pair_reset2(p8(engine::vcall<u32>(a, 14)));
    if (u32(w(a, 0x16c)) & 0x200000u) {
        script_player_jumped2();
        player_note_placed2(u32(w(p8(u32(g_00577968)), 8)));
    }
}

// @gow2 000687bc
engine::Vec4* phys_actor_up2(engine::Vec4* out, u8* a) {
    const u32 st = at<be<u32>>(a, 0x168);
    const auto v = [a](u32 off, u32 i) { return f32(at<be<f32>>(a, off + 4 * i)); };
    if (st & 0x4000) {
        out->x = -v(0x70, 0);
        out->y = -v(0x70, 1);
        out->z = -v(0x70, 2);
        out->w = -v(0x70, 3);
    } else if (st & 3) {
        out->x = v(0x230, 0);
        out->y = v(0x230, 1);
        out->z = v(0x230, 2);
        out->w = v(0x230, 3);
    } else if (st & 0x20) {
        out->x = v(0x240, 0);
        out->y = v(0x240, 1);
        out->z = v(0x240, 2);
        out->w = v(0x240, 3);
    } else {
        out->w = 0.0f;
        out->x = 0.0f;
        out->z = 0.0f;
        out->y = 1.0f;
    }
    return out;
}

// @gow2 00067dcc
void phys_actor_place2(u8* a, const engine::Mat4* m) {
    actor_place2(a, m);
    w(a, 0x258) = 0u;
    w(a, 0x264) = 0u;
    for (u32 i = 0; i < 4; i++) f(a, 0x240 + 4 * i) = 0.0f;
    w(a, 0x254) = 0u;
    w(a, 0x260) = 0u;
    for (u32 i = 0; i < 4; i++) f(a, 0x230 + 4 * i) = 0.0f;
    w(a, 0x26c) = 0u;
    w(a, 0x270) = 0u;
    w(a, 0x250) = u32(g_0056bcb8);
    w(a, 0x268) = 0u;
    w(a, 0x25c) = 0u;
}

// @gow2 0009b9e0
void creature_place2(u8* a, const engine::Mat4* m) {
    phys_actor_place2(a, m);
    if (u32(w(a, 0x168)) & 0x400u) {
        creature_drop_rope2(a, 1);
        w(a, 0x310) = 0u;
    }
}

// @gow2 000e44dc
u32 hit_volumes_has_tag2(u8* hv, const char* name) {
    for (u32 n = w(hv, 0xa8); n != addr_of(hv + 0xa8); n = w(p8(n), 0)) {
        u8* set = p8(w(p8(w(p8(n), 8)), 0x6c));
        const u32 hash = engine::name_hash(name, 0);
        u8* list = set + 0x18;
        for (u32 i = 0, cnt = u32(w(list, 0)) & 0xfff; i < cnt; i++) {
            u8* e = rel(rel12(list) + 4 * i);
            if (e[0] == 0xd && u32(w(e, 8)) == hash) return 1;
        }
    }
    return 0;
}

// @gow2 000626c4
void instance_wake_parts2(engine::Instance* in, u32 all) {
    u8* r = reinterpret_cast<u8*>(in);
    w(r, 0xf8) = 0xffffffffu;
    if (all) engine::instance_activate_class2(in, 0x20);
    engine::instance_activate_class2(in, 0x10);
    bool breakable = false;
    for (u32 link = w(r, 0xb8 + 4 * slot_of(20)); link; link = w(p8(link), 0)) {
        if (link == 0x14) continue;
        const u32 beh = w(p8(link - 0x18), 0x20);
        if (beh && s8(p8(beh)[8]) == s8(behavior::find2("Breakable"))) {
            breakable = true;
            break;
        }
    }
    if (!breakable) engine::instance_activate_class2(in, 3);
    for (u32 link = w(r, 0xb8 + 4 * slot_of(25)); link; link = w(p8(link), 0)) {
        if (link == 0x14) continue;
        u8* o = p8(link - 0x1c);
        if (((u32(w(o, 8)) >> 16) & 0xfff) <= 10) f(o, 0xac) = 1.0f;
    }
}

// @gow2 00062588
void instance_sleep_parts2(engine::Instance* in) {
    u8* r = reinterpret_cast<u8*>(in);
    w(r, 0xf8) = 0u;
    engine::instance_deactivate_class2(in, 0x20);
    engine::instance_deactivate_class2(in, 0x10);
    engine::instance_deactivate_class2(in, 3);
    for (u32 link = w(r, 0xb8 + 4 * slot_of(25)); link; link = w(p8(link), 0)) {
        if (link == 0x14) continue;
        u8* o = p8(link - 0x1c);
        if (((u32(w(o, 8)) >> 16) & 0xfff) <= 10) w(o, 0xac) = 0u;
    }
}

namespace {
template <class F>
void instance_tree_each2(u8* in, F&& fn) {
    u8* ring = p8(w(in, 0xb4));
    if (!ring) return;
    for (u32 n = w(ring, 0); n != addr_of(ring); n = w(p8(n), 0)) {
        u8* child = p8(w(p8(n), 8));
        fn(child);
        instance_tree_each2(child, fn);
    }
}
}

// @gow2 000d0a64
void aura_effect_wake2(u8* a, u32 which) {
    if (u8* e = p8(w(a, 4 + 4 * which))) vcall(e, 6);
}

// @gow2 000d007c
void aura_reset2(u8* a) {
    if (u8* e = p8(w(a, 4))) vcall(e, 3);
    if (u8* e = p8(w(a, 8))) vcall(e, 3);
    w(a, 0x14) = u32(w(a, 0x14)) | 8u;
}

// @gow2 000d0bc8
void aura_effect_sleep2(u8* a, u32 which) {
    if (u8* e = p8(w(a, 4 + 4 * which))) vcall(e, 7);
}

// @gow2 00065c4c
void actor_sleep_tree2(u8* a) {
    if (vcall<u32>(a, 14)) {
        aura_effect_sleep2(p8(vcall<u32>(a, 14)), 0);
        aura_effect_sleep2(p8(vcall<u32>(a, 14)), 1);
    }
    u8* in = p8(w(a, 4));
    instance_sleep_parts2(ptr<engine::Instance>(addr_of(in)));
    instance_tree_each2(in, [](u8* c) { instance_sleep_parts2(ptr<engine::Instance>(addr_of(c))); });
}

// @gow2 00065eac
void actor_wake_tree2(u8* a) {
    u8* in = p8(w(a, 4));
    instance_wake_parts2(ptr<engine::Instance>(addr_of(in)), hit_volumes_has_tag2(p8(w(a, 0x1c0)), "SCR_NoShadow") ? 0u : 1u);
    instance_tree_each2(in, [](u8* c) { instance_wake_parts2(ptr<engine::Instance>(addr_of(c)), 1); });
    if (vcall<u32>(a, 14)) {
        aura_effect_wake2(p8(vcall<u32>(a, 14)), 0);
        aura_effect_wake2(p8(vcall<u32>(a, 14)), 1);
    }
}

// @gow2 000666a8 @gow2 000664dc
void actor_tree_activate_20_2(u8* a) {
    u8* in = p8(w(a, 4));
    engine::instance_activate_class2(ptr<engine::Instance>(addr_of(in)), 0x20);
    instance_tree_each2(in, [](u8* c) { engine::instance_activate_class2(ptr<engine::Instance>(addr_of(c)), 0x20); });
}
void actor_tree_activate_10_2(u8* a) {
    u8* in = p8(w(a, 4));
    engine::instance_activate_class2(ptr<engine::Instance>(addr_of(in)), 0x10);
    instance_tree_each2(in, [](u8* c) { engine::instance_activate_class2(ptr<engine::Instance>(addr_of(c)), 0x10); });
}

// @gow2 00064340
void actor_tint_tree2(u8* a, engine::Vec4 tint) {
    u8* in = p8(w(a, 4));
    foe::instance_tint_models(ptr<engine::Instance>(addr_of(in)), tint);
    instance_tree_each2(in, [&](u8* c) { foe::instance_tint_models(ptr<engine::Instance>(addr_of(c)), tint); });
}

// @gow2 00066310
void actor_tree_deactivate_20_2(u8* a) {
    u8* in = p8(w(a, 4));
    engine::instance_deactivate_class2(ptr<engine::Instance>(addr_of(in)), 0x20);
    instance_tree_each2(in, [](u8* c) { engine::instance_deactivate_class2(ptr<engine::Instance>(addr_of(c)), 0x20); });
}

// @gow2 00066144
void actor_tree_deactivate_10_2(u8* a) {
    u8* in = p8(w(a, 4));
    engine::instance_deactivate_class2(ptr<engine::Instance>(addr_of(in)), 0x10);
    instance_tree_each2(in, [](u8* c) { engine::instance_deactivate_class2(ptr<engine::Instance>(addr_of(c)), 0x10); });
}

// @gow2 000636bc
void actor_hit_volume_mark2(u8* a) {
    u8* hv = p8(w(a, 0x1c0));
    if (!hv) return;
    if (u8* v = p8(w(hv, 0xb0))) w(v, 0x2b4) = u32(w(v, 0x2b4)) | 2u;
}

// @gow2 000ac2cc
void creature_drop_rope2(u8* c, u32 stand) {
    if (std::getenv("GOWC_ROPELOG") && vcall<u32>(c, 7))
        std::printf("[ropedrop] %08x stand %u f168 %08x f16c %08x f364 %08x d %.1f ra %p self %p\n", addr_of(c), stand,
                    u32(w(c, 0x168)), u32(w(c, 0x16c)), u32(w(c, 0x364)), f32(f(c, 0x314)), __builtin_return_address(0),
                    reinterpret_cast<void*>(&creature_drop_rope2));
    if (vcall<u32>(c, 7) && s32(u32(w(c, 0x31c))) != -1)
        rope::rope_anchor_remove(reinterpret_cast<rope::SkinnedRope*>(p8(vcall<u32>(c, 7))), s32(u32(w(c, 0x31c))));
    f(c, 0x32c) = 1.0f;
    w(c, 0x318) = 0u;
    w(c, 0x31c) = 0xffffffffu;
    w(c, 0x314) = 0u;
    script_event_post2(0x41c, 0, 0, 0, u32(w(c, 4)));
    if (stand) w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 8u;
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x30u;
}

// @gow2 000ac078
void creature_rope_hang2(u8* c) {
    f(c, 0x340) = 1.0f;
    w(c, 0x368) = u32(w(c, 0x368)) & ~0x8u;
    w(c, 0x364) = u32(w(c, 0x364)) & ~0x78u;
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~1u;
    creature_moves_none2(c);
    u32 fl = u32(w(c, 0x16c));
    f(c, 0x15c) = f(p8(w(c, 0x3ac)), 0xfc);
    u8* hv = p8(w(c, 0x1c0));
    u16 st;
    if (fl & 0x20) {
        w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 0x400u;
        u8* v = p8(w(hv, 0xb0));
        if (!v || !(u32(w(p8(w(v, 0x68)), 8)) & 4)) hit_volumes_clear2(hv);
        st = f(c, 0x2d8) != 0.0f ? 0x45 : 0x44;
    } else {
        if (!(u32(w(c, 0x168)) & 0x400)) {
            w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 0x400u;
            hit_volumes_clear2(hv);
            fl = u32(w(c, 0x16c));
        }
        if (fl & 0x40) st = 0x46;
        else if (!(fl & 0x10)) st = 0;
        else if (u32(w(c, 0x364)) & 0x100) st = 0x43;
        else {
            f32 x = f(c, 0x2d4);
            st = x > 0.0f ? 0x42 : x < 0.0f ? 0x41 : 0x40;
        }
    }
    u8* ac = p8(w(c, 0x3b0));
    at<be<u16>>(ac, 0xd2) = st;
    w(ac, 0xd8) = 0u;
}

// @gow2 000a5c28
void creature_helper_c_lost2(u8* c) {
    script_event_post2(0x422, u32(w(p8(w(c, 0x3bc)), 8)), 0, 0, u32(w(c, 4)));
    w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 8u;
}

// @gow2 000d0ac0
void aura_level_gone2(u8* a, u32 level) {
    engine::ObjClass* mgr = engine::obj_class_by_index(1);
    for (u32 off = 4; off != 0xc; off += 4) {
        u8* e = p8(w(a, off));
        if (!e || !w(e, 0xc)) continue;
        u8* lvl = static_cast<u8*>(mgr->vt->slot_50(mgr, ptr<engine::ObjHdr>(u32(w(e, 0xc)))));
        if (u32(w(lvl, 0x88)) != level) continue;
        if (u8* x = p8(w(a, off))) vcall(x, 1);
        w(a, off) = 0u;
    }
}

// @gow2 0009bebc
void creature_level_gone2(u8* c, u32 level) {
    if (u32(w(c, 0x260)) == level) {
        for (u32 i = 0; i < 4; i++) f(c, 0x230 + 4 * i) = 0.0f;
        w(c, 0x254) = 0u;
        w(c, 0x260) = 0u;
        w(c, 0x270) = 0u;
        w(c, 0x26c) = 0u;
    }
    if (u32(w(c, 0x264)) == level) {
        for (u32 i = 0; i < 4; i++) f(c, 0x240 + 4 * i) = 0.0f;
        w(c, 0x264) = 0u;
        w(c, 0x258) = 0u;
    }
    if (u32(w(c, 0x268)) == level) {
        f(c, 0x250) = *reinterpret_cast<const be<f32>*>(g_0056bc90 + 0x28);
        w(c, 0x268) = 0u;
        w(c, 0x25c) = 0u;
    }
    engine::ObjClass* mgr = engine::obj_class_by_index(1);
    if (u32 rope = vcall<u32>(c, 7)) {
        u8* lvl = static_cast<u8*>(mgr->vt->slot_50(mgr, ptr<engine::ObjHdr>(u32(w(p8(rope), 4)))));
        if (u32(w(lvl, 0x88)) == level) creature_drop_rope2(c, 0);
    }
    if (u8* h = p8(w(c, 0x3bc))) {
        if (u32 o = w(h, 4)) {
            u8* lvl = static_cast<u8*>(mgr->vt->slot_50(mgr, ptr<engine::ObjHdr>(u32(w(p8(o), 0)))));
            if (u32(w(lvl, 0x88)) == level) creature_helper_c_lost2(c);
        }
    }
    if (u32 aura = vcall<u32>(c, 14)) aura_level_gone2(p8(aura), level);
}

// @gow2 0009e9c8
void creature_release2(u8* c, u32 wake) {
    const u32 h = w(c, 0x3cc);
    u8* ent = p8(addr_of(g_00577518.get()) + (h & 0x1ff) * 0xc);
    if (u32(w(ent, 8)) == h) {
        if (u8* o = p8(w(ent, 0xc))) {
            if (wake) {
                u8* src = o + 0x20;
                if (s16(u16(at<be<u16>>(o, 0x60))) != -1) {
                    if (u64(at<be<u64>>(o, 0x68)) != u64(engine::g_xform_stamp))
                        engine::node_update_world(reinterpret_cast<engine::WorldNode*>(o), engine::g_xform_stamp);
                    src = o + 0x70;
                }
                engine::Mat4 m{};
                for (u32 i = 0; i < 16; ++i) m.m[i] = f32(f(src, i * 4));
                engine::vcall<void>(c, 5, &m);
            }
            be<u32> msg[5] = {};
            *reinterpret_cast<be<u16>*>(msg) = 0x40cu;
            engine::message_post2(engine::obj_class_by_index(19), o, msg);
            w(c, 0x3cc) = 0u;
        }
    }
    if (!wake) return;
    actor_wake_tree2(c);
    actor_tree_activate_20_2(c);
    actor_tree_activate_10_2(c);
    w(c, 0x308) = u32(w(c, 0x30c));
    actor_hit_volume_mark2(c);
}

// @gow2 00099e68
void creature_land2(u8* c, f32 rate, u32 how) {
    for (u32 i = 0; i < 4; i++) f(c, 0x230 + 4 * i) = 0.0f;
    w(c, 0x254) = 0u;
    w(c, 0x260) = 0u;
    w(c, 0x270) = 0u;
    w(c, 0x26c) = 0u;
    if (!(how & 1)) w(c, 0x368) = u32(w(c, 0x368)) | 4u;
    const bool landing = (how & 4) != 0;
    if (landing) w(c, 0x364) = u32(w(c, 0x364)) | 0x200u;
    if ((u32(w(c, 0x36c)) & 4) && !(u32(w(c, 0x16c)) & 0x8000u)) {
        creature_slide_start2(static_cast<u8*>(c));
        return;
    }
    u8* hv = p8(w(c, 0x1c0));
    u8* cur = p8(w(hv, 0xb0));
    bool settled = true;
    bool may_clear = true;
    if (cur) {
        settled = !((u32(w(p8(w(cur, 0x68)), 8)) >> 1) & 1);
        may_clear = f32(f(p8(w(hv, 0x30)), 0x170)) > 0.0f && settled;
    }
    const u32 cur_set = cur ? u32(w(cur, 0x68)) : 0u;
    const u32 want = (u32(w(c, 0x16c)) & 0x200000u) ? (g_00577968 ? u32(w(p8(u32(g_00577968)), 0x34)) : 0u)
                                                     : addr_of(rel(p8(w(c, 0x3ac)) + 0x54));
    if (may_clear && cur_set != want) hit_volumes_clear2(hv);
    u8* blk = p8(w(c, 0x3ac));
    const u32 k = w(c, 0x168);
    bool count_fall = false;
    if (!(how & 2)) {
        if (k & 4) return;
        if (k & 8) count_fall = true;
    } else if (k & 8) {
        count_fall = true;
    }
    if (count_fall) {
        if (!settled && !(f32(f(c, 0xe4)) < (f32(f(blk, 0x38)) - 2.0f) * -16.0f)) {
        } else {
            f(c, 0x33c) = f32(f(c, 0x33c)) + rate;
        }
    } else {
        if ((k & 4) && f32(f(c, 0xe4)) > f32(f(blk, 0x78)) * -16.0f) return;
        w(c, 0x168) = (k & 0xffff0000u) | 8u;
        w(c, 0x33c) = 0u;
    }
    u16 stance = 0x67;
    if (!landing) {
        const f32 up = f(c, 0x2d8);
        if (f32(f(c, 0xe4)) < -(f32(f(blk, 0x3c)) * 16.0f)) stance = 6;
        else if (up > -16.0f && up < 16.0f) stance = 8;
        else stance = 4;
    }
    u8* ac = p8(w(c, 0x3b0));
    w(ac, 0xd8) = 0u;
    at<be<u16>>(ac, 0xd2) = stance;
    w(c, 0x15c) = 0x551184e7u;
}

// @gow2 0006766c
void actor_note_hit2(u8* a, CollHit2* hit) {
    if (s32(g_00577de8) != 0xb) return;
    const u32 mat = hit->material;
    if (mat == 0) return;
    const u32 field = (u32(w(a, 0x16c)) & 0x200000u) ? u32(g_00576850) : u32(g_00576854);
    const s32 damage = s32(u32(w(p8(mat + field), 0)));
    if (damage == 0) return;
    const u32 fx = w(p8(mat + u32(g_0057685c)), 0);
    alignas(16) be<f32> n[4] = {hit->normal.x, hit->normal.y, hit->normal.z, hit->normal.w};
    vcall(a, 22, f32(f64(damage)), static_cast<const be<f32>*>(n), fx, 0u);
}

// @gow2 0006ba70
u32 creature_ceiling_probe2(u8* c, engine::Vec4* p, engine::Vec4 from, u32 snap, u32 mask, be<f32>* dot) {
    using V = std::array<f32, 4>;
    auto ld = [](const u8* b) { V v; for (u32 i = 0; i < 4; i++) v[i] = *reinterpret_cast<const be<f32>*>(b + 4 * i); return v; };
    auto add = [](V a, V b) { V r; for (u32 i = 0; i < 4; i++) r[i] = a[i] + b[i]; return r; };
    auto vec = [](V a) { return engine::Vec4{a[0], a[1], a[2], a[3]}; };
    const f32 pt = f(c, 0x134);
    const f32 sx = f(c, 0x120), sy = f(c, 0x124), sz = f(c, 0x128);
    const f32 reach = pt + std::fabs(f32(p->y) - f32(from.y));
    f32 down = (sy - pt) - 1.0f;
    if (!(reach > down)) down = reach;
    const V p0 = {p->x, p->y, p->z, p->w};
    const V row0 = ld(c + 0x50), up = ld(c + 0x60), row2 = ld(c + 0x70);
    V q, g, b, nq;
    for (u32 i = 0; i < 4; i++) {
        q[i] = (-sx * row0[i]) * 0.5f;
        g[i] = (sz * row2[i]) * 0.5f;
        b[i] = (sz * -row2[i]) * 0.5f;
        nq[i] = -q[i];
    }
    const f32 d = sy - (down + pt);
    const f32 l = down + reach;
    V st, e;
    for (u32 i = 0; i < 4; i++) st[i] = std::fmaf(up[i], d, p0[i]);
    for (u32 i = 0; i < 4; i++) e[i] = std::fmaf(up[i], l, st[i]);
    const V gpq = add(g, q), gmq = add(g, nq);
    V ends[5];
    s32 n;
    if (u32(w(c, 0x168)) & 0x30) {
        n = 4;
        ends[0] = add(gmq, e);
        ends[1] = add(gpq, e);
        ends[2] = add(q, e);
        ends[3] = add(nq, e);
    } else {
        n = 5;
        ends[0] = e;
        ends[1] = add(add(nq, b), e);
        ends[2] = add(add(q, b), e);
        ends[3] = add(gmq, e);
        ends[4] = add(gpq, e);
    }
    CollQuery2& qy = coll_query2();
    qy._00 = ~(u32(w(c, 0x274)) | 0x1eb1ff7u);
    qy.mask = mask | (u32(w(c, 0x278)) & 0x4300000u) | 0x41010042u;
    qy.report = nullptr;
    qy.flags = 2;
    qy._10[0] = 0;
    qy._10[1] = u32(w(c, 4));
    qy._10[2] = 0;
    qy.data = 0;
    qy._20 = 0;
    level_query_begin2(u32(g_006b9ce8), *p, 40.0f);
    u32 ok = 0;
    for (s32 i = 0; i < n; ++i) {
        if (level_hit_segment2(u32(g_006b9ce8), vec(st), vec(ends[i])) == 0) continue;
        CollHit2& h = coll_hit2();
        f32 cs = up[1] * f32(h.normal.y);
        cs = std::fmaf(up[0], f32(h.normal.x), cs);
        cs = std::fmaf(up[2], f32(h.normal.z), cs);
        *dot = cs;
        actor_note_hit2(c, &h);
        if (f32(*dot) >= -0.1f) continue;
        const f32 y = pt + (f32(h.point.y) - sy);
        if (!snap || !(u32(w(c, 0x168)) & 0x800)) {
            if (f32(p->y) <= y) break;
        }
        p->y = y;
        if (!snap) {
            ok = 1;
            break;
        }
        const u32 mat = h.material;
        if (!(u32(w(p8(mat + u32(g_00576838)), 0)) & 0x100)) break;
        const u32 shape = h.shape;
        w(c, 0x254) = mat;
        w(c, 0x260) = shape ? u32(w(p8(shape), 0x48)) : 0u;
        for (u32 j = 0; j < 4; j++) f(c, 0x230 + 4 * j) = (&h.normal.x)[j];
        w(c, 0x26c) = shape ? u32(w(p8(shape), 0x18)) : 0u;
        w(c, 0x270) = u32(u16(h._30));
        ok = 1;
        break;
    }
    level_query_end2(u32(g_006b9ce8));
    return ok;
}

// @gow2 0006c174
u32 creature_ground_probe2(u8* c, engine::Vec4* p, engine::Vec4 from, u32 mask, be<f32>* dot) {
    using V = std::array<f32, 4>;
    auto ld = [](const u8* b) { V v; for (u32 i = 0; i < 4; i++) v[i] = *reinterpret_cast<const be<f32>*>(b + 4 * i); return v; };
    auto add = [](V a, V b) { V r; for (u32 i = 0; i < 4; i++) r[i] = a[i] + b[i]; return r; };
    auto sub = [](V a, V b) { V r; for (u32 i = 0; i < 4; i++) r[i] = a[i] - b[i]; return r; };
    auto mul = [](V a, f32 k) { V r; for (u32 i = 0; i < 4; i++) r[i] = a[i] * k; return r; };
    auto neg = [](V a) { V r; for (u32 i = 0; i < 4; i++) r[i] = -a[i]; return r; };
    auto vec = [](V a) { return engine::Vec4{a[0], a[1], a[2], a[3]}; };
    const V p0 = {p->x, p->y, p->z, p->w};
    const f32 dy = p0[1] - f32(from.y);
    const f32 dx = p0[0] - f32(from.x);
    const f32 dz = p0[2] - f32(from.z);
    const f32 pt = f(c, 0x134);
    f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (!(len > f32(f(c, 0x144)))) len = f(c, 0x144);
    f32 k = std::fmaf(len, 1.1f, -pt);
    if (k <= 0.0f) k = 0.0f;
    const V row0 = ld(c + 0x50), up = ld(c + 0x60), row2 = ld(c + 0x70);
    const f32 sx = -f32(f(c, 0x120)), sz = f(c, 0x128);
    const V q = mul(mul(mul(row0, sx), 0.5f), 0.5f);
    const V g = mul(mul(row2, sz), 0.5f);
    V s;
    for (u32 i = 0; i < 4; i++) s[i] = std::fmaf(k, up[i], p0[i]);
    const f32 l2 = len + pt;
    V e;
    for (u32 i = 0; i < 4; i++) e[i] = p0[i] - up[i] * l2;
    V ends[5];
    s32 n;
    if (u32(w(c, 0x168)) & 0x30) {
        n = 4;
        const V q2 = add(q, q);
        ends[0] = add(sub(g, q2), e);
        ends[1] = add(add(g, q2), e);
        ends[2] = add(q, e);
        ends[3] = sub(e, q);
    } else {
        n = 5;
        V b;
        for (u32 i = 0; i < 4; i++) b[i] = sz * -ld(c + 0x70)[i] * 0.5f;
        ends[0] = e;
        ends[1] = add(add(b, neg(q)), e);
        ends[2] = add(add(g, neg(q)), e);
        ends[3] = add(add(g, q), e);
        ends[4] = add(add(q, b), e);
    }
    CollQuery2& qy = coll_query2();
    qy._00 = ~(u32(w(c, 0x274)) | 0x1eb1ff7u);
    qy.mask = mask | (u32(w(c, 0x278)) & 0x4300000u) | 0x41010042u;
    qy.report = nullptr;
    qy.flags = 2;
    qy._10[0] = 0;
    qy._10[1] = u32(w(c, 4));
    qy._10[2] = 0;
    qy.data = 0;
    qy._20 = 0;
    level_query_begin2(u32(g_006b9ce8), *p, 32.0f);
    u32 ok = 0;
    for (s32 i = 0; i < n; ++i) {
        if (level_hit_segment2(u32(g_006b9ce8), vec(s), vec(ends[i])) == 0) continue;
        CollHit2& h = coll_hit2();
        f32 cs = up[1] * f32(h.normal.y);
        cs = std::fmaf(up[0], f32(h.normal.x), cs);
        cs = std::fmaf(up[2], f32(h.normal.z), cs);
        *dot = cs;
        if (cs > 0.1f) {
            const u32 shape = h.shape;
            w(c, 0x254) = u32(h.material);
            const u32 group = shape ? u32(w(p8(shape), 0x48)) : 0u;
            w(c, 0x260) = group;
            for (u32 j = 0; j < 4; j++) f(c, 0x230 + 4 * j) = (&h.normal.x)[j];
            if (group == 0) {
                w(c, 0x270) = 0u;
                w(c, 0x26c) = 0u;
            }
            p->y = pt + f32(h.point.y);
            const V nn = ld(c + 0x230);
            V v = ld(c + 0xe0);
            f32 into = nn[1] * v[1];
            into = std::fmaf(nn[0], v[0], into);
            into = std::fmaf(nn[2], v[2], into);
            for (u32 j = 0; j < 4; j++) f(c, 0xe0 + 4 * j) = v[j] - into * nn[j];
            if (f32(f(c, 0xe4)) > 0.0f) f(c, 0xe4) = 0.0f;
            const u32 sh = h.shape;
            w(c, 0x26c) = sh ? u32(w(p8(sh), 0x18)) : 0u;
            w(c, 0x270) = u32(u16(h._30));
            ok = 1;
        }
        actor_note_hit2(c, &coll_hit2());
        break;
    }
    level_query_end2(u32(g_006b9ce8));
    return ok;
}

// @gow2 0006c904
u32 creature_step_up2(u8* c, engine::Vec4* p, engine::Vec4 from, u32 mask) {
    const f32 px = p->x, py = p->y, pz = p->z, pw = p->w;
    const f32 dy = py - f32(from.y);
    const f32 dx = px - f32(from.x);
    const f32 dz = pz - f32(from.z);
    const f32 pt = f(c, 0x134);
    f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (!(len > f32(f(c, 0x144)))) len = f(c, 0x144);
    f32 k = std::fmaf(len, 1.1f, -pt);
    if (!(k > 0.0f)) k = 0.0f;
    const f32 ux = f(c, 0x60), uy = f(c, 0x64), uz = f(c, 0x68), uw = f(c, 0x6c);
    const f32 l2 = len + pt;
    const engine::Vec4 s{std::fmaf(k, ux, px), std::fmaf(k, uy, py), std::fmaf(k, uz, pz), std::fmaf(k, uw, pw)};
    const engine::Vec4 e{px - l2 * ux, py - l2 * uy, pz - l2 * uz, pw - l2 * uw};
    CollQuery2& qy = coll_query2();
    qy._00 = ~(u32(w(c, 0x274)) | 0x1eb1ff7u);
    qy.mask = mask | (u32(w(c, 0x278)) & 0x4300000u) | 0x41010042u;
    qy.report = nullptr;
    qy.flags = 2;
    qy._10[0] = 0;
    qy._10[1] = u32(w(c, 4));
    qy._10[2] = 0;
    qy.data = 0;
    qy._20 = 0;
    if (level_hit_segment2(u32(g_006b9ce8), s, e) == 0) return 0;
    CollHit2& h = coll_hit2();
    f32 cs = f32(h.normal.y) * uy;
    cs = std::fmaf(f32(h.normal.x), ux, cs);
    cs = std::fmaf(f32(h.normal.z), uz, cs);
    if (!(cs > 0.1f)) return 0;
    p->y = pt + f32(h.point.y);
    return 1;
}

// @gow2 000636ec
void actor_stop2(u8* a) {
    w(a, 0x168) = u32(w(a, 0x168)) & ~0x02000000u;
    for (u32 i = 0; i < 4; i++) f(a, 0xf0 + 4 * i) = 0.0f;
    for (u32 i = 0; i < 4; i++) f(a, 0xe0 + 4 * i) = 0.0f;
}

// @gow2 0009a5d8
void creature_stop2(u8* c) {
    actor_stop2(c);
    creature_size_set2(c);
}

// @gow2 0009b83c
void creature_hurt_note2(u8* c, f32 amount, const be<f32>* normal, u32 fx, u32 full) {
    f32 v;
    if (full != 0) {
        v = f(c, 0x174);
    } else {
        const f32 lim = f32(f(c, 0x174)) * 10.0f;
        if (amount > -1.0f) v = (amount >= lim) ? lim : amount;
        else v = (-1.0f < lim) ? -1.0f : lim;
    }
    // PC: GOWC_HITLOG, b190: who notes a lethal hurt on the hero
    if (static const bool hl = std::getenv("GOWC_HITLOG") != nullptr; hl && v >= 999.0f && u32(g_00577968) &&
        addr_of(c) == u32(w(p8(u32(g_00577968)), 4))) {
        void* bt[10];
        const unsigned short n = RtlCaptureStackBackTrace(0, 10, bt, nullptr);
        std::fprintf(stderr, "[hit] note %.1f fx %08x full %u bt", v, fx, full);
        for (unsigned short i = 0; i < n; i++) std::fprintf(stderr, " %p", bt[i]);
        std::fprintf(stderr, "\n");
    }
    f(c, 0x300) = v;
    for (u32 i = 0; i < 4; i++) f(c, 0x2f0 + 4 * i) = normal[i];
    w(c, 0x304) = fx;
}

// @gow2 003a218c
u8* creature_block_370_2(u8* c) { return c + 0x370; }
// @gow2 003a2198
u32 creature_anim_ctl2(u8* c) { return w(c, 0x3b0); }
// @gow2 003a21b8
f32 creature_tmpl_1c2(u8* c) { return f(p8(w(c, 0x3ac)), 0x1c); }
// @gow2 003a21c4
f32 creature_ratio_308_2(u8* c) { return f32(f(c, 0x308)) / f32(f(c, 0x30c)); }
// @gow2 003a21d4
s32 creature_308_zero2(u8* c) { return f32(f(c, 0x308)) == 0.0f ? 1 : 0; }

// @gow2 0009bcc8
u8* creature_motion_record2(u8* c) {
    u8* stack = p8(w(c, 0x3b0)) + 0xe2;
    const u32 field = addr_of(p8(w(c, 8)) + 0x1c);
    const s32 off = s32(u32(w(p8(field), 0)));
    const u32 table = off ? u32(off >> 12) + field : 0u;
    const s8 count = s8(stack[4] + 1);
    for (s32 i = s32(count) - 1; i >= 0; --i) {
        const u32 slot = table + u32(s32(s8(stack[i])) * 4);
        const u32 e = w(p8(slot), 0);
        if (!e) continue;
        const u32 at4 = e + slot + 4;
        const u32 v = w(p8(at4), 0);
        if (v && v + at4) return p8(v + at4);
    }
    return nullptr;
}

// @gow2 0009f8c0
void creature_knock_down2(u8* c) {
    f(c, 0x340) = 1.0f;
    w(c, 0x364) = u32(w(c, 0x364)) & 0xffffdd87u;
    w(c, 0x368) = u32(w(c, 0x368)) & ~0x208u;
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x01000000u;
    w(c, 0x368) = u32(w(c, 0x368)) & ~1u;
    at<be<u32>>(c, 0x15c) = 0x551184e7u;
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~1u;
    w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 2u;
    u8* hv = p8(w(c, 0x1c0));
    const u32 head = addr_of(hv + 0xa8);
    if (!(u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000)) {
        for (u32 n = w(hv, 0xa8); n != head; n = w(p8(n), 0)) {
            u8* o = p8(w(p8(n), 8));
            const u32 now = u32(gowc::render::g_video.frame);
            if (u32(w(o, 0x50)) != now) {
                w(o, 0x50) = now;
                game::move_events2(static_cast<u8*>(static_cast<void*>(o)));
            }
        }
    }
    u32 fall = u32(w(p8(w(hv, 0x44)), 0x5c)) & 0x08000000u;
    for (u32 n = w(hv, 0xa8); n != head; n = w(p8(n), 0)) fall |= u32(w(p8(w(p8(n), 8)), 0x2b0)) & 0x08000000u;
    if (fall) return;
    u8* h2 = p8(w(c, 0x1c0));
    if (w(h2, 0xb0) != 0u && f32(f(p8(w(h2, 0x30)), 0x170)) <= 0.0f) return;
    u8* ac = p8(w(c, 0x3b0));
    w(ac, 0xd8) = 0u;
    at<be<u16>>(ac, 0xd2) = 0x29;
    hit_volumes_clear2(p8(w(c, 0x1c0)));
}

// @gow2 000a9950
void creature_hold_stance2(u8* c) {
    const u32 k = w(c, 0x190);
    const f32 side = f(c, 0x2d0), fwd = f(c, 0x2d8);
    auto by_kind = [&](u16 one, u16 two, u16 none) -> u16 {
        const u8 kind = p8(w(p8(w(c, 0x184)), 0x290))[4];
        if (kind == 0) return none;
        if (kind == 1) return s32(k) < 0 ? two : one;
        if (kind == 2) return s32(k) < 0 ? one : two;
        return 0;
    };
    u16 code;
    if (k & 1) {
        if (u32(w(c, 0x364)) & 0x400) code = 0x53;
        else if (side == 0.0f && fwd == 0.0f) code = 0x4e;
        else if (std::fabs(side) > std::fabs(fwd)) code = side < 0.0f ? 0x4f : 0x50;
        else code = fwd > 0.0f ? 0x51 : 0x52;
    } else if (k & 2) {
        if (u32(w(c, 0x364)) & 0x400) code = 0x53;
        else if (fwd > 0.0f) code = by_kind(0x59, 0x5b, 0x57);
        else if (fwd < 0.0f) code = by_kind(0x5a, 0x5c, 0x58);
        else code = 0x56;
    } else if (k & 0x10) {
        if (f32(f(p8(w(c, 0x184)), 0x204)) < 1.0f) {
            code = 0x5f;
        } else {
            hud_slot_set2(2, 0);
            code = 0x61;
        }
    } else if (k & 0x20) {
        code = 0x62;
    } else if (k & 4) {
        code = 0x5d;
    } else {
        code = fwd != 0.0f ? 1 : 0;
    }
    u8* ac = p8(w(c, 0x3b0));
    at<be<u16>>(ac, 0xd2) = code;
    w(ac, 0xd8) = 0u;
}

// @gow2 0009fa78
void creature_stand2(u8* c) {
    u8* hv = p8(w(c, 0x1c0));
    const u32 head = addr_of(hv + 0xa8);
    if (!(u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000)) {
        for (u32 n = w(hv, 0xa8); n != head; n = w(p8(n), 0)) {
            u8* o = p8(w(p8(n), 8));
            const u32 now = u32(gowc::render::g_video.frame);
            if (u32(w(o, 0x50)) != now) {
                w(o, 0x50) = now;
                game::move_events2(static_cast<u8*>(static_cast<void*>(o)));
            }
        }
    }
    u32 fall = u32(w(p8(w(hv, 0x44)), 0x5c)) & 0x08000000u;
    for (u32 n = w(hv, 0xa8); n != head; n = w(p8(n), 0)) fall |= u32(w(p8(w(p8(n), 8)), 0x2b0)) & 0x08000000u;
    if (fall) {
        creature_knock_down2(c);
        return;
    }
    f(c, 0x340) = 1.0f;
    w(c, 0x364) = u32(w(c, 0x364)) & 0xffffdd87u;
    w(c, 0x368) = u32(w(c, 0x368)) & ~0x208u;
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x01000000u;
    w(c, 0x368) = u32(w(c, 0x368)) & ~1u;
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~1u;
    w(c, 0x368) = u32(w(c, 0x368)) & 0xffeffffbu;
    const u32 k = w(c, 0x16c);
    w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 1u;
    if (k & 4) {
        creature_hold_stance2(c);
        return;
    }
    u8* ac = p8(w(c, 0x3b0));
    if (k & 0x80) {
        w(ac, 0xd8) = 0u;
        at<be<u16>>(ac, 0xd2) = 0x33;
        return;
    }
    u32 keep = 8;
    if (u8* m = p8(w(p8(w(c, 0x1c0)), 0xb0))) keep = p8(w(m, 0x6c))[5] & 8;
    const bool moving = u32(w(c, 0x364)) & 1;
    u8* rec = vcall<u8*>(c, 36);
    u16 stance = moving ? 0xe : 1;
    f(c, 0x15c) = moving ? f32(f(rec, 0x20)) : f32(f(rec, 4));
    if (f32(f(c, 0x2d8)) <= 0.0f) {
        bool turn = (u32(w(c, 0x16c)) & 0x200000u) != 0;
        if (!turn) {
            const f32 vx = f(c, 0x390), vz = f(c, 0x398);
            f32 nx = vx, ny = 0.0f, nz = vz;
            const f32 len = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, 0.0f)));
            if (len != 0.0f) {
                const f32 inv = 1.0f / len;
                nz = vz * inv;
                nx = vx * inv;
                ny = inv * 0.0f;
            }
            const f32 d = std::fmaf(-f32(f(c, 0x78)), nz, std::fmaf(-f32(f(c, 0x74)), ny, -(f32(f(c, 0x70)) * nx)));
            stance = 0xd;
            turn = !(d <= 0.995f);
        }
        if (turn) stance = moving ? 0xf : 0;
    }
    if (!keep) w(c, 0x15c) = 0u;
    w(ac, 0xd8) = 0u;
    at<be<u16>>(ac, 0xd2) = stance;
}

// @gow2 0009fe1c
void creature_reset2(u8* c, u32 how) {
    const f32 rate = engine::obj_time_rate2(ptr<engine::ObjHdr>(u32(w(c, 4))), 0);
    phys_actor_reset2(c);
    for (u32 i = 0; i < 4; i++) f(c, 0x2d0 + 4 * i) = 0.0f;
    for (u32 i = 0; i < 4; i++) f(c, 0x2e0 + 4 * i) = 0.0f;
    w(c, 0x368) = 0u;
    w(c, 0x364) = 0u;
    for (u32 off : {0x33cu, 0x328u, 0x360u, 0x35cu, 0x358u, 0x354u, 0x334u, 0x338u, 0x330u, 0x348u, 0x32cu, 0x320u,
                    0x324u})
        f(c, off) = 0.0f;
    creature_release2(c, 1);
    c[0x3e9] = 0xff;
    w(c, 0x3cc) = 0u;
    creature_drop_rope2(c, 0);
    if (u8* hv = p8(w(c, 0x1c0))) hit_volumes_reset2(hv);
    if (u8* ac = p8(w(c, 0x3b0))) anim_ctl_reset2(ac);
    if (u8* h = p8(w(c, 0x3b4))) walker_set_matrix2(h, reinterpret_cast<const engine::Mat4*>(c + 0x50));
    if (u8* h = p8(w(c, 0x3b8))) {
        for (u32 i = 0; i < 4; i++) f(h, 0x14 + 4 * i) = 0.0f;
        for (u32 i = 0; i < 4; i++) f(h, 4 + 4 * i) = 0.0f;
        for (u32 off : {0x34u, 0x24u, 0x28u, 0x2cu, 0x30u}) w(h, off) = 0u;
    }
    if (u8* h = p8(w(c, 0x3bc))) w(h, 4) = 0u;
    if (u8* a = p8(w(c, 0x3c4))) aura_reset2(a);
    if (u8* g = p8(w(c, 0x1c4))) group_link_reset2(g);
    if (u8* b = p8(w(c, 0x3c8))) vcall(b, 3);
    if (u8* o = p8(w(c, 0x3c0))) inst_list_reset2(o);
    if (how & 1) {
        creature_land2(c, rate, 2);
        engine::Vec4 pt;
        engine::actor_point(&pt, reinterpret_cast<engine::Actor*>(c), engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f},
                            engine::obj_time_rate2(ptr<engine::ObjHdr>(u32(w(c, 4))), 0));
        const engine::Vec4 from{f(c, 0x110), f(c, 0x114), f(c, 0x118), f(c, 0x11c)};
        be<f32> hit = 0.0f;
        if (creature_ground_probe2(c, &pt, from, 0x48020000u, &hit)) {
            u32 slide = w(p8(w(c, 0x254) + u32(g_00576838)), 0) & 0x20;
            if (slide && f32(f(c, 0x234)) > 0.95f) slide = 0;
            if (f32(hit) <= 0.5f || slide) creature_knock_down2(c);
            else creature_stand2(c);
        } else if (u32(w(c, 0x36c)) & 0x80000) {
            be<f32> hit2 = 0.0f;
            if (creature_ceiling_probe2(c, &pt, from, 1, 0x48020000u, &hit2) && w(c, 0x254) && f32(hit2) < -0.5f) creature_settle2(c);
        }
        for (u32 i = 0; i < 4; i++) f(c, 0xe0 + 4 * i) = 0.0f;
        foe::phys_actor_follow_joint(reinterpret_cast<engine::PhysActor*>(c));
    } else if (how & 2) {
        creature_fall_move2(c);
    }
    vcall(c, 6);
    alignas(16) be<f32> zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    vcall(c, 22, 0.0f, zero, 0u, 0u);
    u8* blk = p8(w(c, 0x3ac));
    f(c, 0x308) = f(blk, 0x50);
    f(c, 0x30c) = f(blk, 0x50);
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x1000u;
    const u16 bf = at<be<u16>>(blk, 0xe);
    if (bf & 1) w(c, 0x364) = u32(w(c, 0x364)) | 0x20000u;
    if (bf & 8) w(c, 0x364) = u32(w(c, 0x364)) | 0x10000u;
    if (u8* mo = p8(w(c, 0x1a8))) {
        if (u32(w(c, 0x16c)) & 0x200000u) {
            at<be<u64>>(mo, 0xc0) = u64(at<be<u64>>(mo, 0xc0)) | 8u;
            at<be<u64>>(mo, 0xc8) = u64(at<be<u64>>(mo, 0xc8)) & ~u64(8);
        }
    }
    if (u32(w(c, 0x16c)) & 0x200000u) g_00577500 = 0u;
    if (u16(at<be<u16>>(p8(w(c, 0x3ac)), 0xe)) & 0x10) w(c, 0x364) = u32(w(c, 0x364)) & ~0x40000u;
    u8* in = p8(w(c, 4));
    at<be<u16>>(in, 0xf0) = u16(at<be<u16>>(in, 0xf0) | 0x20);
}

// @gow2 00010698
void inst_list_reset2(u8* o) {
    if (!o) return;
    if (addr_of(o) == u32(g_005701b0)) g_005701b0 = u32(w(o, 8));
    f(o, 0xc) = -1.0f;
    at<be<u16>>(o, 2) = 0;
    at<be<u16>>(o, 4) = 1;
    w(o, 8) = 0u;
}

// @gow2 00010eb0
u8* inst_list_build2(const u8* src, s32 n) {
    u8* out = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), u32(n * 16 + 0x14) & ~3u, 8));
    if (!out) return nullptr;
    at<be<u16>>(out, 0) = 0;
    for (s32 i = 0; i < n; ++i) {
        const u8* e = src + i * 16;
        engine::Instance* in = engine::instance_from_hash2(w(const_cast<u8*>(e), 0));
        if (!in) continue;
        u8* o = child_obj(reinterpret_cast<u8*>(in), 17);
        auto entry = [&]() { return out + 0x10 + s32(s16(u16(at<be<u16>>(out, 0)))) * 16; };
        w(entry(), 4) = u32(w(o, 0x20));
        at<be<u16>>(entry(), 0x10) = e[0xc];
        at<be<u16>>(entry(), 0x12) = e[0xd];
        f(entry(), 8) = f(const_cast<u8*>(e), 4);
        f(entry(), 0xc) = f(const_cast<u8*>(e), 8);
        at<be<u16>>(out, 0) = u16(at<be<u16>>(out, 0) + 1);
        engine::instance_def_release2(in);
    }
    inst_list_reset2(out);
    return out;
}

// @gow2 00011088
u8* creature_inst_list2(u8* c) {
    u8* t = vcall<u8*>(c, 33);
    u8* at22c = t + 0x22c;
    const s32 n = s32(u32(w(t, 0x22c)) & 0xfff);
    if (n <= 0) return nullptr;
    return inst_list_build2(rel12(at22c), n);
}

namespace {
const u8 k_remap_543678[] = {0x00, 0x4c, 0x0d, 0x4c, 0x12, 0x70, 0xff};
const u8 k_remap_543680[] = {0x00, 0x55, 0x01, 0x55, 0x0d, 0x55, 0xff};
const u8 k_remap_543688[] = {0x02, 0x16, 0x03, 0x16, 0x04, 0x19, 0x08, 0x1a, 0xff};
be<u32>* stance_table2() {
    alignas(16) static u8 t[0x414];
    static bool made = false;
    if (!made) {
        std::memcpy(t, &g_0056bf7c, sizeof t);
        for (u32 i = 0; i < 0x82; ++i) {
            be<u32>& l = *reinterpret_cast<be<u32>*>(t + i * 8 + 4);
            const u32 v = l;
            if (v == 0x543678u) l = addr_of(k_remap_543678);
            else if (v == 0x543680u) l = addr_of(k_remap_543680);
            else if (v == 0x543688u) l = addr_of(k_remap_543688);
        }
        made = true;
    }
    return reinterpret_cast<be<u32>*>(t);
}
}

// @gow2 0009ebe0
void creature_init2(u8* c, u8* tmpl, void* brain) {
    actor_parts_init2(c);
    for (u32 i = 0; i < 4; i++) f(c, 0x370 + 4 * i) = 0.0f;
    w(c, 0x3a8) = u32(w(c, 0x3a8)) & 0xfffe1200u;
    for (u32 i = 0; i < 4; i++) f(c, 0x380 + 4 * i) = 0.0f;
    for (u32 i = 0; i < 4; i++) f(c, 0x390 + 4 * i) = 0.0f;
    w(c, 0x3cc) = 0u;
    f(c, 0x34c) = 0.0f;
    f(c, 0x350) = 0.0f;
    c[0x3e8] = 0xff;
    creature_set_template2(c, tmpl);
    u8* blk = p8(w(c, 0x3ac));
    w(c, 0x36c) = u32(w(blk, 0x6c));
    if (u32(w(blk, 0x6c)) & 4) {
        w(c, 0x16c) = u32(w(c, 0x16c)) | 0x800;
        w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 0x40;
    }
    w(c, 0x3c8) = addr_of(brain);
    if (brain) vcall(brain, 2, c, u32(w(c, 0x36c)) & 0x400000u);
    u8* block = rel(p8(w(c, 0x3ac)));
    const u32 group = w(p8(w(c, 8)), 0x1c);
    u8* ac = static_cast<u8*>(anim_ctl_alloc2(world_current_level()));
    anim_ctl_construct2(ac, c, 0x82, group & 0xfff, stance_table2(), block);
    w(c, 0x3b0) = addr_of(ac);
    w(c, 0x3a8) = u32(w(c, 0x3a8)) & 0xfffe1200u;
    w(c, 0x3c4) = 0u;
    creature_set_aura2(c, c[0x3e8] & 1);
    w(c, 0x3d8) = 0u;
    at<be<s16>>(c, 0x3d0) = -1;
    at<be<s16>>(c, 0x3d2) = -1;
    w(c, 0x3d4) = 0u;
    u8* hv = static_cast<u8*>(hit_volumes_alloc2(world_current_level()));
    hit_volumes_construct2(hv, c);
    w(c, 0x1c0) = addr_of(hv);
    for (u32 off : {0x3b4u, 0x3b8u, 0x3bcu, 0x3c0u}) w(c, off) = 0u;
    std::memcpy(c + 0x10, p8(w(c, 4)) + 0x20, 0x40);
    creature_movement_init2(c);
    w(c, 0x310) = 0u;
    vcall(c, 3, 1u);
    u8* gl = static_cast<u8*>(group_link_alloc2(world_current_level()));
    group_link_construct2(gl, c);
    w(c, 0x1c4) = addr_of(gl);
    u8* in = p8(w(c, 4));
    w(in, 0xec) = u32(w(in, 0xec)) | 0x80000;
    const u32 found = addr_of(creature_inst_list2(c));
    w(c, 0x344) = 0u;
    w(c, 0x3c0) = found;
    f(c, 0x340) = 1.0f;
    u8* mo = child_obj(p8(w(c, 4)), 15);
    model_obj_material_bind2(mo, (u32(w(c, 0x16c)) & 0x200000u) ? 1u : 3u, 1);
    model_obj_material_drop2(mo);
}

// @gow2 0009f120 @gow2 0009f1cc
void creature_construct2(u8* c, engine::Obj* owner, u8* tmpl, void* brain, u32 player) {
    phys_actor_construct2(c, owner, tmpl);
    w(c, 0) = addr_of(k_creature_vt2);
    w(c, 0x36c) = 0u;
    w(c, 0x3a8) = 0u;
    w(c, 0x3a0) = 0u;
    w(c, 0x3a4) = 0u;
    if (player) w(c, 0x16c) = u32(w(c, 0x16c)) | 0x200000u;
    creature_init2(c, tmpl, brain);
}

// @gow2 00099ac8
void creature_settle2(u8* c) {
    w(c, 0x368) = u32(w(c, 0x368)) & ~0x208u;
    f(c, 0x340) = 1.0f;
    w(c, 0x364) = u32(w(c, 0x364)) & 0xffffdd87u;
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x1000000u;
    w(c, 0x368) = u32(w(c, 0x368)) & ~1u;
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~1u;
    w(c, 0x368) = u32(w(c, 0x368)) & 0xffeffffbu;
    u32 keep = 8;
    if (const u32 ctl = w(p8(w(c, 0x1c0)), 0xb0)) keep = p8(w(p8(ctl), 0x6c))[5] & 8u;
    f(c, 0x15c) = f(p8(w(c, 0x3ac)), 0x1d4);
    const bool moving = f32(f(c, 0x2d8)) > 0.0f;
    const u32 flags = w(c, 0x168);
    u16 mode = (flags & 0x104c) ? 0x6d : 0x6c;
    if (moving) mode = 0x6b;
    w(c, 0x168) = (flags & 0xffff0000u) | 0x800u;
    if (keep == 0) w(c, 0x15c) = 0u;
    u8* mover = p8(w(c, 0x3b0));
    at<be<u16>>(mover, 0xd2) = mode;
    w(mover, 0xd8) = 0u;
}

// @gow2 0009c27c
void creature_set_state_byte2(u8* c, u32 v) {
    c[0x3e8] = u8(v);
    creature_set_aura2(c, v & 1);
    actor_show_marker2(c, c[0x3e8] & 2, s32((v >> 4) & 0xf));
    if (c[0x3e8] & 4) {
        creature_settle2(c);
        c[0x3e8] = u8(c[0x3e8] & 0xf8);
    }
}

// @gow2 0009ba40
void creature_release_extra2(u8* c) {
    const u32 h = w(c, 0x3cc);
    u8* e = static_cast<u8*>(g_00577518.get()) + 8 + (h & 0x1ff) * 0xc;
    if (u32(w(e, 0)) == h) {
        if (const u32 in = w(e, 4)) engine::instance_def_release2(ptr<engine::Instance>(in));
    }
    w(c, 0x3cc) = 0u;
}

// @gow2 003a2250
s32 creature_may_choose2(u8* c) {
    const u32 fl = w(c, 0x16c);
    if (!(fl & 0x84) && !(u32(w(c, 0x364)) & 0x4000)) return 1;
    if (engine::vcall<u32>(c, 28)) return 1;
    return (u32(w(c, 0x168)) >> 15) & 1;
}

static u8* state_rel2(const u8* p, u32 off) {
    const u32 at_ = addr_of(p) + off;
    const u32 v = w(p8(at_), 0);
    return v ? p8(at_ + v) : nullptr;
}

// @gow2 0009a830
u8* creature_state_record2(u8* c, const u8* list, s32 state) {
    const u32 s = u32(state);
    if (s > 0x81) return nullptr;
    if (s >= 0x56 && s <= 0x5c) {
        const u32 k = s - 0x56;
        if (u8* o = p8(w(c, 0x184))) {
            if (u32(w(p8(w(o, 4)), 0xec)) & 0x1000u) {
                if (u8* t = engine::vcall<u8*>(o, 33)) {
                    if (u8* l = state_rel2(t, 0x74)) return state_rel2(l, k * 4);
                }
            }
        }
        return state_rel2(list, 0x160 + k * 4);
    }
    if (s >= 0x5f && s <= 0x63) return p8(w(p8(w(c, 0x3b8)), 0x24 + (s - 0x5f) * 4));
    u32 slot = s <= 0x5e ? s : s - 5;
    if (s == 0x6b) slot = 0x67;
    else if (s == 0x6c) slot = 0x66;
    return state_rel2(list, 8 + slot * 4);
}

// @gow2 0009bd8c @gow2 0007bf34
u8* creature_state_entry2(u8* c, const u8* buf, s32 state) {
    const u32 field = u32(w(c, 8)) + 0x1c;
    const s32 v = s32(u32(w(p8(field), 0)));
    const u32 list = v ? u32(v >> 12) + field : 0u;
    s8 count = s8(buf[4] + 1);
    for (s8 i = s8(count - 1); count != 0; --i, --count) {
        const u32 at_ = list + u32(s32(s8(buf[s32(i)]))) * 4;
        const u32 r = w(p8(at_), 0);
        if (u8* got = engine::vcall<u8*>(c, 34, p8(r ? r + at_ : 0u), state)) return got;
    }
    return nullptr;
}

namespace {
engine::Mat4 aim_joint_world(engine::Model* m, s32 j) {
    if (u64(m->stamp) == u64(engine::g_xform_stamp)) return m->world_joints.get()[j];
    engine::Mat4 out;
    engine::model_joint_world(&out, m, j);
    return out;
}
}

// @gow2 0006424c
engine::Vec4* phys_actor_aim_point2(engine::Vec4* out, u8* a, u32 head) {
    auto* inst = ptr<engine::Instance>(u32(*reinterpret_cast<be<u32>*>(a + 4)));
    const engine::Mat4* m = &inst->local;
    if (s16(inst->joint) != -1) {
        if (u64(inst->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(inst, engine::g_xform_stamp);
        m = &inst->world;
    }
    out->x = m->m[12];
    out->y = m->m[13];
    out->z = m->m[14];
    out->w = m->m[15];
    if (head) out->y = std::fmaf(engine::vcall<f32>(a, 24), 8.0f, f32(out->y));
    return out;
}

// @gow2 0009c30c
engine::Vec4* creature_aim_point2(engine::Vec4* out, u8* c, u32 head) {
    const s16 j = s16(*reinterpret_cast<be<u16>*>(c + 0x3dc));
    if (j == -1) {
        engine::Vec4 t;
        phys_actor_aim_point2(&t, c, head);
        *out = t;
        return out;
    }
    auto* model = ptr<engine::Model>(u32(*reinterpret_cast<be<u32>*>(ptr<u8>(u32(*reinterpret_cast<be<u32>*>(c + 4))) + 0xfc)));
    const engine::Mat4 M = aim_joint_world(model, j);
    out->x = M.m[12];
    out->y = M.m[13];
    out->z = M.m[14];
    out->w = 1.0f;
    return out;
}

// @gow2 0009f278
u8* creature_spawn_object2(u8* a) {
    u8* tbl = static_cast<u8*>(g_00577518.get());
    {
        const u32 h = w(a, 0x3cc);
        u8* e = tbl + 8 + (h & 0x1ff) * 12;
        if (u32(w(e, 0)) == h && w(e, 4)) return p8(w(e, 4));
    }
    u8* base = p8(w(a, 0x3ac)) + 0x58;
    const char* name = reinterpret_cast<const char*>(rel(base));
    if (!name || !name[0]) return nullptr;
    engine::Instance* made = nullptr;
    if (u32(w(a, 0x16c)) & 0x200000u) {
        const u32 h = w(a, 0x17c);
        u8* e = tbl + 8 + (h & 0x1ff) * 12;
        if (u32(w(e, 0)) != h) return nullptr;
        auto* src = ptr<engine::ObjHdr>(u32(w(e, 4)));
        if (!src) return nullptr;
        engine::ObjClass* c1 = engine::obj_class_by_index(1);
        u8* il = static_cast<u8*>(c1->vt->slot_50(c1, src));
        const u32 def = engine::level_find(p8(w(il, 0x88)), name);
        u8* il2 = static_cast<u8*>(c1->vt->slot_50(c1, src));
        u8* lvl = p8(w(il2, 0x88));
        engine::ObjClass* lc = engine::obj_class_by_index(*reinterpret_cast<be<u16>*>(lvl + 6));
        lc->vt->slot_40(lc, reinterpret_cast<engine::ObjHdr*>(lvl + 4));
        made = engine::instance_from_def2(ptr<const engine::ObjDef>(def));
        engine::ObjClass* world = engine::obj_class_by_index(22);
        world->vt->slot_44(world);
    } else {
        if (u32(g_00576834) && engine::instance_cache_free_named2(name) == 0)
            engine::instance_cache_prefill_named2(name, 1);
        made = engine::instance_from_name2(name);
    }
    u8* o = reinterpret_cast<u8*>(made);
    if (!o) return nullptr;
    u8* in = p8(w(a, 4));
    be<u32> msg[5] = {};
    *reinterpret_cast<be<u16>*>(msg) = 0x415u;
    if (const u32 head = w(in, 0xf4)) {
        const u32 first = w(p8(head), 0);
        if (first != head) msg[1] = w(p8(first), 8);
    }
    engine::message_post2(engine::obj_class_by_index(19), o, msg);
    u8* src = in + 0x20;
    if (s16(u16(at<be<u16>>(in, 0x60))) != -1) {
        if (u64(at<be<u64>>(in, 0x68)) != u64(engine::g_xform_stamp))
            engine::node_update_world(reinterpret_cast<engine::WorldNode*>(in), engine::g_xform_stamp);
        src = in + 0x70;
    }
    for (u32 i = 0; i < 16; ++i) w(o, 0x20 + i * 4) = u32(w(src, i * 4));
    const u64 st = u64(engine::g_xform_stamp) + 1;
    engine::g_xform_stamp = st;
    at<be<u64>>(o, 0x68) = s16(u16(at<be<u16>>(o, 0x60))) == -1 ? st : 0;
    auto first_handle = [](u8* x) -> u32 {
        const u32 head = w(x, 0xf4);
        if (!head) return 0;
        const u32 first = w(p8(head), 0);
        return first == head ? 0u : u32(w(p8(first), 8));
    };
    const u32 h = first_handle(o);
    w(a, 0x3cc) = h;
    if (!(h & 0xe0000000u)) {
        u8* e = tbl + 8 + (h & 0x1ff) * 12;
        if (u32(w(e, 0)) == h) {
            if (u8* obj = p8(w(e, 8))) engine::vcall<void>(obj, 3, 0u);
        }
    }
    actor_sleep_tree2(a);
    actor_tree_deactivate_10_2(a);
    actor_tree_deactivate_20_2(a);
    w(a, 0x3cc) = first_handle(o);
    const f32 v = f(a, 0x30c);
    f(a, 0x308) = v > 0.0f ? 0.0f : v;
    return o;
}

}
