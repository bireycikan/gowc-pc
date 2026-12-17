#pragma once
#include "gowc/types.h"

namespace gowc::engine {

using ListenerFn = void (*)();

struct ListenerParams {
    be<u32> _00;    // 0x00
    be<f32> _04;    // 0x04
    be<u32> _08;    // 0x08
    be<f32> _0c;    // 0x0c
};
GOWC_SIZE(ListenerParams, 0x10);

template <class T>
struct BehaviourListener {
    bep<const ListenerFn> vt;    // 0x00
    bep<T> target;               // 0x04
    bep<T> object;               // 0x08
};

void listener_base_destruct(void* self);                              // 0x34eddc
void listener_base_delete(void* self);                                // 0x34edac
f32 listener_slot_2(void* self);                                      // 0x34ecf4
s32 listener_slot_3(void* self);                                      // 0x34ecfc
s32 listener_slot_4(void* self);                                      // 0x34ed04
s32 listener_slot_5(void* self);                                      // 0x34ed0c
ListenerParams* listener_slot_6(ListenerParams* out, void* self);     // 0x34ed14
extern const ListenerFn k_listener_base_vt[7];                       // 0x4d13f0

}
