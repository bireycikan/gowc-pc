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
    kShowFps,
    kRenderHeight,
    kCameraFov,
    kCameraDistance,
    kPhotoMode,
    kControlPreset,
    kCustomButtons,
    kCustomFlags,
    kVibrationStrength,
    kKeyCount
};

int get(Key k);
inline bool fps_unlocked() { return get(kUnlockedFps) != 0; }
inline float render_scale() { const int h = get(kRenderHeight); return h ? float(h) / 720.0f : float(get(kRenderScale)); }
inline unsigned render_scale_gen() { const int h = get(kRenderHeight); return h ? 0x10000u + unsigned(h) : unsigned(get(kRenderScale)); }
void set(Key k, int v);
void save_now();

inline int menu_value(Key k, int v) { return k == kRenderScale ? v - 1 : v; }
inline int from_menu(Key k, int v) { return k == kRenderScale ? v + 1 : v; }

int menu_var(const char* name);

const char* value_name(Key k, int v);
const char* key_name(Key k);
int default_value(Key k);

}
