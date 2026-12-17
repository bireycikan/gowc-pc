#pragma once
#include "gowc/game.h"
#include "gowc/types.h"

namespace gowc::snd { struct DspEffect; struct FxAllocator; }

namespace gowc::sound {

struct SoundPlatform {
    bep<snd::DspEffect> reverb;    // 0x00
    bep<void> spurs;            // 0x04
    be<u32> fx_alloc;           // 0x08
    be<u32> fx_free;            // 0x0c
};
GOWC_SIZE(SoundPlatform, 0x10);
extern SoundPlatform g_platform;

struct SmpdShared {
    be<s32> arg;                // 0x00
    bep<u8> status_buf;         // 0x04
    be<u32> status_size;        // 0x08
    bep<u8> state_buf;          // 0x0c
    be<u32> state_size;         // 0x10
    be<u32> _14;
    be<u32> _18;
    be<u32> callback;           // 0x1c
    bep<u8> status_ptr;         // 0x20
    u8 _24[0x1c];
    alignas(16) u8 status[0x40];   // 0x40
    bep<u8> state_ptr;          // 0x80
    u8 _84[0x3c];
    alignas(16) u8 state[GOWC_PICK(0x560, 0x5c0)];   // 0xc0
};
GOWC_OFFSET(SmpdShared, status, 0x40);
GOWC_OFFSET(SmpdShared, state_ptr, 0x80);
GOWC_OFFSET(SmpdShared, state, 0xc0);
extern SmpdShared g_smpd_shared;

void boot_init();                               // 0x1c0550
s32 init(s32 arg);                              // 0x1661a0
s32 smpd_arg();                                 // 0x166140
void smpd_update();                             // 0x16614c

void platform_init(void* (*mem_alloc)(u32, u32, u32), void (*mem_free)(void*), void* (*fx_alloc)(u32, u32),
                   void (*fx_free)(void*));    // 0x274ff8
void platform_shutdown();                       // 0x274f60
void set_reverb_level(s64 level);               // 0x274f9c

}
