#pragma once
#include <cstdint>
#include <cstdio>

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

struct Binding {
    uint16_t key[2];
    uint8_t pad;
};

Binding get(Action a);
void set(Action a, const Binding& b);
void reset_defaults();
Binding default_binding(Action a);

const char* action_name(Action a);
const char* action_id(Action a);
const char* key_name(uint16_t vk);
const char* pad_name(uint8_t p);
uint16_t key_from_name(const char* s);

struct RawPad {
    uint16_t buttons;
    uint8_t lt, rt;
    int16_t lx, ly, rx, ry;
    bool ps = false;
};
float pad_value(const RawPad& p, uint8_t input);
bool key_down(uint16_t vk);
bool key_down(uint16_t vk, bool focused);

struct Ps3Pad {
    uint32_t d1, d2;
    uint8_t lx, ly, rx, ry;
    uint8_t press[12];
};
Ps3Pad map(const RawPad* pad, bool focused);
void dualshock_stick(float& x, float& y);

enum Device { kDevicePad, kDeviceKeyboard, kDevicePsPad };
Device last_device();
void note_device(Device d);
int icon_mode();
void set_icon_mode(int m);
int icon_set();

uint16_t menu_key();
void set_menu_key(uint16_t vk);

bool load_line(const char* name, const char* value);
void save_lines(FILE* f);

}
