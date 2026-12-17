#include "gowc/types.h"

namespace gowc::engine {

struct SoundRef;
bool sound_is_ref(const SoundRef* s);
bool sound_ref_resolve(SoundRef* s);

// @gow1 001b34ac @gow2 002a6a34
u32 sound_ref_bank(SoundRef* s) {
    if (sound_is_ref(s)) sound_ref_resolve(s);
    return u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(s) + 4)) & 0xf;
}

}
