#include "platform/input_bindings.h"

#ifdef _WIN32
#include <windows.h>
#include <xinput.h>
#else
#include "platform/linux_compat.h"
using WORD = uint16_t;
#endif

#include <cmath>

namespace gowc::platform::bindings {
namespace {

enum Action : int {
    kCross, kCircle, kSquare, kTriangle, kL1, kR1, kL2, kR2, kL3, kR3, kStart, kSelect,
    kUp, kDown, kLeft, kRight,
    kLsUp, kLsDown, kLsLeft, kLsRight,
    kRsUp, kRsDown, kRsLeft, kRsRight,
    kActionCount
};

float pad_value(const RawPad& p, int a) {
    auto pos = [](int v) { return v > 0 ? float(v) / 32767.0f : 0.0f; };
    auto neg = [](int v) { return v < 0 ? float(-v) / 32768.0f : 0.0f; };
    auto bit = [&](WORD b) { return (p.buttons & b) ? 1.0f : 0.0f; };
    switch (a) {
        case kCross: return bit(XINPUT_GAMEPAD_A);
        case kCircle: return bit(XINPUT_GAMEPAD_B);
        case kSquare: return bit(XINPUT_GAMEPAD_X);
        case kTriangle: return bit(XINPUT_GAMEPAD_Y);
        case kL1: return bit(XINPUT_GAMEPAD_LEFT_SHOULDER);
        case kR1: return bit(XINPUT_GAMEPAD_RIGHT_SHOULDER);
        case kL2: return p.lt / 255.0f;
        case kR2: return p.rt / 255.0f;
        case kL3: return bit(XINPUT_GAMEPAD_LEFT_THUMB);
        case kR3: return bit(XINPUT_GAMEPAD_RIGHT_THUMB);
        case kStart: return bit(XINPUT_GAMEPAD_START);
        case kSelect: return bit(XINPUT_GAMEPAD_BACK);
        case kUp: return bit(XINPUT_GAMEPAD_DPAD_UP);
        case kDown: return bit(XINPUT_GAMEPAD_DPAD_DOWN);
        case kLeft: return bit(XINPUT_GAMEPAD_DPAD_LEFT);
        case kRight: return bit(XINPUT_GAMEPAD_DPAD_RIGHT);
        case kLsUp: return pos(p.ly);
        case kLsDown: return neg(p.ly);
        case kLsLeft: return neg(p.lx);
        case kLsRight: return pos(p.lx);
        case kRsUp: return pos(p.ry);
        case kRsDown: return neg(p.ry);
        case kRsLeft: return neg(p.rx);
        case kRsRight: return pos(p.rx);
        default: return 0.0f;
    }
}

}

void dualshock_stick(float& x, float& y) {
    const float ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    const float r = std::sqrt(x * x + y * y);
    if (!(r > 0.0f)) return;
    const float k = 2.0f * r / (r + (ax > ay ? ax : ay));
    auto clamp1 = [](float v) { return v > 1.0f ? 1.0f : v < -1.0f ? -1.0f : v; };
    x = clamp1(x * k);
    y = clamp1(y * k);
}

Ps3Pad map(const RawPad* pad) {
    float v[kActionCount] = {};
    if (pad)
        for (int a = 0; a < kActionCount; ++a) v[a] = pad_value(*pad, a);

    Ps3Pad o{};
    auto on = [&](Action a) { return v[a] > 0.5f; };
    auto press = [&](Action a) { return uint8_t((v[a] > 1.0f ? 1.0f : v[a]) * 255.0f); };
    if (on(kSelect)) o.d1 |= 0x01;
    if (on(kL3)) o.d1 |= 0x02;
    if (on(kR3)) o.d1 |= 0x04;
    if (on(kStart)) o.d1 |= 0x08;
    if (on(kUp)) o.d1 |= 0x10;
    if (on(kRight)) o.d1 |= 0x20;
    if (on(kDown)) o.d1 |= 0x40;
    if (on(kLeft)) o.d1 |= 0x80;
    if (v[kL2] > 30.0f / 255.0f) o.d2 |= 0x01;
    if (v[kR2] > 30.0f / 255.0f) o.d2 |= 0x02;
    if (on(kL1)) o.d2 |= 0x04;
    if (on(kR1)) o.d2 |= 0x08;
    if (on(kTriangle)) o.d2 |= 0x10;
    if (on(kCircle)) o.d2 |= 0x20;
    if (on(kCross)) o.d2 |= 0x40;
    if (on(kSquare)) o.d2 |= 0x80;
    auto axis = [](float f, bool flip) {
        if (f > 1) f = 1;
        if (f < -1) f = -1;
        const int raw = f >= 0 ? int(f * 32767.0f) : int(f * 32768.0f);
        int byte = (raw + 32768) >> 8;
        if (flip) byte = 255 - byte;
        return uint8_t(byte);
    };
    float lx = v[kLsRight] - v[kLsLeft], ly = v[kLsUp] - v[kLsDown];
    float rx = v[kRsRight] - v[kRsLeft], ry = v[kRsUp] - v[kRsDown];
    dualshock_stick(lx, ly);
    dualshock_stick(rx, ry);
    o.lx = axis(lx, false);
    o.ly = axis(ly, true);
    o.rx = axis(rx, false);
    o.ry = axis(ry, true);
    if (v[kLsDown] == 0 && v[kLsUp] == 0) o.ly = 0x80;
    if (v[kRsDown] == 0 && v[kRsUp] == 0) o.ry = 0x80;
    const Action order[12] = {kRight, kLeft, kUp, kDown, kTriangle, kCircle, kCross, kSquare, kL1, kR1, kL2, kR2};
    for (int i = 0; i < 12; ++i) o.press[i] = (i < 10) ? (on(order[i]) ? 0xff : 0) : press(order[i]);
    return o;
}

}
