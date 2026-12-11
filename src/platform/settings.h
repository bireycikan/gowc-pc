#pragma once

namespace gowc::platform::settings {

enum Key {
    kFullscreen,
    kTextureFilter,
    kVibration,
    kBackgroundAudio,
    kWindowWidth,
    kWindowHeight,
    kUnlockedFps,
    kMaxFps,
    kRenderScale,
    kVSync,
    kAntiAliasing,
    kUpscaler,
    kUpscaleMode,
    kSharpness,
    kKeyCount
};

int get(Key k);
inline bool fps_unlocked() { return get(kUnlockedFps) != 0; }
void set(Key k, int v);
void save_now();

inline int menu_value(Key k, int v) { return k == kRenderScale ? v - 1 : v; }
inline int from_menu(Key k, int v) { return k == kRenderScale ? v + 1 : v; }

int menu_var(const char* name);

const char* value_name(Key k, int v);

}
