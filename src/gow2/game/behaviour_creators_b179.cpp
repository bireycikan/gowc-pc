#include "gowc/types.h"
#include <cstdio>
#include <cstdlib>
#include "gow1/core/behavior_types.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"

extern "C" {
void behaviour_base_destruct2(gowc::engine::Behaviour* b);   // 0x3a73f4
}

namespace gowc::engine {
void balance_tilt_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);   // 0x3a75e8
HfsmState* hero_break_follow_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);        // 0x3ad8b8
HfsmState* hero_break_broken_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);        // 0x3ad7d8
}
namespace gowc::foe {
void enemy1_exit_none(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);   // 0x3add70
void enemy1_child_exit(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);  // 0x3add7c
}

namespace gowc::game {
extern const engine::BehaviourVt k_beam_totter_vt_c14;        // 0x512320
extern const engine::BehaviourVt k_pegasus_behaviour_vt_c14;  // 0x512700
void* pool_f7b1c_b173(const u8* level);   // 0xf7b1c
void* pool_f9af8_b173(const u8* level);   // 0xf9af8
void* pool_f7810_b173(const u8* level);   // 0xf7810
void* pool_f8e50_b173(const u8* level);   // 0xf8e50
void behaviour_dtor_f77ac_c6(u8* b);      // 0x3a75b8
void behaviour_dtor_f8dec_c6(u8* b);      // 0x3ad8a8
u32 behaviour_enter_c_b173(u8* b, void*, void*);   // 0xf76dc
void pegasus_screen_construct_c15(u8* so);   // 0x129180
engine::HfsmState* beam_tilt_handle_c15(engine::HfsmState* self, engine::Hfsm* h, engine::HfsmMsg* msg);   // 0x3a7f24
engine::HfsmState* arrow_state_handle_c15(engine::HfsmState* self, engine::Hfsm* h, engine::HfsmMsg* msg);   // 0x3a7400
void slot_nop_c6(void*);                  // 0x3a75d0
engine::HfsmState* peg_root_handle_c13(engine::HfsmState*, engine::Hfsm* h, engine::HfsmMsg* msg);          // 0x3aee64
engine::HfsmState* peg_mount_handle_c13(engine::HfsmState* self, engine::Hfsm* h, engine::HfsmMsg* msg);    // 0x3af0e8
engine::HfsmState* peg_flight_handle_c13(engine::HfsmState* self, engine::Hfsm* h, engine::HfsmMsg* msg);   // 0x3af458
void peg_state_rebind_exit_c13(engine::HfsmState* self, engine::HfsmState* next, engine::Hfsm* h, engine::HfsmMsg* msg);   // 0x3aedb4
void peg_state_release_exit_c13(engine::HfsmState* self, engine::HfsmState* next, engine::Hfsm* h, engine::HfsmMsg* msg);  // 0x3af028

namespace {
using engine::Hfsm;
using engine::HfsmMsg;
using engine::HfsmState;
using engine::HfsmStateVt;

be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }

const u8* current_level() {
    engine::ObjClass* c = engine::obj_class_by_index(0x16);
    return ptr<u8>(c->vt->slot_48(c));
}

HfsmState* handle_none(HfsmState*, Hfsm*, HfsmMsg*) { return nullptr; }                // 0x3a75d4
void exit_none(HfsmState* s, HfsmState*, Hfsm*, HfsmMsg*) { slot_nop_c6(s); }
HfsmState* beam_tilt_handle(HfsmState* s, Hfsm* h, HfsmMsg* m) { return beam_tilt_handle_c15(s, h, m); }
HfsmState* arrow_state_handle(HfsmState* s, Hfsm* h, HfsmMsg* m) { return arrow_state_handle_c15(s, h, m); }
void arrow_emitter_destroy(engine::Behaviour* b) { behaviour_dtor_f77ac_c6(reinterpret_cast<u8*>(b)); }
void hero_break_destroy(engine::Behaviour* b) { behaviour_dtor_f8dec_c6(reinterpret_cast<u8*>(b)); }
HfsmState* enter_c(engine::Behaviour* b, Hfsm* h, HfsmMsg* m) {
    return ptr<HfsmState>(behaviour_enter_c_b173(reinterpret_cast<u8*>(b), h, m));
}
}

// @gow2 00512358
const HfsmStateVt k_beam_root_vt_b179 = {handle_none, exit_none};
// @gow2 00512368
const HfsmStateVt k_beam_tilt_vt_b179 = {beam_tilt_handle, engine::balance_tilt_exit2};
// @gow2 00512738
const HfsmStateVt k_peg_root_vt_b179 = {peg_root_handle_c13, exit_none};
// @gow2 00512748
const HfsmStateVt k_peg_mount_vt_b179 = {peg_mount_handle_c13, peg_state_rebind_exit_c13};
// @gow2 00512758
const HfsmStateVt k_peg_flight_vt_b179 = {peg_flight_handle_c13, peg_state_release_exit_c13};

// @gow2 00512290
const engine::BehaviourVt k_arrow_emitter_vt_b179 = {behaviour_base_destruct2, arrow_emitter_destroy, enter_c};
// @gow2 00512300
const HfsmStateVt k_arrow_root_vt_b179 = {handle_none, exit_none};
// @gow2 00512310
const HfsmStateVt k_arrow_state_vt_b179 = {arrow_state_handle, foe::enemy1_child_exit};
// @gow2 00512588
const engine::BehaviourVt k_hero_break_vt_b179 = {behaviour_base_destruct2, hero_break_destroy, enter_c};
// @gow2 005125c0
const HfsmStateVt k_hero_break_root_vt_b179 = {handle_none, foe::enemy1_exit_none};
// @gow2 005125d0
const HfsmStateVt k_hero_break_follow_vt_b179 = {engine::hero_break_follow_handle2, foe::enemy1_child_exit};
// @gow2 005125e0
const HfsmStateVt k_hero_break_broken_vt_b179 = {engine::hero_break_broken_handle2, foe::enemy1_child_exit};

// @gow2 000f7860
void* arrow_emitter_create2(behavior::BehaviorType*) {
    u8* o = static_cast<u8*>(pool_f7810_b173(current_level()));
    w(o, 8) = addr_of(&k_arrow_root_vt_b179);
    w(o, 0) = addr_of(&k_arrow_emitter_vt_b179);
    w(o, 0x10) = addr_of(o + 8);
    w(o, 0xc) = addr_of(&k_arrow_state_vt_b179);
    return o;
}

// @gow2 000f8ea0
void* hero_break_create2(behavior::BehaviorType*) {
    u8* o = static_cast<u8*>(pool_f8e50_b173(current_level()));
    w(o, 8) = addr_of(&k_hero_break_root_vt_b179);
    w(o, 0) = addr_of(&k_hero_break_vt_b179);
    w(o, 0xc) = addr_of(&k_hero_break_follow_vt_b179);
    w(o, 0x10) = addr_of(o + 8);
    w(o, 0x18) = addr_of(o + 8);
    w(o, 0x14) = addr_of(&k_hero_break_broken_vt_b179);
    return o;
}

// @gow2 000f7b6c
void* beam_totter_create2(behavior::BehaviorType*) {
    u8* o = static_cast<u8*>(pool_f7b1c_b173(current_level()));
    w(o, 8) = addr_of(&k_beam_root_vt_b179);
    w(o, 0) = addr_of(&k_beam_totter_vt_c14);
    w(o, 0x1c) = addr_of(o + 8);
    w(o, 0xc) = addr_of(&k_beam_tilt_vt_b179);
    return o;
}

// @gow2 000f9b48
void* pegasus_create2(behavior::BehaviorType*) {
    u8* o = static_cast<u8*>(pool_f9af8_b173(current_level()));
    if (std::getenv("GOWC_SPAWNLOG")) std::fprintf(stderr, "pegasus: create %p\n", static_cast<void*>(o));   // PC: test aid
    w(o, 0) = addr_of(&k_pegasus_behaviour_vt_c14);
    pegasus_screen_construct_c15(o + 4);
    w(o, 0x6d4) = addr_of(&k_peg_root_vt_b179);
    w(o, 0x6d8) = addr_of(&k_peg_mount_vt_b179);
    w(o, 0x6dc) = addr_of(o + 0x6d4);
    w(o, 0x6e4) = addr_of(o + 0x6d4);
    w(o, 0x6e0) = addr_of(&k_peg_flight_vt_b179);
    return o;
}

}
