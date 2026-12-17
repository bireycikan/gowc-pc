#include "gowc/types.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
#include "engine/mem/heap.h"

using namespace gowc;
using engine::Behaviour;
using engine::BehaviourVt;

namespace gowc::engine {
extern const BehaviourVt k_behaviour_base_vt2;   // 0x5122c8
}
namespace gowc::game {
void hermes_beam_frame_c10(u32 state, engine::C4Obj* o);   // 0x113360
void camera_shake_frame2(u32 state, engine::C4Obj* o);   // 0x100b24
struct MirrorState;
void mirror_update(MirrorState* m);   // 0x236c44
}

extern "C" {

// @gow2 003a73e8 @gow2 003a73f4 @gow2 003a75dc @gow2 003ad7cc @gow2 003b41f4 @gow2 004122ac
void behaviour_base_destruct2(Behaviour* b) { b->vt = &engine::k_behaviour_base_vt2; }

// @gow2 003a7588
void behaviour_base_destroy2(Behaviour* b) {
    b->vt = &engine::k_behaviour_base_vt2;
    mem::free(b);
}

}

namespace gowc::engine {
void behaviour_destroy(Behaviour* b) { behaviour_base_destroy2(b); }
HfsmState* hfsm_state_handle_none(HfsmState*, Hfsm*, HfsmMsg*) { return nullptr; }
}

extern "C" {

// @gow2 003a1058
u32 phys_actor_sub_290_2(const u8* a) { return *reinterpret_cast<const be<u32>*>(a + 0x290); }

// @gow2 003a10b0
u32 phys_actor_sub_290_b2_2(const u8* a) {
    const u32 s = *reinterpret_cast<const be<u32>*>(a + 0x290);
    return reinterpret_cast<const u8*>(uintptr_t(s))[2];
}

// @gow2 003a1098 @gow2 003a1170
float phys_actor_f_zero2(const u8*) { return 0.0f; }
// @gow2 003a10a0 @gow2 003a1178
float phys_actor_f_two2(const u8*) { return 2.0f; }
// @gow2 003a10a8 @gow2 003a1180
float phys_actor_f_half2(const u8*) { return 0.5f; }

// @gow2 003a1188
void phys_actor_set_time_none2(u8*, float) {}

// @gow2 003a6b08
void effects_slot7_clear2(u8* e) { *reinterpret_cast<be<u32>*>(e + 0x14) = 0; }

// @gow2 003b45ec @gow2 003b4598
void scr_camera_shake_run2(engine::C4Obj* o) {
    game::camera_shake_frame2(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o) + 0x50), o);
}
// @gow2 003b4594
void scr_camera_sway_run2(engine::C4Obj*) {}
// @gow2 003b5f3c @gow2 003b5f30
void scr_hermes_beam_run2(engine::C4Obj* o) {
    game::hermes_beam_frame_c10(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o) + 0x50), o);
}
// @gow2 00418d48 @gow2 00418d3c
void scr_mirror_run2(engine::C4Obj* o) {
    game::mirror_update(ptr<game::MirrorState>(u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o) + 0x50))));
}

// @gow2 002baae0
u32 level_slot_38_zero2(engine::ObjClass*) { return 0; }
// @gow2 004238f4
void* render_class_slot_50_zero2(engine::ObjClass*, engine::ObjHdr*) { return nullptr; }
}
