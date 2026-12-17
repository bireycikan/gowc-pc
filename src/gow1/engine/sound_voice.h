#pragma once
#include "gow1/engine/object.h"

namespace gowc::engine {

struct SoundVoice {
    be<u32> id;            // 0x00
    be<u16> state;         // 0x04
    be<u16> slot;          // 0x06
    bep<ObjHdr> next;      // 0x08
    bep<ObjHdr> prev;      // 0x0c
    ObjLink link;          // 0x10
    u8 play_state;         // 0x18
    u8 busy;               // 0x19
    be<u16> vflags;        // 0x1a
    be<u32> handle;        // 0x1c
    be<u32> voice;         // 0x20
    u8 send[4];            // 0x24
    be<s16> vol_l;         // 0x28
    be<s16> vol_r;         // 0x2a
    be<s16> pan_l;         // 0x2c
    be<s16> pan_r;         // 0x2e
    be<s16> pitch;         // 0x30
    be<s16> fx;            // 0x32
    be<u32> dirty;         // 0x34
};
GOWC_SIZE(SoundVoice, 0x38);

bool sound_handle_alive(const be<u32>* handle);          // 0x1b2754
void sound_voice_take_handle(SoundVoice* v);             // 0x1b2828
void sound_voice_set_handle(SoundVoice* v, u32 handle);  // 0x1b28b4
void sound_voice_start(SoundVoice* v, const ObjDef* sound);   // 0x1b3424
void sound_voice_kill(SoundVoice* v);                    // 0x1b2c08

}
