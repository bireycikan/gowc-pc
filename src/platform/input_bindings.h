#pragma once
#include <cstdint>

namespace gowc::platform::bindings {

struct RawPad {
    uint16_t buttons;
    uint8_t lt, rt;
    int16_t lx, ly, rx, ry;
    bool ps = false;
};

struct Ps3Pad {
    uint32_t d1, d2;
    uint8_t lx, ly, rx, ry;
    uint8_t press[12];
};
Ps3Pad map(const RawPad* pad);
void dualshock_stick(float& x, float& y);

}
