#pragma once
#include <cstdint>

namespace gowc::platform::overlay {

void add_icon(int action, float x0, float y0, float x1, float y1, float alpha, bool solid = false, float r = 1.0f,
              float g = 1.0f, float b = 1.0f);
void add_text(const char* s, float x, float y, float cap, float alpha);
void frame_done();
unsigned frame_serial();
void darken_added(float k);

constexpr int kAtlasPage = 2048, kAtlasPages = 6;
using UploadFn = void (*)(void* ctx, int page, int x, int y, int w, int h, const uint32_t* px);
void atlas_uploads(UploadFn fn, void* ctx);
struct Quad {
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    float u0 = 0, v0 = 0, u1 = 0, v1 = 0;
    float r = 1, g = 1, b = 1, a = 1;
    float texels = 1;
    int page = 0;
    bool solid = false;
};
int icon_quads(int w, int h, Quad* out, int max);
enum Compose { kComposeNone, kComposeDrawn, kComposeUnchanged };
Compose compose(uint32_t* px, int w, int h, int stride);
void frame_timing(double overlay_ms);

}
