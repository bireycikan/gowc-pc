#include "gowc/types.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow1/game/c4_handle.h"
#include "gow1/mem/heap.h"

namespace gowc::foe {

using engine::C4Obj;

bep<void> g_ares_sky_state;   // @gow1 00560a38

// @gow1 000d79ec @gow1 000d79e0 @gow2 000b3e2c @gow2 000e14f8 @gow2 000e1504
void ares_sky_set(void* st) { g_ares_sky_state = st; }

namespace {
// @gow1 000d79f8 @gow2 000e1510 @gow2 000fbea0 @gow2 000fedd0 @gow2 000fedd4 @gow1 003605b4
void scr_ares_sky_run(C4Obj*) {}

void scr_ares_sky_release(C4Obj* o) {
    mem::free_checked(o->type_state.get());
    o->type_state = nullptr;
}
}

// @gow1 003605f4
void scr_ares_sky_first_run(C4Obj* o) {
    if (!o->type_state) {
        void* st = mem::alloc(1);
        ares_sky_set(st);
        o->type_state = st;
    }
    o->release = scr_ares_sky_release;
    if (!(u16(o->state) & 4)) return;
    engine::Instance* owner = o->owner.get();
    if (owner && (u16(owner->state) & 1)) return;
    o->run = scr_ares_sky_run;
}

// @gow1 000d79fc
void ares_sky_spawn() { game::c4_handle_spawn(0xffff, reinterpret_cast<void*>(scr_ares_sky_first_run)); }

}
