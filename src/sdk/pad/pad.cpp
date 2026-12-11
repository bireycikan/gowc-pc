#include "sdk/ps3_api.h"
#include "platform/render/gcm_state.h"
#include "platform/input/dualsense.h"
#include "platform/input/input_bindings.h"
#include "platform/ui/pc_menu.h"
#include "platform/settings.h"

#include <windows.h>
#include <xinput.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using namespace gowc;
using namespace gowc::ps3;
namespace bindings = gowc::platform::bindings;
namespace pc_menu = gowc::platform::pc_menu;
namespace dualsense = gowc::platform::dualsense;

namespace {

enum : u32 {
    CELL_PAD_ERROR_ALREADY_INITIALIZED = 0x80121102,
    CELL_PAD_ERROR_UNINITIALIZED = 0x80121103,
    CELL_PAD_ERROR_INVALID_PARAMETER = 0x80121104,
};

u32 g_max_connect = 0;

}

// @sdk cellPadInit
s32 cellPadInit(u32 max_connect) {
    if (g_max_connect) return s32(CELL_PAD_ERROR_ALREADY_INITIALIZED);
    if (max_connect == 0 || max_connect > 7) return s32(CELL_PAD_ERROR_INVALID_PARAMETER);
    g_max_connect = max_connect;
    return 0;
}

// @sdk cellPadEnd
s32 cellPadEnd() {
    if (!g_max_connect) return s32(CELL_PAD_ERROR_UNINITIALIZED);
    g_max_connect = 0;
    return 0;
}

// @sdk cellPadGetInfo2
s32 cellPadGetInfo2(CellPadInfo2* info) {
    if (!g_max_connect) return s32(CELL_PAD_ERROR_UNINITIALIZED);
    if (!info) return s32(CELL_PAD_ERROR_INVALID_PARAMETER);
    *info = CellPadInfo2{};
    info->max_connect = g_max_connect;
    info->now_connect = 1;
    info->system_info = 0;
    info->port_status[0] = 1;
    info->device_capability[0] = 0x7;
    info->device_type[0] = 0;
    return 0;
}

namespace {

u16 axis_byte(SHORT v, bool flip) {
    s32 b = (s32(v) + 32768) >> 8;
    if (flip) b = 255 - b;
    return u16(b);
}

u16 pressure(bool on) { return on ? 0xff : 0; }

struct ScriptStep {
    bool flips;
    bool ms;
    u32 from, count;
    WORD buttons;
    bool l2, r2;
    SHORT lx, ly, rx, ry;
};
bool stick_dir(const char* name, size_t n, ScriptStep& st) {
    static const struct { const char* name; int stick; SHORT x, y; } kDirs[] = {
        {"ls_up", 0, 0, 32767}, {"ls_down", 0, 0, -32768}, {"ls_left", 0, -32768, 0}, {"ls_right", 0, 32767, 0},
        {"rs_up", 1, 0, 32767}, {"rs_down", 1, 0, -32768}, {"rs_left", 1, -32768, 0}, {"rs_right", 1, 32767, 0},
    };
    for (const auto& d : kDirs) {
        if (strlen(d.name) != n || strncmp(d.name, name, n)) continue;
        SHORT& x = d.stick ? st.rx : st.lx;
        SHORT& y = d.stick ? st.ry : st.ly;
        if (d.x) x = d.x;
        if (d.y) y = d.y;
        return true;
    }
    return false;
}
WORD button_bit(const char* name, size_t n, bool& l2, bool& r2) {
    static const struct { const char* name; WORD bit; } kNames[] = {
        {"cross", XINPUT_GAMEPAD_A}, {"circle", XINPUT_GAMEPAD_B}, {"square", XINPUT_GAMEPAD_X},
        {"triangle", XINPUT_GAMEPAD_Y}, {"start", XINPUT_GAMEPAD_START}, {"select", XINPUT_GAMEPAD_BACK},
        {"up", XINPUT_GAMEPAD_DPAD_UP}, {"down", XINPUT_GAMEPAD_DPAD_DOWN}, {"left", XINPUT_GAMEPAD_DPAD_LEFT},
        {"right", XINPUT_GAMEPAD_DPAD_RIGHT}, {"l1", XINPUT_GAMEPAD_LEFT_SHOULDER},
        {"r1", XINPUT_GAMEPAD_RIGHT_SHOULDER}, {"l3", XINPUT_GAMEPAD_LEFT_THUMB}, {"r3", XINPUT_GAMEPAD_RIGHT_THUMB},
        {"a", XINPUT_GAMEPAD_A}, {"b", XINPUT_GAMEPAD_B}, {"x", XINPUT_GAMEPAD_X}, {"y", XINPUT_GAMEPAD_Y},
        {"lb", XINPUT_GAMEPAD_LEFT_SHOULDER}, {"rb", XINPUT_GAMEPAD_RIGHT_SHOULDER}, {"menu", XINPUT_GAMEPAD_START},
        {"view", XINPUT_GAMEPAD_BACK},
    };
    if (n == 2 && !strncmp(name, "l2", 2)) { l2 = true; return 0; }
    if (n == 2 && !strncmp(name, "r2", 2)) { r2 = true; return 0; }
    for (const auto& k : kNames)
        if (strlen(k.name) == n && !strncmp(k.name, name, n)) return k.bit;
    return 0;
}
bool stick_value(const char* name, size_t n, ScriptStep& st) {
    if (n < 4 || name[2] != '=') return false;
    SHORT* a = !strncmp(name, "lx", 2) ? &st.lx : !strncmp(name, "ly", 2) ? &st.ly : !strncmp(name, "rx", 2) ? &st.rx
             : !strncmp(name, "ry", 2) ? &st.ry : nullptr;
    if (!a) return false;
    long v = strtol(name + 3, nullptr, 10);
    *a = SHORT(v < -32768 ? -32768 : v > 32767 ? 32767 : v);
    return true;
}
void parse_script(const char* p, std::vector<ScriptStep>& out, u32 base) {
    while (p && *p) {
        ScriptStep st{};
        char* e;
        while (*p == ' ' || *p == 10 || *p == 13) ++p;
        if (!*p) break;
        if (*p == 'f') st.flips = true, ++p;
        else if (*p == 't') st.ms = true, ++p;
        st.from = u32(strtoul(p, &e, 10)) + base;
        st.count = 1;
        if (*e == '+') st.count = u32(strtoul(e + 1, &e, 10));
        if (*e == ':') ++e;
        while (*e && *e != ';' && *e != 10 && *e != 13) {
            const char* b = e;
            while (*e && *e != ',' && *e != ';' && *e != 10 && *e != 13 && *e != ' ' && *e != '#') ++e;
            if (!stick_dir(b, size_t(e - b), st) && !stick_value(b, size_t(e - b), st))
                st.buttons |= button_bit(b, size_t(e - b), st.l2, st.r2);
            if (*e == ' ' || *e == '#') {
                while (*e == ' ') ++e;
                if (*e == '#') while (*e && *e != ';' && *e != 10 && *e != 13) ++e;
            }
            if (*e == ',') ++e;
        }
        out.push_back(st);
        p = *e ? e + 1 : e;
    }
}
const std::vector<ScriptStep>& pad_script() {
    static const std::vector<ScriptStep> steps = [] {
        std::vector<ScriptStep> out;
        parse_script(std::getenv("GOWC_PADSCRIPT"), out, 0);
        return out;
    }();
    return steps;
}
const std::vector<ScriptStep>& raw_pad_script() {
    static const std::vector<ScriptStep> steps = [] {
        std::vector<ScriptStep> out;
        parse_script(std::getenv("GOWC_RAWPADSCRIPT"), out, 0);
        return out;
    }();
    return steps;
}
const std::vector<ScriptStep>& pad_file_script() {
    static std::vector<ScriptStep> steps;
    static const char* path = std::getenv("GOWC_PADFILE");
    static ULONGLONG last_check = 0;
    static std::string last_text;
    if (!path) return steps;
    const ULONGLONG now = GetTickCount64();
    if (now - last_check < 50) return steps;
    last_check = now;
    FILE* f = std::fopen(path, "rb");
    if (!f) return steps;
    std::string buf;
    char chunk[4096];
    for (size_t got; (got = std::fread(chunk, 1, sizeof chunk, f)) > 0;) buf.append(chunk, got);
    std::fclose(f);
    const size_t n = buf.size();
    static bool empty_seen = false;
    if (n == 0 && !last_text.empty() && !empty_seen) {
        empty_seen = true;
        return steps;
    }
    empty_seen = false;
    if (last_text == buf) return steps;
    last_text = buf;
    steps.clear();
    parse_script(buf.c_str(), steps, u32(rsx::g.flip_count.load()));
    for (ScriptStep& st : steps) st.flips = true;
    std::fprintf(stderr, "padfile at flip %u: %.4095s%c", u32(rsx::g.flip_count.load()), buf.c_str(), 10);
    return steps;
}
bool own_window_focused() {
    DWORD pid = 0;
    HWND w = GetForegroundWindow();
    if (!w) return false;
    GetWindowThreadProcessId(w, &pid);
    return pid == GetCurrentProcessId();
}

bindings::Ps3Pad script_ps3(const XINPUT_GAMEPAD& g) {
    bindings::Ps3Pad o{};
    const WORD b = g.wButtons;
    auto bit = [&](WORD m) { return (b & m) != 0; };
    if (bit(XINPUT_GAMEPAD_BACK)) o.d1 |= 0x01;
    if (bit(XINPUT_GAMEPAD_LEFT_THUMB)) o.d1 |= 0x02;
    if (bit(XINPUT_GAMEPAD_RIGHT_THUMB)) o.d1 |= 0x04;
    if (bit(XINPUT_GAMEPAD_START)) o.d1 |= 0x08;
    if (bit(XINPUT_GAMEPAD_DPAD_UP)) o.d1 |= 0x10;
    if (bit(XINPUT_GAMEPAD_DPAD_RIGHT)) o.d1 |= 0x20;
    if (bit(XINPUT_GAMEPAD_DPAD_DOWN)) o.d1 |= 0x40;
    if (bit(XINPUT_GAMEPAD_DPAD_LEFT)) o.d1 |= 0x80;
    if (g.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD) o.d2 |= 0x01;
    if (g.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD) o.d2 |= 0x02;
    if (bit(XINPUT_GAMEPAD_LEFT_SHOULDER)) o.d2 |= 0x04;
    if (bit(XINPUT_GAMEPAD_RIGHT_SHOULDER)) o.d2 |= 0x08;
    if (bit(XINPUT_GAMEPAD_Y)) o.d2 |= 0x10;
    if (bit(XINPUT_GAMEPAD_B)) o.d2 |= 0x20;
    if (bit(XINPUT_GAMEPAD_A)) o.d2 |= 0x40;
    if (bit(XINPUT_GAMEPAD_X)) o.d2 |= 0x80;
    o.rx = u8(axis_byte(g.sThumbRX, false));
    o.ry = u8(axis_byte(g.sThumbRY, true));
    o.lx = u8(axis_byte(g.sThumbLX, false));
    o.ly = u8(axis_byte(g.sThumbLY, true));
    const bool p[10] = {bit(XINPUT_GAMEPAD_DPAD_RIGHT), bit(XINPUT_GAMEPAD_DPAD_LEFT), bit(XINPUT_GAMEPAD_DPAD_UP),
                        bit(XINPUT_GAMEPAD_DPAD_DOWN), bit(XINPUT_GAMEPAD_Y), bit(XINPUT_GAMEPAD_B),
                        bit(XINPUT_GAMEPAD_A), bit(XINPUT_GAMEPAD_X), bit(XINPUT_GAMEPAD_LEFT_SHOULDER),
                        bit(XINPUT_GAMEPAD_RIGHT_SHOULDER)};
    for (int i = 0; i < 10; ++i) o.press[i] = u8(pressure(p[i]));
    o.press[10] = g.bLeftTrigger;
    o.press[11] = g.bRightTrigger;
    return o;
}

u32 g_reads = 0;

bool in_use(const bindings::RawPad& p) {
    for (uint8_t i = 1; i < bindings::kPadInputCount; ++i)
        if (bindings::pad_value(p, i) > 0.35f) return true;
    return false;
}

bool pick_dualsense(bool have_xi, const bindings::RawPad& xi, bool have_ds, const bindings::RawPad& ds) {
    static bool use_ds = false, xi_was = false, ds_was = false;
    const bool xi_now = have_xi && in_use(xi), ds_now = have_ds && in_use(ds);
    if (ds_now && !ds_was) use_ds = true;
    else if (xi_now && !xi_was) use_ds = false;
    xi_was = xi_now;
    ds_was = ds_now;
    if (!have_ds) use_ds = false;
    else if (!have_xi) use_ds = true;
    return use_ds;
}

}

// @sdk cellPadGetData
s32 cellPadGetData(u32 port, CellPadData* data) {
    if (!g_max_connect) return s32(CELL_PAD_ERROR_UNINITIALIZED);
    if (!data || port >= g_max_connect) return s32(CELL_PAD_ERROR_INVALID_PARAMETER);
    *data = CellPadData{};
    data->len = 24;
    for (u32 i = 4; i < 8; ++i) data->button[i] = 0x80;
    if (port != 0) return 0;
    XINPUT_STATE st{};
    static const bool script_only = [] { const char* e = std::getenv("GOWC_SCRIPT_ONLY"); return e && *e && *e != '0'; }();
    const bool have_pad = !script_only && XInputGetState(0, &st) == ERROR_SUCCESS;
    const u32 read = g_reads++;
    static const bool pad_log = std::getenv("GOWC_HEROLOG") != nullptr;
    if (pad_log && read % 1000 == 0) std::fprintf(stderr, "padlog read %u\n", read);
    XINPUT_GAMEPAD sg{};
    sg.sThumbLY = sg.sThumbRY = -1;
    bool set_lx = false, set_ly = false, set_rx = false, set_ry = false;
    for (const std::vector<ScriptStep>* list : {&pad_script(), &pad_file_script()})
        for (const ScriptStep& s : *list) {
            static const ULONGLONG t0 = GetTickCount64();
            const u32 t = s.flips ? u32(rsx::g.flip_count.load()) : s.ms ? u32(GetTickCount64() - t0) : read;
            if (t < s.from || t - s.from >= s.count) continue;
            sg.wButtons |= s.buttons;
            if (s.l2) sg.bLeftTrigger = 0xff;
            if (s.r2) sg.bRightTrigger = 0xff;
            if (s.lx) sg.sThumbLX = s.lx, set_lx = true;
            if (s.ly) sg.sThumbLY = s.ly, set_ly = true;
            if (s.rx) sg.sThumbRX = s.rx, set_rx = true;
            if (s.ry) sg.sThumbRY = s.ry, set_ry = true;
        }
    const bindings::Ps3Pad sp = script_ps3(sg);
    bindings::RawPad xi{};
    if (have_pad) {
        xi.buttons = st.Gamepad.wButtons;
        xi.lt = st.Gamepad.bLeftTrigger;
        xi.rt = st.Gamepad.bRightTrigger;
        xi.lx = st.Gamepad.sThumbLX;
        xi.ly = st.Gamepad.sThumbLY;
        xi.rx = st.Gamepad.sThumbRX;
        xi.ry = st.Gamepad.sThumbRY;
    }
    bindings::RawPad ds{};
    const bool have_ds = !script_only && dualsense::read(ds);
    const bool use_ds = pick_dualsense(have_pad, xi, have_ds, ds);
    bindings::set_playstation(use_ds);
    bindings::RawPad raw = use_ds ? ds : xi;
    for (const ScriptStep& s : raw_pad_script()) {
        const u32 t = s.flips ? u32(rsx::g.flip_count.load()) : read;
        if (t < s.from || t - s.from >= s.count) continue;
        raw.buttons |= s.buttons;
        if (s.l2) raw.lt = 0xff;
        if (s.r2) raw.rt = 0xff;
        if (s.lx) raw.lx = s.lx;
        if (s.ly) raw.ly = s.ly;
        if (s.rx) raw.rx = s.rx;
        if (s.ry) raw.ry = s.ry;
    }
    const bool raw_on = have_pad || have_ds || !raw_pad_script().empty();
    const bool focused = !script_only && own_window_focused();
    bindings::Ps3Pad mp{};
    mp.lx = mp.ly = mp.rx = mp.ry = 0x80;
    if (!script_only || raw_on) {
        if (pc_menu::poll(raw_on ? &raw : nullptr, focused)) {
        } else {
            mp = bindings::map(raw_on ? &raw : nullptr);
        }
    }
    u32 d1 = mp.d1 | sp.d1, d2 = mp.d2 | sp.d2;
    data->button[2] = u16(d1);
    data->button[3] = u16(d2);
    data->button[4] = set_rx ? sp.rx : mp.rx;
    data->button[5] = set_ry ? sp.ry : mp.ry;
    data->button[6] = set_lx ? sp.lx : mp.lx;
    data->button[7] = set_ly ? sp.ly : mp.ly;
    for (int i = 0; i < 12; ++i) data->button[8 + i] = u16(mp.press[i] > sp.press[i] ? mp.press[i] : sp.press[i]);
    return 0;
}

// @sdk cellPadSetActDirect
s32 cellPadSetActDirect(u32 port, CellPadActParam* param) {
    if (!g_max_connect) return s32(CELL_PAD_ERROR_UNINITIALIZED);
    if (!param || port >= g_max_connect) return s32(CELL_PAD_ERROR_INVALID_PARAMETER);
    if (port == 0) {
        XINPUT_VIBRATION v{};
        if (gowc::platform::settings::get(gowc::platform::settings::kVibration)) {
            v.wLeftMotorSpeed = WORD(param->motor[1] * 257);
            v.wRightMotorSpeed = param->motor[0] ? 0xffff : 0;
        }
        XInputSetState(0, &v);
    }
    return 0;
}
