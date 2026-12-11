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

void listener_base_destruct(void* self);
void listener_base_delete(void* self);
f32 listener_slot_2(void* self);
s32 listener_slot_3(void* self);
s32 listener_slot_4(void* self);
s32 listener_slot_5(void* self);
ListenerParams* listener_slot_6(ListenerParams* out, void* self);
extern const ListenerFn k_listener_base_vt[7];

}
