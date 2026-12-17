#pragma once
#include <cstdint>

namespace gowc::platform::overlay {

void frame_done();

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
int compose(uint32_t* px, int w, int h, int stride, bool redraw);
void frame_timing(double overlay_ms);

}
