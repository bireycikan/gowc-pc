#include "gowc/game.h"
#include "gow1/game/hfsm.h"
#include "gow1/game/listener.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

struct PushPullData;

// @gow1 000e052c @gow1 000dfd3c @gow2 000fb364 @gow1 000e0014 @gow1 000e0804 @gow1 000df370 @gow1 000df194 @gow2 000fa948 @gow1 000dee80 @gow2 000f76c0 @gow2 000f79d8 @gow2 000f7eb4 @gow2 000f8248 @gow2 000f901c @gow2 000f94e8 @gow2 000f99b4 @gow2 000f9ea8
PushPullData* push_pull_data(Hfsm* h) {
    auto* def = reinterpret_cast<const HfsmDef*>(h->obj.def.get());
    return reinterpret_cast<PushPullData*>(def->data.get());
}

// @gow1 0034eddc @gow2 0039c5ec
void listener_base_destruct(void* self) { *static_cast<bep<const ListenerFn>*>(self) = k_listener_base_vt; }
// @gow1 0034edac @gow2 0039c5bc
void listener_base_delete(void* self) {
    *static_cast<bep<const ListenerFn>*>(self) = k_listener_base_vt;
    mem::free_checked(self);
}
// @gow1 0034ecf4 @gow2 0039c574
f32 listener_slot_2(void*) { return 1.0f; }
// @gow1 0034ecfc
s32 listener_slot_3(void*) { return 0; }
// @gow1 0034ed04 @gow2 0039c568 @gow2 0039c57c @gow2 0039c584 @gow2 0039c58c
s32 listener_slot_4(void*) { return 0; }
// @gow1 0034ed0c
s32 listener_slot_5(void*) { return -1; }
// @gow1 0034ed14
ListenerParams* listener_slot_6(ListenerParams* out, void*) {
    out->_04 = 0.5f;
    out->_08 = 0;
    out->_0c = 1.0f;
    out->_00 = 0;
    return out;
}

#define LF(f) reinterpret_cast<ListenerFn>(f)
#if GOWC_GAME == 1
const ListenerFn k_listener_base_vt[7] = {LF(listener_base_destruct), LF(listener_base_delete), LF(listener_slot_2),
                                          LF(listener_slot_3), LF(listener_slot_4), LF(listener_slot_5),
                                          LF(listener_slot_6)};   // @gow1 004d13f0
#else
const ListenerFn k_listener_base_vt[7] = {LF(listener_base_destruct), LF(listener_base_delete), LF(listener_slot_2),
                                          LF(listener_slot_4), LF(listener_slot_4), nullptr, nullptr};   // @gow2 005113c8
#endif
#undef LF

}
