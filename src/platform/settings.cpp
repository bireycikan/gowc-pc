#include "platform/settings.h"

#ifdef _WIN32
#include <windows.h>
#else
#include "platform/linux_compat.h"
#endif

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>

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
    {"Upscaler", 0, 0, 2},
    {"UpscaleMode", 1, 0, 4},
    {"Sharpness", 3, 0, 10},
    {"ShowFPS", 0, 0, 1},
    {"RenderHeight", 0, 0, 4320},
    {"CameraFov", 100, 75, 150},
    {"CameraDistance", 100, 80, 130},
    {"VibrationStrength", 1, 0, 3},
};

const char* const kUpscalerNames[] = {"Off", "DLSS", "FSR"};
const char* const kUpscaleModeNames[] = {"Native", "Quality", "Balanced", "Performance", "UltraPerformance"};
const char* const kVibrationStrengthNames[] = {"Light", "Original", "Strong", "Max"};
int value_count(Key k, const char* const** names) {
    if (k == kUpscaler) { *names = kUpscalerNames; return 3; }
    if (k == kUpscaleMode) { *names = kUpscaleModeNames; return 5; }
    if (k == kVibrationStrength) { *names = kVibrationStrengthNames; return 4; }
    return 0;
}
int parse_value(Key k, const char* text) {
    while (*text == ' ' || *text == '\t') ++text;
    char v[32];
    size_t n = 0;
    while (text[n] && text[n] != '\r' && text[n] != '\n' && text[n] != ' ' && text[n] != ';' && n + 1 < sizeof v) v[n] = text[n], ++n;
    v[n] = 0;
    const char* const* names = nullptr;
    const int count = value_count(k, &names);
    for (int i = 0; i < count; ++i)
        if (_stricmp(v, names[i]) == 0) return i;
    if (k == kUpscaleMode && (_stricmp(v, "DLAA") == 0 || _stricmp(v, "NativeAA") == 0)) return 0;
    return std::atoi(v);
}

std::atomic<int> g_val[kKeyCount];
std::once_flag g_once;
std::mutex g_file_lock;

#ifdef _WIN32
std::wstring file_path() {
    wchar_t exe[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring p(exe, n);
    const size_t slash = p.find_last_of(L"\\/");
    return (slash == std::wstring::npos ? std::wstring() : p.substr(0, slash + 1)) + L"settings.ini";
}
#else
std::string file_path() { return (gowc::linux_compat::exe_dir() / "settings.ini").string(); }
#endif

int clamp(Key k, int v) { return v < kDefs[k].lo ? kDefs[k].lo : v > kDefs[k].hi ? kDefs[k].hi : v; }

void load() {
    for (int k = 0; k < kKeyCount; ++k) g_val[k] = kDefs[k].def;
#ifdef _WIN32
    FILE* f = _wfopen(file_path().c_str(), L"rb");
#else
    FILE* f = std::fopen(file_path().c_str(), "rb");
#endif
    if (!f) return;
    char line[256];
    while (std::fgets(line, sizeof line, f)) {
        char* eq = std::strchr(line, '=');
        if (!eq) continue;
        *eq = 0;
        for (int k = 0; k < kKeyCount; ++k)
            if (_stricmp(line, kDefs[k].name) == 0) g_val[k] = clamp(Key(k), parse_value(Key(k), eq + 1));
    }
    std::fclose(f);
}

void ensure() { std::call_once(g_once, load); }

void save() {
    std::lock_guard lk(g_file_lock);
#ifdef _WIN32
    FILE* f = _wfopen(file_path().c_str(), L"wb");
#else
    FILE* f = std::fopen(file_path().c_str(), "wb");
#endif
    if (!f) return;
    std::fputs("; God of War Collection PC settings\r\n", f);
    for (int k = 0; k < kKeyCount; ++k) {
        if (const char* n = value_name(Key(k), g_val[k].load())) std::fprintf(f, "%s=%s\r\n", kDefs[k].name, n);
        else std::fprintf(f, "%s=%d\r\n", kDefs[k].name, g_val[k].load());
    }
    std::fclose(f);
}

}

const char* key_name(Key k) { return k >= 0 && k < kKeyCount ? kDefs[k].name : nullptr; }
int default_value(Key k) { return k >= 0 && k < kKeyCount ? kDefs[k].def : 0; }

const char* value_name(Key k, int v) {
    const char* const* names = nullptr;
    const int count = value_count(k, &names);
    return v >= 0 && v < count ? names[v] : nullptr;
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

namespace {
constexpr int kResLines[] = {720, 1080, 1440, 2160};
constexpr int kResCount = int(sizeof kResLines / sizeof kResLines[0]);
}

int resolution_step() {
    const int h = get(kRenderHeight), lines = h ? h : 720 * get(kRenderScale);
    int best = 0;
    for (int i = 1; i < kResCount; ++i)
        if (std::abs(kResLines[i] - lines) < std::abs(kResLines[best] - lines)) best = i;
    return best;
}

void set_resolution_step(int step) {
    if (step < 0 || step >= kResCount) return;
    if (kResLines[step] == 1080) {
        set(kRenderHeight, 1080);
        window::set_window_size(1920, 1080);
    } else {
        set(kRenderHeight, 0);
        set(kRenderScale, kResLines[step] / 720);
    }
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
