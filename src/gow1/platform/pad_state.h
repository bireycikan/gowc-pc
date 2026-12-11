#pragma once
#include "gowc/types.h"
#include "gowc/game.h"

namespace gowc::media {

struct PadStick {
    be<f32> x, y;          // 0x00
    be<f32> angle;         // 0x08
    be<f32> strength;      // 0x0c
    be<f32> sin, cos;      // 0x10
    be<f32> dx, dy;        // 0x18
};
GOWC_SIZE(PadStick, 0x20);

struct PadState {
    be<u32> port;          // 0x00
    be<u32> _04;
    be<u32> status;        // 0x08
    be<f32> rumble_scale;  // 0x0c
    u8 buttons[16];        // 0x10
    u8 left_x, left_y;     // 0x20
    u8 right_x, right_y;   // 0x22
    u8 rumble_small;       // 0x24
    u8 rumble_large;       // 0x25
    u8 _26[2];
    be<u32> held;          // 0x28
    be<u32> held_prev;     // 0x2c
    be<u32> history;       // 0x30
    be<u32> history_reset; // 0x34
    PadStick sticks[2];    // 0x38
    be<u32> rumble_sent;   // 0x78
};
GOWC_SIZE(PadState, 0x7c);

struct Pads {
#if GOWC_GAME == 1
    be<u32> held_any;       // 0x00
    be<u32> held_any_prev;  // 0x04
    PadState pad[2];        // 0x08
#else
    u8 _00[8];              // 0x00
    PadState pad[2];        // 0x08
    be<u32> held_any_prev;  // 0x100
    be<u32> held_any;       // 0x104
#endif
};
GOWC_OFFSET(Pads, pad, 8);
GOWC_OFFSET(Pads, held_any, GOWC_PICK(0, 0x104));
GOWC_OFFSET(Pads, held_any_prev, GOWC_PICK(4, 0x100));
GOWC_SIZE(Pads, GOWC_PICK(0x100, 0x108));

Pads& pads();

void pads_update();

void pad_reset(PadState* p);

}
