#pragma once
#include "gowc/types.h"
#include "sdk/libc/cxxrt.h"

namespace gowc::boot {

extern s32 g_argc;
extern char** g_argv;

void run_static_initializers();
void run_static_terminators();
int game_main(int argc, char** argv);

void spurs_setup();
void main_static_init();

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
