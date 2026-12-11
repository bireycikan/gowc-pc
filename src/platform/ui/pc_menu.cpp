#include "platform/ui/pc_menu.h"

#include <windows.h>

#include <atomic>
#include <mutex>

#include "platform/window/window.h"

namespace gowc::platform::pc_menu {
namespace {

namespace bd = gowc::platform::bindings;

struct State {
    bool open = false;
    bool guard = false;
};
std::mutex g_lock;
State g;
std::atomic<bool> g_enabled{true};

bool menu_key_down(bool focused) { return focused && (GetAsyncKeyState(VK_F1) & 0x8000) != 0; }

bool any_pad_down(const bd::RawPad* p) {
    if (!p) return false;
    for (uint8_t i = 1; i < bd::kPadInputCount; ++i)
        if (bd::pad_value(*p, i) > 0.3f) return true;
    return false;
}

struct Nav { bool ok, back, menu; };

Nav read_nav(const bd::RawPad* p, bool focused) {
    Nav n{};
    n.menu = menu_key_down(focused);
    if (p) {
        n.ok = bd::pad_value(*p, bd::kPadA) > 0.5f;
        n.back = bd::pad_value(*p, bd::kPadB) > 0.5f;
    }
    return n;
}

struct Edges {
    Nav was{};
    Nav step(const Nav& n) {
        Nav e{};
        e.ok = n.ok && !was.ok;
        e.back = n.back && !was.back;
        e.menu = n.menu && !was.menu;
        was = n;
        return e;
    }
} g_edges;

void close_menu() {
    g.open = false;
    g.guard = true;
}

void run(const bd::RawPad* p, bool focused) {
    const Nav e = g_edges.step(read_nav(p, focused));
    if (e.ok) {
        close_menu();
        window::close();
    } else if (e.back || e.menu) {
        close_menu();
    }
}

}

void open() {
    std::lock_guard lk(g_lock);
    if (g.open || !g_enabled.load()) return;
    g.open = true;
    g_edges = Edges{};
    g_edges.was.ok = g_edges.was.back = g_edges.was.menu = true;
}

void disable() {
    std::lock_guard lk(g_lock);
    g_enabled = false;
    g.open = false;
}

bool is_open() {
    std::lock_guard lk(g_lock);
    return g.open;
}

bool poll(const bd::RawPad* pad, bool focused) {
    static bool menu_was = false;
    const bool menu_now = menu_key_down(focused);
    const bool menu_edge = menu_now && !menu_was;
    menu_was = menu_now;
    std::unique_lock lk(g_lock);
    if (!g.open) {
        if (g.guard) {
            if (menu_now || any_pad_down(pad)) return true;
            g.guard = false;
        }
        if (!menu_edge) return false;
        lk.unlock();
        open();
        return true;
    }
    run(pad, focused);
    return true;
}

uint64_t content_key() {
    std::lock_guard lk(g_lock);
    return g.open ? 1 : 0;
}

void draw(ui::Canvas& c) {
    {
        std::lock_guard lk(g_lock);
        if (!g.open) return;
    }
    using namespace ui;
    const float k = float(c.h) / 720.0f;
    const float cx = float(c.w) * 0.5f;
    fill(c, 0, 0, float(c.w), float(c.h), Rgba{0, 0, 0, 0.55f});
    const float x0 = cx - 260 * k, x1 = cx + 260 * k, y0 = 280 * k, y1 = 440 * k;
    panel(c, x0, y0, x1, y1);
    const float row_h = 41 * k, y = 330 * k;
    fill(c, x0 + 30 * k, y - row_h * 0.46f, x1 - 30 * k, y + row_h * 0.46f, Rgba{0.86f, 0.68f, 0.34f, 0.10f});
    text(c, cx, y, "Quit", 26 * k, kSelected, 1);
    rule(c, x0 + 60 * k, x1 - 60 * k, 374 * k);
    const float hy = 404 * k, ih = 26 * k;
    float x = x0 + 70 * k;
    auto hint = [&](uint8_t padin, const char* what) {
        pad_icon(c, x + ih * 0.5f, hy, ih, padin);
        x += ih + 8 * k;
        x += text(c, x, hy, what, 16 * k, kTitle, 0) + 28 * k;
    };
    if (bd::icon_set() == 3) {
        text(c, x, hy, "Cross = Quit    Circle = Back", 16 * k, kTitle, 0);
    } else {
        hint(bd::kPadA, "Quit");
        hint(bd::kPadB, "Back");
    }
    text(c, x1 - 70 * k, hy, "F1 closes", 16 * k, kDim, 2);
}

}
