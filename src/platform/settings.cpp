#include "platform/settings.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>

#include "platform/input_bindings.h"
#include "platform/window.h"

namespace gowc::platform::settings {
namespace {

struct Def {
    const char* name;
    int def, lo, hi;
};
constexpr Def kDefs[kKeyCount] = {
    {"Fullscreen", 0, 0, 1},
    {"TextureFilter", 2, 0, 2},
    {"Vibration", 1, 0, 1},
    {"BackgroundAudio", 1, 0, 1},
    {"WindowWidth", 1280, 320, 7680},
    {"WindowHeight", 720, 240, 4320},
    {"UnlockedFPS", 0, 0, 1},
    {"MaxFPS", 0, 0, 1000},
    {"RenderScale", 1, 1, 3},
    {"VSync", 1, 0, 1},
    {"AntiAliasing", 0, 0, 1},
};

std::atomic<int> g_val[kKeyCount];
std::once_flag g_once;
std::mutex g_file_lock;

std::wstring file_path() {
    wchar_t exe[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring p(exe, n);
    const size_t slash = p.find_last_of(L"\\/");
    return (slash == std::wstring::npos ? std::wstring() : p.substr(0, slash + 1)) + L"settings.ini";
}

int clamp(Key k, int v) { return v < kDefs[k].lo ? kDefs[k].lo : v > kDefs[k].hi ? kDefs[k].hi : v; }

void load() {
    for (int k = 0; k < kKeyCount; ++k) g_val[k] = kDefs[k].def;
    FILE* f = _wfopen(file_path().c_str(), L"rb");
    if (!f) return;
    char line[256];
    while (std::fgets(line, sizeof line, f)) {
        char* eq = std::strchr(line, '=');
        if (!eq) continue;
        *eq = 0;
        bool known = false;
        for (int k = 0; k < kKeyCount; ++k)
            if (_stricmp(line, kDefs[k].name) == 0) g_val[k] = clamp(Key(k), std::atoi(eq + 1)), known = true;
        if (!known) bindings::load_line(line, eq + 1);
    }
    std::fclose(f);
}

void ensure() { std::call_once(g_once, load); }

void save() {
    std::lock_guard lk(g_file_lock);
    FILE* f = _wfopen(file_path().c_str(), L"wb");
    if (!f) return;
    std::fputs("; God of War Collection PC settings\r\n", f);
    for (int k = 0; k < kKeyCount; ++k) std::fprintf(f, "%s=%d\r\n", kDefs[k].name, g_val[k].load());
    bindings::save_lines(f);
    std::fclose(f);
}

}

int menu_var(const char* name) {
    static const struct { const char* name; Key key; } kNames[] = {
        {"PC_AntiAliasing", kAntiAliasing}, {"PC_AntiAl_B", kAntiAliasing},
        {"PC_VSync", kVSync}, {"PC_VSync_A", kVSync},
        {"PC_Resolution", kRenderScale}, {"PC_ResScl", kRenderScale},
        {"PC_UnlockedFps", kUnlockedFps}, {"PC_Unlock", kUnlockedFps},
        {"PC_Vibrat", kVibration},
    };
    for (const auto& n : kNames)
        if (std::strcmp(name, n.name) == 0) return n.key;
    return -1;
}

void save_now() {
    ensure();
    save();
}

int get(Key k) {
    ensure();
    return g_val[k].load();
}

void set(Key k, int v) {
    ensure();
    v = clamp(k, v);
    if (g_val[k].exchange(v) == v) return;
    if (k == kFullscreen && window::fullscreen() != (v != 0)) window::set_fullscreen(v != 0);
    if (k == kRenderScale) window::set_window_size(uint32_t(1280 * v), uint32_t(720 * v));
    save();
}

}
