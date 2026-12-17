#pragma once
#include "gowc/types.h"
#include "sdk/cxxrt.h"

namespace gowc::boot {

extern s32 g_argc;          // 0x6d049c
extern char** g_argv;       // 0x6d04a0

void run_static_initializers();
void run_static_terminators();
int game_main(int argc, char** argv);   // 0x16670c

void spurs_setup();          // 0x14f3dc
void main_static_init();     // 0x166920

struct IosInit {
    u8 narrow;
    u8 wide;
};
GOWC_SIZE(IosInit, 2);

}

extern "C" {
}

namespace gowc::boot {

inline void construct(IosInit* s) {
    ::gowc::sdk::ios_base_init_construct(&s->narrow);
    ::gowc::sdk::winit_construct(&s->wide);
}
inline void destruct(IosInit* s) {
    ::gowc::sdk::winit_destruct(&s->wide);
    ::gowc::sdk::ios_base_init_destruct(&s->narrow);
}

}
