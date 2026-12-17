#include "gow1/core/behavior_types.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
#include "gow1/mem/heap.h"
#include "gow1/orb/arrow.h"
#include "gow1/vfs/tweak_template.h"

extern "C" {
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053b614;
}

namespace gowc::engine {
HfsmState* hero_break_enter(Behaviour* b, Hfsm*, HfsmMsg*);                      // 0xdf384
HfsmState* hfsm_state_handle_none(HfsmState*, Hfsm*, HfsmMsg*);                   // 0x3669d4
void hfsm_child_state_exit(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);   // 0x3669dc
}

namespace gowc::foe {

using engine::Behaviour;
using engine::BehaviourVt;
using engine::Hfsm;
using engine::HfsmChildState;
using engine::HfsmMsg;
using engine::HfsmState;
using engine::HfsmStateVt;

struct Creator : Behaviour {
    be<u32> _04;              // 0x04
    HfsmState root;           // 0x08
    HfsmChildState fire;      // 0x0c
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Creator, root, 0x08);
GOWC_OFFSET(Creator, fire, 0x0c);
#pragma clang diagnostic pop
GOWC_SIZE(Creator, 0x14);

// @gow1 0036330c
void creator_destruct(Behaviour* b) { b->vt = &engine::g_behaviour_base_vt; }

// @gow1 00363364
void creator_destroy(Behaviour* b) {
    b->vt = &engine::g_behaviour_base_vt;
    mem::free(b);
}

// @gow1 003630a8
static void creator_root_exit(HfsmState*, HfsmState*, Hfsm*, HfsmMsg*) {}

// @gow1 00363168
HfsmState* creator_fire_handle(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) != 0x3fc) {
        HfsmState* parent = static_cast<HfsmChildState*>(self)->parent.get();
        return parent->vt->handle(parent, h, msg);
    }
    const auto* def = reinterpret_cast<const engine::HfsmDef*>(h->obj.def.get());
    const s32 entry = *reinterpret_cast<const be<s32>*>(def->data.get());
    if (entry < 0) return nullptr;
    auto* em = static_cast<orb::ArrowEmitterTemplate*>(vfs::template_instance(g_0053b614.get(), u16(entry), true));
    engine::ObjClass* cls = g_006cffd0[1].get();
    auto* lv = static_cast<u8*>(cls->vt->slot_50(cls, reinterpret_cast<engine::ObjHdr*>(h->obj.owner.get())));
    auto* level = reinterpret_cast<bep<engine::ObjClass>*>(lv + 0x88)->get();
    engine::Instance* from = h->obj.owner.get();
    const engine::Mat4* xf = &from->local;
    if (s16(from->joint) != -1) {
        if (u64(from->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(from, engine::g_xform_stamp);
        xf = &from->world;
    }
    const engine::Vec4 aim{f32(xf->m[8]), f32(xf->m[9]), f32(xf->m[10]), f32(xf->m[11])};
    orb::arrow_emitter_fire(em, level, from, nullptr, aim, engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f}, -1);
    return nullptr;
}

static const BehaviourVt k_creator_behaviour_vt = {creator_destruct, creator_destroy,
                                                   engine::hero_break_enter};                      // @gow1 004d2f10
static const HfsmStateVt k_creator_root_vt = {engine::hfsm_state_handle_none, creator_root_exit};   // @gow1 004d2f48
static const HfsmStateVt k_creator_fire_vt = {creator_fire_handle, engine::hfsm_child_state_exit};  // @gow1 004d2f58

// @gow1 000df46c
void* creator_create(behavior::BehaviorType*) {
    auto* c = static_cast<Creator*>(mem::heap_alloc(mem::heap_current(), sizeof(Creator), 0x10));
    c->root.vt = &k_creator_root_vt;
    c->vt = &k_creator_behaviour_vt;
    c->fire.parent = &c->root;
    c->fire.vt = &k_creator_fire_vt;
    return c;
}

// @gow1 00363138
void creator_type_destruct(behavior::BehaviorType* t) { behavior::destruct(t); }

}
