#pragma once
#include "gow1/engine/object.h"

namespace gowc::engine {

struct SoundRef {
    be<u32> id;            // 0x00
    be<u32> handle;        // 0x04
    be<u32> hash;          // 0x08
    bep<SoundRef> target;  // 0x0c
};

bool sound_handle_alive(const be<u32>* handle);   // 0x1b2754
bool sound_is_ref(const SoundRef* s);              // 0x1b2804
bool sound_ref_resolve(SoundRef* s);               // 0x1b328c

}
