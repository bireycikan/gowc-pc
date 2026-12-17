#include "gow1/engine/object.h"
#include "gow1/game/actor.h"
#include "gow1/game/camera_target.h"
#include "gow1/game/listener.h"
#include "gow1/game/player.h"
#include "gow1/mem/heap.h"
#include "gow1/rope/creature.h"

extern "C" {
extern gowc::be<gowc::u32> g_player_obj;
}

namespace gowc::magic {
void rock_statue_break();   // 0xfc1ec
}

namespace gowc::game {

extern const void* const g_watched_xform_vt;
extern const void* const g_player_ctl_vt;

namespace {

template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

void drop_child(engine::Instance* owner, bep<engine::Obj>& slot) {
    engine::Obj* o = slot.get();
    engine::instance_remove_child(owner, o);
    auto* h = reinterpret_cast<engine::ObjHdr*>(o);
    engine::ObjClass* c = engine::obj_class_of(h);
    c->vt->deactivate(c, h);
    h = reinterpret_cast<engine::ObjHdr*>(slot.get());
    c = engine::obj_class_of(h);
    c->vt->destroy(c, h);
    slot = nullptr;
}

}

// @gow1 00072df0
void player_ctl_release_defs(PlayerCtl* p) {
    at<be<u32>>(p, 0x48) = 0;
    at<be<u32>>(p, 0x44) = 0;
    for (u32 off = 0; off <= 0x1c; off += 4) {
        if (u32 d = at<be<u32>>(p, 0x24 + off)) engine::instance_def_release(ptr<void>(d));
    }
}

// @gow1 000721fc
void player_cam_targets_drop(PlayerCtl*) {
    g_player_cam_target = nullptr;
    cam_targets_clear();
}

// @gow1 00078eb0 @gow1 000790e0 @gow1-inline 0007911c
void player_ctl_destruct(PlayerCtl* p) {
    p->vt = g_player_ctl_vt;
    magic::rock_statue_break();
    player_rage_set(p, 0);
    player_ctl_release_defs(p);
    engine::instance_def_release(p->target.get());
    player_cam_targets_drop(p);
    auto& held = *reinterpret_cast<bep<engine::Obj>*>(player_block_at(0x6f4));
    drop_child(p->creature->instance.get(), held);
    rope::Creature* c = p->creature.get();
    drop_child(c->instance.get(), c->body2);
    if (void* js = p->joints.get()) engine::vcall<void>(js, 1);
    if (rope::Creature* cr = p->creature.get()) engine::vcall<void>(cr, 1);
    g_player_obj = 0;
    *reinterpret_cast<bep<const void>*>(&p->xform) = g_watched_xform_vt;
    watched_xform_unregister(&p->xform);
    p->vt = engine::k_listener_base_vt;
}

// @gow1 00078c6c
void player_ctl_destroy(PlayerCtl* p) {
    player_ctl_destruct(p);
    mem::free(p);
}

}
