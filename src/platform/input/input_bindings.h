#pragma once
#include <cstdint>

namespace gowc::platform::bindings {

enum Action : int {
    kCross, kCircle, kSquare, kTriangle, kL1, kR1, kL2, kR2, kL3, kR3, kStart, kSelect,
    kUp, kDown, kLeft, kRight,
    kLsUp, kLsDown, kLsLeft, kLsRight,
    kRsUp, kRsDown, kRsLeft, kRsRight,
    kActionCount
};

enum PadInput : uint8_t {
    kPadNone, kPadA, kPadB, kPadX, kPadY, kPadLB, kPadRB, kPadLT, kPadRT, kPadLS, kPadRS, kPadMenu, kPadView,
    kPadUp, kPadDown, kPadLeft, kPadRight,
    kPadLsUp, kPadLsDown, kPadLsLeft, kPadLsRight, kPadRsUp, kPadRsDown, kPadRsLeft, kPadRsRight,
    kPadInputCount
};

uint8_t pad_input(Action a);

struct RawPad {
    uint16_t buttons;
    uint8_t lt, rt;
    int16_t lx, ly, rx, ry;
};
float pad_value(const RawPad& p, uint8_t input);

struct Ps3Pad {
    uint32_t d1, d2;
    uint8_t lx, ly, rx, ry;
    uint8_t press[12];
};
Ps3Pad map(const RawPad* pad);

void set_playstation(bool on);
int icon_set();

}
