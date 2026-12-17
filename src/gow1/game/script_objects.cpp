#include "gowc/types.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

namespace gowc::rope {
void shadow_at_joint(void* state, u8* o);
void parts_reset_pose_hide(void*, u8* o);    // 0x80a00
void anim_random_clip(be<u32>* st, u8* o);   // 0x8065c
void anim_random_clip_reset(be<u32>* st, u8* o);   // 0x80980
}

namespace gowc::game {

using engine::C4Obj;

namespace {
bool c4_runs(C4Obj* o) {
    if (!(u16(o->state) & 4)) return false;
    engine::Instance* owner = o->owner.get();
    return !owner || !(u16(owner->state) & 1);
}
}

namespace {
// @gow1 00357e84
void scr_shadow_release(C4Obj* o) {
    if (o->type_state) mem::free_checked(o->type_state.get());
    o->type_state = nullptr;
}
// @gow1 00357ecc
void scr_shadow_run(C4Obj* o) { rope::shadow_at_joint(o->type_state.get(), reinterpret_cast<u8*>(o)); }
}

// @gow1 00357ed8
void scr_shadow_first_run(C4Obj* o) {
    if (!o->type_state) o->type_state = mem::alloc(1);
    o->release = scr_shadow_release;
    if (!c4_runs(o)) return;
    o->run = scr_shadow_run;
    if (s16(o->delay) < 0) return;
    rope::shadow_at_joint(o->type_state.get(), reinterpret_cast<u8*>(o));
}

namespace {
// @gow1 00358090 @gow1 00358054 @gow1 003605b8
void scr_state_free(C4Obj* o) {
    mem::free_checked(o->type_state.get());
    o->type_state = nullptr;
}
// @gow1 00357f9c
void scr_sky_run(C4Obj*) {}
}

// @gow1 00357fac
void scr_sky_first_run(C4Obj* o) {
    if (!o->type_state) {
        void* st = mem::alloc(1);
        rope::parts_reset_pose_hide(st, reinterpret_cast<u8*>(o));
        o->type_state = st;
    }
    o->release = scr_state_free;
    if (!c4_runs(o)) return;
    o->run = scr_sky_run;
}

namespace {
// @gow1 00357fa0
void scr_ares_sky_run(C4Obj* o) {
    rope::anim_random_clip(static_cast<be<u32>*>(o->type_state.get()), reinterpret_cast<u8*>(o));
}
}

// @gow1 003580cc
void scr_ares_sky_first_run(C4Obj* o) {
    if (!o->type_state) {
        auto* st = static_cast<be<u32>*>(mem::alloc(8));
        rope::anim_random_clip_reset(st, reinterpret_cast<u8*>(o));
        o->type_state = st;
    }
    o->release = scr_state_free;
    if (!c4_runs(o)) return;
    o->run = scr_ares_sky_run;
    if (s16(o->delay) < 0) return;
    scr_ares_sky_run(o);
}

}
