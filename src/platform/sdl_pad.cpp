#include "platform/sdl_pad.h"

#if GOWC_HAVE_SDL2

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#include <windows.h>
#include <xinput.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>

#include "gowc/arena.h"

namespace gowc::platform::sdl_pad {
namespace {

std::mutex g_lock;
bindings::RawPad g_state{};
bool g_connected = false;
std::atomic<uint32_t> g_want{0};
std::once_flag g_started;

bool ps_pad_reads(Uint16 vid, Uint16 pid) {
    if (vid != 0x054c) return false;
    switch (pid) {
        case 0x05c4: case 0x09cc: case 0x0ba0: case 0x0ce6: case 0x0df2: return true;
        default: return false;
    }
}

void load_user_layouts() {
    char path[MAX_PATH];
    DWORD n = GetModuleFileNameA(nullptr, path, sizeof path);
    if (n == 0 || n >= sizeof path) return;
    char* slash = std::strrchr(path, '\\');
    if (!slash) return;
    std::snprintf(slash + 1, sizeof path - size_t(slash + 1 - path), "gamecontrollerdb.txt");
    if (GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES) return;
    const int added = SDL_GameControllerAddMappingsFromFile(path);
    gowc::log("[pad] gamecontrollerdb.txt: %d controller layouts\n", added);
}

void add_common_layout(int index) {
    SDL_Joystick* j = SDL_JoystickOpen(index);
    if (!j) return;
    const int axes = SDL_JoystickNumAxes(j), buttons = SDL_JoystickNumButtons(j), hats = SDL_JoystickNumHats(j);
    SDL_JoystickClose(j);
    char guid[64];
    SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(index), guid, sizeof guid);
    std::string m = std::string(guid) + ",Generic DirectInput controller,";
    static const char* const kButtons[] = {"x", "a", "b", "y", "leftshoulder", "rightshoulder", "lefttrigger",
                                           "righttrigger", "back", "start", "leftstick", "rightstick"};
    for (int b = 0; b < buttons && b < 12; ++b) m += std::string(kButtons[b]) + ":b" + std::to_string(b) + ",";
    if (hats > 0) m += "dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8,";
    static const char* const kAxes[] = {"leftx", "lefty", "rightx", "righty"};
    for (int a = 0; a < axes && a < 4; ++a) m += std::string(kAxes[a]) + ":a" + std::to_string(a) + ",";
    m += "platform:Windows,";
    SDL_GameControllerAddMapping(m.c_str());
}

SDL_GameController* find_controller() {
    for (int i = 0, n = SDL_NumJoysticks(); i < n; ++i) {
        const SDL_JoystickGUID g = SDL_JoystickGetDeviceGUID(i);
#ifdef GOWC_SDL_PAD_TEST
        if (g.data[14] != 0 && g.data[14] != 'v') continue;
#else
        if (g.data[14] != 0) continue;
#endif
        if (ps_pad_reads(SDL_JoystickGetDeviceVendor(i), SDL_JoystickGetDeviceProduct(i))) continue;
        const bool known = SDL_IsGameController(i);
        if (!known) add_common_layout(i);
        if (SDL_GameController* c = SDL_GameControllerOpen(i)) {
            const char* name = SDL_GameControllerName(c);
            gowc::log("[pad] %s found (DirectInput, vendor %04x product %04x, %s)\n", name ? name : "controller",
                      SDL_JoystickGetDeviceVendor(i), SDL_JoystickGetDeviceProduct(i),
                      known ? "known layout" : "common layout");
            return c;
        }
    }
    return nullptr;
}

bindings::RawPad state_of(SDL_GameController* c) {
    bindings::RawPad p{};
    static const struct { SDL_GameControllerButton b; uint16_t bit; } kMap[] = {
        {SDL_CONTROLLER_BUTTON_A, XINPUT_GAMEPAD_A},
        {SDL_CONTROLLER_BUTTON_B, XINPUT_GAMEPAD_B},
        {SDL_CONTROLLER_BUTTON_X, XINPUT_GAMEPAD_X},
        {SDL_CONTROLLER_BUTTON_Y, XINPUT_GAMEPAD_Y},
        {SDL_CONTROLLER_BUTTON_BACK, XINPUT_GAMEPAD_BACK},
        {SDL_CONTROLLER_BUTTON_START, XINPUT_GAMEPAD_START},
        {SDL_CONTROLLER_BUTTON_LEFTSTICK, XINPUT_GAMEPAD_LEFT_THUMB},
        {SDL_CONTROLLER_BUTTON_RIGHTSTICK, XINPUT_GAMEPAD_RIGHT_THUMB},
        {SDL_CONTROLLER_BUTTON_LEFTSHOULDER, XINPUT_GAMEPAD_LEFT_SHOULDER},
        {SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, XINPUT_GAMEPAD_RIGHT_SHOULDER},
        {SDL_CONTROLLER_BUTTON_DPAD_UP, XINPUT_GAMEPAD_DPAD_UP},
        {SDL_CONTROLLER_BUTTON_DPAD_DOWN, XINPUT_GAMEPAD_DPAD_DOWN},
        {SDL_CONTROLLER_BUTTON_DPAD_LEFT, XINPUT_GAMEPAD_DPAD_LEFT},
        {SDL_CONTROLLER_BUTTON_DPAD_RIGHT, XINPUT_GAMEPAD_DPAD_RIGHT},
        {SDL_CONTROLLER_BUTTON_TOUCHPAD, XINPUT_GAMEPAD_BACK},
    };
    for (const auto& m : kMap)
        if (SDL_GameControllerGetButton(c, m.b)) p.buttons = uint16_t(p.buttons | m.bit);
    auto trigger = [c](SDL_GameControllerAxis a) {
        const int v = SDL_GameControllerGetAxis(c, a);
        return uint8_t(v <= 0 ? 0 : v * 255 / 32767);
    };
    auto up = [](int v) { return int16_t(v <= -32767 ? 32767 : -v); };
    p.lt = trigger(SDL_CONTROLLER_AXIS_TRIGGERLEFT);
    p.rt = trigger(SDL_CONTROLLER_AXIS_TRIGGERRIGHT);
    p.lx = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_LEFTX);
    p.ly = up(SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_LEFTY));
    p.rx = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_RIGHTX);
    p.ry = up(SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_RIGHTY));
    return p;
}

void run() {
    SDL_SetMainReady();
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_WGI, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_GAMECONTROLLER) != 0) {
        gowc::log("[pad] SDL could not start (%s): DirectInput controllers are not read\n", SDL_GetError());
        return;
    }
    load_user_layouts();
    SDL_GameController* ctrl = nullptr;
    bool rescan = true;
    Uint64 last_scan = 0, last_rumble = 0;
    uint32_t sent = 0;
    for (;;) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev))
            if (ev.type == SDL_JOYDEVICEADDED || ev.type == SDL_CONTROLLERDEVICEADDED) rescan = true;
        const Uint64 now = SDL_GetTicks64();
        if (ctrl && !SDL_GameControllerGetAttached(ctrl)) {
            gowc::log("[pad] DirectInput controller gone\n");
            SDL_GameControllerClose(ctrl);
            ctrl = nullptr;
            sent = 0;
            std::lock_guard lk(g_lock);
            g_connected = false;
        }
        if (!ctrl && (rescan || now - last_scan >= 1500)) {
            rescan = false;
            last_scan = now;
            ctrl = find_controller();
        }
        if (ctrl) {
            const bindings::RawPad s = state_of(ctrl);
            {
                std::lock_guard lk(g_lock);
                g_state = s;
                g_connected = true;
            }
            const uint32_t want = g_want;
            if (want != sent || (want && now - last_rumble >= 400)) {
                SDL_GameControllerRumble(ctrl, Uint16((want >> 8) * 257), Uint16((want & 0xff) * 257), want ? 600 : 0);
                sent = want;
                last_rumble = now;
            }
        }
        SDL_Delay(4);
    }
}

void start() {
    std::call_once(g_started, [] {
        const char* e = std::getenv("GOWC_SDL_PAD");
        if (e && *e == '0') return;
        std::thread(run).detach();
    });
}

}

bool read(bindings::RawPad& out) {
    start();
    std::lock_guard lk(g_lock);
    if (!g_connected) return false;
    out = g_state;
    return true;
}

void rumble(uint8_t large, uint8_t small) {
    start();
    g_want = uint32_t(large) << 8 | small;
}

}

#else

namespace gowc::platform::sdl_pad {
bool read(bindings::RawPad&) { return false; }
void rumble(uint8_t, uint8_t) {}
}

#endif
