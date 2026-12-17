#pragma once
#include <cstdint>
#include <cstring>
#include <string>

namespace gowc::platform::ui {

struct Canvas {
    uint32_t* px = nullptr;
    int w = 0, h = 0, stride = 0;
    uint64_t* sig = nullptr;
};

inline void sig_mix(Canvas& c, uint64_t v) {
    uint64_t h = (*c.sig ^ v) * 0x9e3779b97f4a7c15ull;
    *c.sig = h ^ (h >> 29);
}
inline void sig_mix(Canvas& c, float v) {
    uint32_t u;
    std::memcpy(&u, &v, 4);
    sig_mix(c, uint64_t(uint64_t(u) | UINT64_C(0x100000000)));
}
inline void sig_mix(Canvas& c, const char* s) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (; s && *s; ++s) h = (h ^ uint8_t(*s)) * 0x100000001b3ull;
    sig_mix(c, h);
}

struct Rgba { float r, g, b, a; };

void clear(Canvas& c);
void fill(Canvas& c, float x0, float y0, float x1, float y1, Rgba col);
void panel(Canvas& c, float x0, float y0, float x1, float y1, float alpha = 1.0f);
void rule(Canvas& c, float x0, float x1, float y, float alpha = 1.0f);

enum TextStyle {
    kTitle,
    kItem,
    kSelected,
    kGold,
    kDim,
};
void image(Canvas& c, float x0, float y0, float x1, float y1, const uint32_t* src, int sw, int sh, float alpha,
           uint64_t key, float grey = 0.0f);

float text(Canvas& c, float x, float y, const char* s, float px, TextStyle st, int align = 0, float alpha = 1.0f);
float text_width(const char* s, float px);

void pad_icon(Canvas& c, float cx, float cy, float h, uint8_t input, float alpha = 1.0f);
void key_icon(Canvas& c, float cx, float cy, float h, const char* label, float alpha = 1.0f);
float key_icon_width(const char* label, float h);
void action_icon(Canvas& c, float cx, float cy, float h, int action, int set, float alpha = 1.0f, bool compact = false,
                 const float* tint = nullptr);
float action_icon_width(int action, int set, float h, bool compact = false);

namespace atlas {
constexpr int kPage = 2048;
constexpr int kMaxPages = 6;
struct Sprite {
    int page = -1, x = 0, y = 0, w = 0, h = 0;
    float cx = 0, cy = 0;
    float width = 0;
    int hpx = 0;
};
using UploadFn = void (*)(void* ctx, int page, int x, int y, int w, int h, const uint32_t* px);
void take_uploads(UploadFn fn, void* ctx);
bool find(int action, int set, float h, bool compact, Sprite& s, float& scale);
}

}
