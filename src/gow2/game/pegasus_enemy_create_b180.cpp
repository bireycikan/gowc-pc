#include "gowc/types.h"
#include "gow1/core/behavior_types.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
namespace gowc::game { extern void (*const k_ai_actor_vt_c19[])(); extern void (*const k_ai_actor38_vt_c19[])(); }   // 0x511bf8

extern "C" {
}

namespace gowc::foe {
void enemy1_child_exit(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);       // 0x3af820
void enemy1_data_child_exit(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);  // 0x3af990
}

namespace gowc::engine {
void enemy_ai_base_construct2(u8* a);   // 0x463a4
HfsmState* enemy1_used_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);   // 0x3aff00
}

namespace gowc::game {
void ai_path_init_c16(u8* o, const char* name);   // 0x3a1d18
using engine::Hfsm;
using engine::HfsmMsg;
using engine::HfsmState;
using engine::HfsmStateVt;

void phys_actor_base_init2(u8* a);      // 0x677d0
void* pool_f9fec_b173(const u8* level);   // 0xf9fec
void slot_nop_c6(void*);                  // 0x3af81c
extern const engine::BehaviourVt k_pegasus_enemy_vt_b179;   // 0x512768

HfsmState* pegenemy_root_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);    // 0x3afa34
HfsmState* pegenemy_top_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);     // 0x3b0494
HfsmState* pegenemy_think_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);   // 0x3aff94
HfsmState* pegenemy_path_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);    // 0x3b0ed0
HfsmState* pegenemy_order_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);   // 0x3b025c
HfsmState* pegenemy_hold_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);    // 0x3b0cd8
HfsmState* pegenemy_ready_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);   // 0x3b09cc
HfsmState* pegenemy_dying_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);   // 0x3b1664
HfsmState* pegenemy_fall_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg);    // 0x3b1258
void pegenemy_5e4_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);    // 0x3afd40
void pegenemy_path_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);   // 0x3afc64
void pegenemy_drop_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);   // 0x3afe5c
void pegenemy_nop_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);    // 0x3afdb8

namespace {
be<u32>& w(u8* base, u32 off) { return *reinterpret_cast<be<u32>*>(base + off); }
be<f32>& f(u8* base, u32 off) { return *reinterpret_cast<be<f32>*>(base + off); }
be<u16>& h16(u8* base, u32 off) { return *reinterpret_cast<be<u16>*>(base + off); }

const u8* current_level() {
    engine::ObjClass* c = engine::obj_class_by_index(0x16);
    return ptr<u8>(c->vt->slot_48(c));
}

void exit_none(HfsmState* s, HfsmState*, Hfsm*, HfsmMsg*) { slot_nop_c6(s); }   // 0x3af81c

void quat_identity(u8* o, u32 off) {
    f(o, off) = 0.0f;
    f(o, off + 0xc) = 1.0f;
    f(o, off + 4) = 0.0f;
    f(o, off + 8) = 0.0f;
}
}

// @gow2 00082ad8 @gow2 00082c58
void ai_actor_construct_b180(u8* o, const char* path) {
    engine::enemy_ai_base_construct2(o);
    phys_actor_base_init2(o + 0x38);
    w(o, 0x38) = addr_of(k_ai_actor38_vt_c19);   // 0x511c60
    w(o, 0) = addr_of(k_ai_actor_vt_c19);        // 0x511bf8
    ai_path_init_c16(o + 0x30c, path);
    f(o, 0x568) = 0.0f;
    f(o, 0x56c) = 0.0f;
    f(o, 0x574) = 0.0f;
    f(o, 0x570) = 0.0f;
    f(o, 0x578) = 0.0f;
    f(o, 0x584) = 0.0f;
    f(o, 0x57c) = 0.0f;
    f(o, 0x580) = 0.0f;
    f(o, 0x594) = 0.0f;
    w(o, 0x588) = 0u;
    w(o, 0x58c) = 0u;
    w(o, 0x590) = 0u;
    for (u32 off = 0x5b8; off >= 0x598; off -= 4) f(o, off) = 0.0f;
    w(o, 0x5d4) = 0u;
    f(o, 0x5d0) = 0.0f;
    f(o, 0x5cc) = 0.0f;
    f(o, 0x5bc) = 0.0f;
    f(o, 0x5c0) = 0.0f;
    f(o, 0x5c4) = 0.0f;
    f(o, 0x5c8) = 0.0f;
    quat_identity(o, 0x2f8);
    quat_identity(o, 0x2e8);
    quat_identity(o, 0x2d8);
    quat_identity(o, 0x2c8);
    w(o, 0x5f0) = 0u;
    f(o, 0x5e8) = 0.0f;
    h16(o, 0x5ec) = 0xffffu;
    f(o, 0x308) = 0.0f;
    w(o, 0x5d8) = 0u;
    w(o, 0x1f8) = 0u;
    w(o, 0x5dc) = 0u;
    h16(o, 0x5ee) = 0u;
    w(o, 0x5e4) = 0u;
    w(o, 0x5e0) = 0u;
}

// @gow2 005127a0
const HfsmStateVt k_pegenemy_root_vt_b180 = {pegenemy_root_handle_c13, exit_none};
// @gow2 005127b0
const HfsmStateVt k_pegenemy_top_vt_b180 = {pegenemy_top_handle_c13, foe::enemy1_child_exit};
// @gow2 005127c0
const HfsmStateVt k_pegenemy_think_vt_b180 = {pegenemy_think_handle_c13, pegenemy_5e4_exit_c13};
// @gow2 005127d0
const HfsmStateVt k_pegenemy_path_vt_b180 = {pegenemy_path_handle_c13, pegenemy_path_exit_c13};
// @gow2 005127e0
const HfsmStateVt k_pegenemy_order_vt_b180 = {pegenemy_order_handle_c13, pegenemy_drop_exit_c13};
// @gow2 005127f0
const HfsmStateVt k_pegenemy_hold_vt_b180 = {pegenemy_hold_handle_c13, pegenemy_nop_exit_c13};
// @gow2 00512800
const HfsmStateVt k_pegenemy_ready_vt_b180 = {pegenemy_ready_handle_c13, foe::enemy1_child_exit};
// @gow2 00512810
const HfsmStateVt k_pegenemy_dying_vt_b180 = {pegenemy_dying_handle_c13, foe::enemy1_child_exit};
// @gow2 00512820
const HfsmStateVt k_pegenemy_fall_vt_b180 = {pegenemy_fall_handle_c13, foe::enemy1_child_exit};
// @gow2 00512830
const HfsmStateVt k_pegenemy_used_vt_b180 = {engine::enemy1_used_handle2, foe::enemy1_data_child_exit};

// @gow2 000fa03c
void* pegasus_enemy_create2(behavior::BehaviorType*) {
    u8* o = static_cast<u8*>(pool_f9fec_b173(current_level()));
    w(o, 0) = addr_of(&k_pegasus_enemy_vt_b179);
    ai_actor_construct_b180(o + 4, "Patrol");
    const u32 root = addr_of(o + 0x5f8);
    const u32 top = addr_of(o + 0x608);
    w(o, 0x5f8) = addr_of(&k_pegenemy_root_vt_b180);
    w(o, 0x60c) = root;
    w(o, 0x608) = addr_of(&k_pegenemy_top_vt_b180);
    w(o, 0x610) = addr_of(&k_pegenemy_think_vt_b180);
    w(o, 0x618) = top;
    w(o, 0x61c) = addr_of(&k_pegenemy_path_vt_b180);
    w(o, 0x620) = top;
    w(o, 0x624) = addr_of(&k_pegenemy_order_vt_b180);
    w(o, 0x628) = top;
    w(o, 0x62c) = addr_of(&k_pegenemy_hold_vt_b180);
    w(o, 0x630) = top;
    w(o, 0x638) = top;
    w(o, 0x634) = addr_of(&k_pegenemy_ready_vt_b180);
    w(o, 0x63c) = addr_of(&k_pegenemy_dying_vt_b180);
    w(o, 0x640) = root;
    w(o, 0x644) = addr_of(&k_pegenemy_fall_vt_b180);
    w(o, 0x648) = root;
    w(o, 0x654) = root;
    w(o, 0x64c) = addr_of(&k_pegenemy_used_vt_b180);
    return o;
}

}
