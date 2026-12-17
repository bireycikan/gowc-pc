#include "platform/pc_overlay.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "platform/pc_ui.h"
#include "platform/settings.h"
#include "platform/trophies.h"

namespace gowc::platform::overlay {
namespace {

int fps_quads(int h, Quad* out, int max) {
    using clock = std::chrono::steady_clock;
    static clock::time_point t0 = clock::now();
    static int frames = 0, shown = 0;
    ++frames;
    const double ms = std::chrono::duration<double, std::milli>(clock::now() - t0).count();
    if (ms >= 500.0) {
        shown = int(std::lround(frames * 1000.0 / ms));
        frames = 0;
        t0 = clock::now();
    }
    if (!settings::get(settings::kShowFps) || max <= 0) return 0;
    char digits[8];
    const int nd = std::snprintf(digits, sizeof digits, "%d", std::clamp(shown, 0, 9999));
    const float dh = std::max(12.0f, std::round(float(h) * 0.028f)), dw = std::round(dh * 0.5f), t = std::max(2.0f, std::round(dh / 8.0f));
    const float gap = std::round(dh * 0.25f), pad = std::round(dh * 0.35f);
    const float x0 = std::round(dh * 0.5f), y0 = std::round(dh * 0.5f);
    int n = 0;
    auto box = [&](float ax, float ay, float bx, float by, float r, float g, float b, float a) {
        if (n >= max) return;
        Quad& q = out[n++];
        q = Quad{};
        q.x0 = ax, q.y0 = ay, q.x1 = bx, q.y1 = by;
        q.r = r, q.g = g, q.b = b, q.a = a;
        q.solid = true;
    };
    box(x0 - pad, y0 - pad, x0 + nd * dw + (nd - 1) * gap + pad, y0 + dh + pad, 0.0f, 0.0f, 0.0f, 0.6f);
    static const unsigned char kSeg[10] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};
    for (int k = 0; k < nd; ++k) {
        const unsigned m = kSeg[digits[k] - '0'];
        const float x = x0 + k * (dw + gap), y = y0, mid = y + std::round((dh - t) * 0.5f);
        const float r = 1.0f, g = 0.92f, b = 0.55f, a = 1.0f;
        if (m & 0x01) box(x, y, x + dw, y + t, r, g, b, a);
        if (m & 0x02) box(x + dw - t, y, x + dw, mid + t, r, g, b, a);
        if (m & 0x04) box(x + dw - t, mid, x + dw, y + dh, r, g, b, a);
        if (m & 0x08) box(x, y + dh - t, x + dw, y + dh, r, g, b, a);
        if (m & 0x10) box(x, mid, x + t, y + dh, r, g, b, a);
        if (m & 0x20) box(x, y, x + t, mid + t, r, g, b, a);
        if (m & 0x40) box(x, mid, x + dw, mid + t, r, g, b, a);
    }
    return n;
}
}

void frame_done() {}

void atlas_uploads(UploadFn, void*) {}

int icon_quads(int, int h, Quad* out, int max) { return fps_quads(h, out, max); }

int compose(uint32_t* px, int w, int h, int stride, bool redraw) {
    static uint64_t last_sig = 0;
    static bool have_last = false;
    if (!trophies::popup_tick()) {
        have_last = false;
        return 0;
    }
    uint64_t sig = 0x6a09e667f3bcc908ull ^ (uint64_t(uint32_t(w)) << 32 | uint32_t(h));
    ui::Canvas probe{nullptr, w, h, stride, &sig};
    ui::clear(probe);
    trophies::draw_popup(probe);
    if (have_last && !redraw && sig == last_sig) return 2;
    ui::Canvas c{px, w, h, stride};
    ui::clear(c);
    trophies::draw_popup(c);
    last_sig = sig;
    have_last = true;
    return 1;
}

void frame_timing(double overlay_ms) {
    static FILE* f = [] {
        const char* e = std::getenv("GOWC_FRAMETIME");
        FILE* fp = e && *e ? std::fopen(e, "w") : nullptr;
        if (fp) std::setvbuf(fp, nullptr, _IOFBF, 1 << 16);
        return fp;
    }();
    if (!f) return;
    static auto last = std::chrono::steady_clock::now();
    static unsigned long n = 0;
    const auto now = std::chrono::steady_clock::now();
    const double dt = std::chrono::duration<double, std::milli>(now - last).count();
    last = now;
    std::fprintf(f, "%lu %.3f %.3f\n", ++n, dt, overlay_ms);
    if (n % 30 == 0) std::fflush(f);
}


}
