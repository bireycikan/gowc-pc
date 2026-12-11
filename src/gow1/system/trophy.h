#pragma once
#include "gowc/types.h"

namespace gowc::platform {

struct TrophyState {
    u8 failed;                 // 0x00
    u8 _01[3];
    be<u32> busy;              // 0x04
    be<u64> required_space;    // 0x08
    u8 disabled;               // 0x10
    u8 ready;                  // 0x11
    u8 _12[2];
#if defined(GOWC_GAME) && GOWC_GAME == 2
    be<u32> requested[35];     // 0x14
    be<u32> port;              // 0xa0
    be<u32> queue;             // 0xa4
    be<u64> thread;            // 0xa8
    be<u32> context;           // 0xb0
    be<u32> handle;            // 0xb4
};
GOWC_SIZE(TrophyState, 0xb8);
#else
    be<u32> requested[36];
    be<u32> port;
    be<u32> queue;
    be<u32> _ac;
    be<u64> thread;
    be<u32> context;
    be<u32> handle;
};
GOWC_SIZE(TrophyState, 0xc0);
#endif

struct TrophyStatus {
    be<s32> status;
    be<s32> register_result;
};

extern TrophyState g_trophy;
extern TrophyStatus g_trophy_status;

const char* trophy_name(s32 id);
bool trophy_initializing();
s32 trophy_required_space_kb();
s32 trophy_register_result();
void trophy_disable();
void trophy_unlock(s32 id);
void trophy_init();
void trophy_shutdown();

}
