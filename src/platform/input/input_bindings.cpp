#include "platform/input/input_bindings.h"

#include <windows.h>
#include <xinput.h>

#include <atomic>

namespace gowc::platform::bindings {
namespace {

const uint8_t kPadOf[kActionCount] = {
    kPadA, kPadB, kPadX, kPadY, kPadLB, kPadRB, kPadLT, kPadRT, kPadLS, kPadRS, kPadMenu, kPadView,
    kPadUp, kPadDown, kPadLeft, kPadRight,
    kPadLsUp, kPadLsDown, kPadLsLeft, kPadLsRight,
    kPadRsUp, kPadRsDown, kPadRsLeft, kPadRsRight,
};

std::atomic<bool> g_playstation{false};

}

uint8_t pad_input(Action a) { return kPadOf[a]; }

float pad_value(const RawPad& p, uint8_t input) {
    auto pos = [](int v) { return v > 0 ? float(v) / 32767.0f : 0.0f; };
    auto neg = [](int v) { return v < 0 ? float(-v) / 32768.0f : 0.0f; };
    auto bit = [&](WORD b) { return (p.buttons & b) ? 1.0f : 0.0f; };
    switch (input) {
        case kPadA: return bit(XINPUT_GAMEPAD_A);
        case kPadB: return bit(XINPUT_GAMEPAD_B);
        case kPadX: return bit(XINPUT_GAMEPAD_X);
        case kPadY: return bit(XINPUT_GAMEPAD_Y);
        case kPadLB: return bit(XINPUT_GAMEPAD_LEFT_SHOULDER);
        case kPadRB: return bit(XINPUT_GAMEPAD_RIGHT_SHOULDER);
        case kPadLT: return p.lt / 255.0f;
        case kPadRT: return p.rt / 255.0f;
        case kPadLS: return bit(XINPUT_GAMEPAD_LEFT_THUMB);
        case kPadRS: return bit(XINPUT_GAMEPAD_RIGHT_THUMB);
        case kPadMenu: return bit(XINPUT_GAMEPAD_START);
        case kPadView: return bit(XINPUT_GAMEPAD_BACK);
        case kPadUp: return bit(XINPUT_GAMEPAD_DPAD_UP);
        case kPadDown: return bit(XINPUT_GAMEPAD_DPAD_DOWN);
        case kPadLeft: return bit(XINPUT_GAMEPAD_DPAD_LEFT);
        case kPadRight: return bit(XINPUT_GAMEPAD_DPAD_RIGHT);
        case kPadLsUp: return pos(p.ly);
        case kPadLsDown: return neg(p.ly);
        case kPadLsLeft: return neg(p.lx);
        case kPadLsRight: return pos(p.lx);
        case kPadRsUp: return pos(p.ry);
        case kPadRsDown: return neg(p.ry);
        case kPadRsLeft: return neg(p.rx);
        case kPadRsRight: return pos(p.rx);
        default: return 0.0f;
    }
}

Ps3Pad map(const RawPad* pad) {
    float v[kActionCount] = {};
    if (pad)
        for (int a = 0; a < kActionCount; ++a) v[a] = pad_value(*pad, kPadOf[a]);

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
    auto axis = [](float neg, float pos, bool flip) {
        float f = pos - neg;
        if (f > 1) f = 1;
        if (f < -1) f = -1;
        const int raw = f >= 0 ? int(f * 32767.0f) : int(f * 32768.0f);
        int byte = (raw + 32768) >> 8;
        if (flip) byte = 255 - byte;
        return uint8_t(byte);
    };
    o.lx = axis(v[kLsLeft], v[kLsRight], false);
    o.ly = axis(v[kLsDown], v[kLsUp], true);
    o.rx = axis(v[kRsLeft], v[kRsRight], false);
    o.ry = axis(v[kRsDown], v[kRsUp], true);
    if (v[kLsDown] == 0 && v[kLsUp] == 0) o.ly = 0x80;
    if (v[kRsDown] == 0 && v[kRsUp] == 0) o.ry = 0x80;
    const Action order[12] = {kRight, kLeft, kUp, kDown, kTriangle, kCircle, kCross, kSquare, kL1, kR1, kL2, kR2};
    for (int i = 0; i < 12; ++i) o.press[i] = (i < 10) ? (on(order[i]) ? 0xff : 0) : press(order[i]);
    return o;
}

void set_playstation(bool on) { g_playstation = on; }
int icon_set() { return g_playstation.load() ? 3 : 1; }

}
