#include "platform/ui/pc_overlay.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

#include "platform/input/input_bindings.h"
#include "platform/ui/pc_menu.h"
#include "platform/ui/pc_ui.h"

namespace gowc::platform::overlay {
namespace {

struct Icon {
    int action;
    float x0, y0, x1, y1, alpha;
    bool solid;
    float tint[3];
    char text[48];
};
constexpr int kMax = 256;
std::mutex g_lock;
Icon g_building[kMax], g_shown[kMax];
int g_nbuilding = 0, g_nshown = 0;
unsigned g_serial = 0;
int g_stat_icons = 0, g_stat_maxpx = 0;

Icon g_draw[kMax];
int g_ndraw = 0;
const bool g_icons_cpu = [] { const char* e = std::getenv("GOWC_ICONS_CPU"); return e && *e && *e != '0'; }();

void take_shown() {
    std::lock_guard lk(g_lock);
    g_ndraw = g_nshown;
    std::memcpy(g_draw, g_shown, sizeof(Icon) * size_t(g_nshown));
}

}

void add_icon(int action, float x0, float y0, float x1, float y1, float alpha, bool solid, float r, float g, float b) {
    if (alpha <= 0.004f || x1 <= x0 || y1 <= y0) return;
    if (x1 < 0 || y1 < 0 || x0 > 1 || y0 > 1) return;
    std::lock_guard lk(g_lock);
    if (g_nbuilding < kMax) g_building[g_nbuilding++] = {action, x0, y0, x1, y1, alpha, solid, {r, g, b}, {}};
}

void add_text(const char* s, float x, float y, float cap, float alpha) {
    if (alpha <= 0.004f || !s) return;
    std::lock_guard lk(g_lock);
    if (g_nbuilding >= kMax) return;
    Icon& i = g_building[g_nbuilding++];
    i = {-100, x, y, x, y + cap, alpha, false, {1.0f, 1.0f, 1.0f}, {}};
    std::snprintf(i.text, sizeof i.text, "%s", s);
}

unsigned frame_serial() {
    std::lock_guard lk(g_lock);
    return g_serial;
}

void darken_added(float k) {
    std::lock_guard lk(g_lock);
    for (int n = 0; n < g_nbuilding; ++n)
        for (float& t : g_building[n].tint) t *= k;
}

void frame_done() {
    {
        std::lock_guard lk(g_lock);
        std::memcpy(g_shown, g_building, sizeof(Icon) * size_t(g_nbuilding));
        g_nshown = g_nbuilding;
        g_nbuilding = 0;
        ++g_serial;
    }
    static const long open_at = [] { const char* e = std::getenv("GOWC_PCMENU_AT"); return e ? std::atol(e) : -1L; }();
    static long frames = 0;
    if (open_at >= 0 && frames++ == open_at) pc_menu::open();
}

static_assert(kAtlasPage == ui::atlas::kPage && kAtlasPages == ui::atlas::kMaxPages);
void atlas_uploads(UploadFn fn, void* ctx) { ui::atlas::take_uploads(fn, ctx); }

int icon_quads(int w, int h, Quad* out, int max) {
    take_shown();
    g_stat_icons = g_ndraw;
    g_stat_maxpx = 0;
    if (pc_menu::is_open() || g_icons_cpu) return 0;
    const int set = bindings::icon_set();
    int n = 0;
    for (int k = 0; k < g_ndraw; ++k) {
        const Icon& i = g_draw[k];
        if (i.action == -100) continue;
        const float bx0 = i.x0 * w, by0 = i.y0 * h, bx1 = i.x1 * w, by1 = i.y1 * h;
        const float bw = bx1 - bx0, bh = by1 - by0;
        float cx = (bx0 + bx1) * 0.5f;
        const float cy = (by0 + by1) * 0.5f;
        const float ih = std::min(bh * 1.22f, bw);
        if (ih < 6.0f || ih > float(h) * 0.3f) continue;
        g_stat_maxpx = std::max(g_stat_maxpx, int(ih + 0.5f));
        ui::atlas::Sprite s;
        float scale = 1.0f;
        if (!ui::atlas::find(i.action, set, ih, false, s, scale)) continue;
        float iw = s.width * scale;
        if (iw > bw * 1.08f) {
            if (!ui::atlas::find(i.action, set, ih, true, s, scale)) continue;
            iw = s.width * scale;
        }
        if (iw > bw) cx += (iw - bw) * 0.3f;
        if (i.solid && n < max) {
            Quad& q = out[n++];
            q = Quad{};
            q.x0 = bx0;
            q.y0 = by0;
            q.x1 = bx1;
            q.y1 = by1;
            q.a = i.alpha;
            q.solid = true;
        }
        if (n >= max) break;
        Quad& q = out[n++];
        if (scale == 1.0f) {
            q.x0 = float(std::lround(cx - s.cx));
            q.y0 = float(std::lround(cy - s.cy));
        } else {
            q.x0 = cx - s.cx * scale;
            q.y0 = cy - s.cy * scale;
        }
        q.x1 = q.x0 + float(s.w) * scale;
        q.y1 = q.y0 + float(s.h) * scale;
        q.u0 = float(s.x);
        q.v0 = float(s.y);
        q.u1 = float(s.x + s.w);
        q.v1 = float(s.y + s.h);
        q.r = std::clamp(i.tint[0], 0.0f, 1.0f);
        q.g = std::clamp(i.tint[1], 0.0f, 1.0f);
        q.b = std::clamp(i.tint[2], 0.0f, 1.0f);
        q.a = std::clamp(i.alpha, 0.0f, 1.0f);
        q.texels = 1.0f / scale;
        q.page = s.page;
        q.solid = false;
    }
    return n;
}

Compose compose(uint32_t* px, int w, int h, int stride) {
    static bool menu_drawn = false;
    static uint64_t menu_key = 0;
    static int menu_w = 0, menu_h = 0;
    const bool menu = pc_menu::is_open();
    if (menu) {
        const uint64_t key = pc_menu::content_key();
        if (menu_drawn && key == menu_key && w == menu_w && h == menu_h) return kComposeUnchanged;
        menu_drawn = true;
        menu_key = key;
        menu_w = w;
        menu_h = h;
    } else {
        menu_drawn = false;
    }
    bool texts = false;
    for (int k = 0; k < g_ndraw && !texts; ++k) texts = g_draw[k].action == -100 || g_icons_cpu;
    if (!texts && !menu) return kComposeNone;
    ui::Canvas c{px, w, h, stride};
    ui::clear(c);
    const int set = bindings::icon_set();
    if (!menu)
        for (int k = 0; k < g_ndraw; ++k) {
            const Icon& i = g_draw[k];
            if (i.action == -100) {
                ui::text(c, i.x0 * w, i.y0 * h, i.text, (i.y1 - i.y0) * h, ui::kSelected, 0, i.alpha);
                continue;
            }
            if (!g_icons_cpu) continue;
            const float bx0 = i.x0 * w, by0 = i.y0 * h, bx1 = i.x1 * w, by1 = i.y1 * h;
            const float bw = bx1 - bx0, bh = by1 - by0;
            float cx = (bx0 + bx1) * 0.5f;
            const float cy = (by0 + by1) * 0.5f;
            const float ih = std::min(bh * 1.22f, bw);
            if (ih < 6.0f || ih > float(h) * 0.3f) continue;
            g_stat_maxpx = std::max(g_stat_maxpx, int(ih + 0.5f));
            bool compact = false;
            float iw = ui::action_icon_width(i.action, set, ih);
            if (iw > bw * 1.08f) {
                compact = true;
                iw = ui::action_icon_width(i.action, set, ih, true);
            }
            if (iw > bw) cx += (iw - bw) * 0.3f;
            if (i.solid) ui::fill(c, bx0, by0, bx1, by1, ui::Rgba{0.0f, 0.0f, 0.0f, i.alpha});
            ui::action_icon(c, cx, cy, ih, i.action, set, i.alpha, compact, i.tint);
        }
    if (menu) pc_menu::draw(c);
    return kComposeDrawn;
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
    std::fprintf(f, "%lu %.3f %.3f %d %d\n", ++n, dt, overlay_ms, g_stat_icons, g_stat_maxpx);
    if (n % 30 == 0) std::fflush(f);
}

}
