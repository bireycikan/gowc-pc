#include "platform/window/window.h"

#include <windows.h>

#include <atomic>
#include <cstdlib>
#include <cwchar>
#include <mutex>
#include <thread>

#include "gowc/arena.h"
#include "platform/exit_trace.h"
#include "platform/settings.h"

namespace gowc::platform::window {
namespace {

constexpr wchar_t kTitle[] = L"God of War Collection PC";
constexpr UINT WM_GOWC_TITLE = WM_APP + 1;
constexpr UINT WM_GOWC_FULLSCREEN = WM_APP + 2;
constexpr UINT WM_GOWC_SIZE = WM_APP + 3;

std::atomic<HWND> g_hwnd{nullptr};
std::atomic<bool> g_failed{false}, g_fullscreen{false}, g_focus{false};
std::mutex g_create_lock, g_title_lock;
wchar_t g_status[160] = L"";
RECT g_saved_rect{};
LONG_PTR g_saved_style = 0;
std::atomic<MessageHook> g_hooks[8];
std::atomic<void (*)()> g_close{nullptr};

void apply_title(HWND h) {
    wchar_t t[256];
    {
        std::lock_guard lk(g_title_lock);
        if (g_status[0]) std::swprintf(t, 256, L"%ls | %ls", kTitle, g_status);
        else std::swprintf(t, 256, L"%ls", kTitle);
    }
    SetWindowTextW(h, t);
}

void apply_fullscreen(HWND h, bool on) {
    if (on == g_fullscreen.load()) return;
    if (on) {
        GetWindowRect(h, &g_saved_rect);
        g_saved_style = GetWindowLongPtrW(h, GWL_STYLE);
        HMONITOR mon = MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{sizeof mi};
        GetMonitorInfoW(mon, &mi);
        SetWindowLongPtrW(h, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(h, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                     mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_FRAMECHANGED | SWP_NOOWNERZORDER);
    } else {
        SetWindowLongPtrW(h, GWL_STYLE, g_saved_style ? g_saved_style : (WS_OVERLAPPEDWINDOW | WS_VISIBLE));
        SetWindowPos(h, nullptr, g_saved_rect.left, g_saved_rect.top, g_saved_rect.right - g_saved_rect.left,
                     g_saved_rect.bottom - g_saved_rect.top, SWP_FRAMECHANGED | SWP_NOZORDER | SWP_NOOWNERZORDER);
    }
    g_fullscreen = on;
}

struct FittedSize {
    LONG width, height;
    RECT work;
};

FittedSize fit_on_monitor(HMONITOR monitor, DWORD style, uint32_t w, uint32_t h) {
    MONITORINFO mi{sizeof mi};
    GetMonitorInfoW(monitor, &mi);
    const RECT& work = mi.rcWork;
    RECT frame{0, 0, 0, 0};
    AdjustWindowRect(&frame, style, FALSE);
    const double max_w = double((work.right - work.left) - (frame.right - frame.left));
    const double max_h = double((work.bottom - work.top) - (frame.bottom - frame.top));
    double k = 1.0;
    if (double(w) > max_w) k = max_w / double(w);
    if (double(h) * k > max_h) k = max_h / double(h);
    return {LONG(double(w) * k), LONG(double(h) * k), work};
}

void apply_size(HWND h, uint32_t w, uint32_t h_) {
    const LONG style = LONG(g_fullscreen.load() && g_saved_style ? g_saved_style : GetWindowLongPtrW(h, GWL_STYLE));
    const FittedSize fitted = fit_on_monitor(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), DWORD(style), w, h_);
    const RECT& work = fitted.work;
    const LONG cw = fitted.width, ch = fitted.height;
    RECT r{0, 0, cw, ch};
    AdjustWindowRect(&r, DWORD(style), FALSE);
    const LONG ww = r.right - r.left, wh = r.bottom - r.top;
    const LONG x = work.left + ((work.right - work.left) - ww) / 2, y = work.top + ((work.bottom - work.top) - wh) / 2;
    if (g_fullscreen.load()) g_saved_rect = RECT{x, y, x + ww, y + wh};
    else SetWindowPos(h, nullptr, x, y, ww, wh, SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
    settings::set(settings::kWindowWidth, int(cw));
    settings::set(settings::kWindowHeight, int(ch));
}

LRESULT CALLBACK wndproc(HWND h, UINT m, WPARAM w, LPARAM l) {
    for (auto& slot : g_hooks) {
        MessageHook hook = slot.load();
        if (!hook) break;
        intptr_t r = 0;
        if (hook(h, m, w, l, &r)) return r;
    }
    switch (m) {
    case WM_CLOSE:
        if (auto c = g_close.load()) {
            c();
        } else {
            exit_trace::note("window closed (WM_CLOSE), exit code 0");
            ExitProcess(0);
        }
        return 0;
    case WM_GOWC_TITLE:
        apply_title(h);
        return 0;
    case WM_GOWC_FULLSCREEN:
        apply_fullscreen(h, w != 0);
        return 0;
    case WM_GOWC_SIZE:
        apply_size(h, uint32_t(w), uint32_t(l));
        return 0;
    case WM_SYSKEYDOWN:
        if (w == VK_RETURN && (l & (1 << 29)) && !(l & (1 << 30))) {
            apply_fullscreen(h, !g_fullscreen.load());
            settings::set(settings::kFullscreen, g_fullscreen.load() ? 1 : 0);
            return 0;
        }
        break;
    case WM_SYSCHAR:
        if (w == VK_RETURN) return 0;
        break;
    case WM_KEYDOWN:
        if (w == VK_F11 && !(l & (1 << 30))) {
            apply_fullscreen(h, !g_fullscreen.load());
            settings::set(settings::kFullscreen, g_fullscreen.load() ? 1 : 0);
            return 0;
        }
        break;
    case WM_SETFOCUS:
        g_focus = true;
        break;
    case WM_KILLFOCUS:
        g_focus = false;
        break;
    case WM_ERASEBKGND:
        return 1;
    }
    return DefWindowProcW(h, m, w, l);
}

void window_thread(uint32_t width, uint32_t height) {
    SetThreadDescription(GetCurrentThread(), L"gowc window");
    using SetDpiCtx = BOOL(WINAPI*)(HANDLE);
    if (auto set_ctx = reinterpret_cast<SetDpiCtx>(reinterpret_cast<void*>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetProcessDpiAwarenessContext"))))
        set_ctx(reinterpret_cast<HANDLE>(LONG_PTR(-4)));
    WNDCLASSEXW wc{sizeof wc};
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = wndproc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    wc.hIcon = LoadIconW(wc.hInstance, MAKEINTRESOURCEW(1));
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszClassName = L"GowcPcWindow";
    RegisterClassExW(&wc);
    RECT r{0, 0, LONG(width), LONG(height)};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    const char* na = std::getenv("GOWC_NOACTIVATE");
    const bool no_activate = na && *na && *na != '0';
    int wx = CW_USEDEFAULT, wy = CW_USEDEFAULT;
    if (const char* om = std::getenv("GOWC_OTHER_MONITOR"); om && *om && *om != '0') {
        RECT work{};
        bool found = false;
        struct Pick { RECT* work; bool* found; } pick{&work, &found};
        EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR m, HDC, LPRECT, LPARAM lp) -> BOOL {
            MONITORINFO mi{sizeof mi};
            auto* pk = reinterpret_cast<Pick*>(lp);
            if (!GetMonitorInfoW(m, &mi) || (mi.dwFlags & MONITORINFOF_PRIMARY)) return TRUE;
            *pk->work = mi.rcWork;
            *pk->found = true;
            return FALSE;
        }, reinterpret_cast<LPARAM>(&pick));
        if (found) {
            wx = work.left + 16;
            wy = work.top + 16;
        }
    }
    HWND h = CreateWindowExW(no_activate ? WS_EX_NOACTIVATE : 0, wc.lpszClassName, kTitle,
                             no_activate ? WS_OVERLAPPEDWINDOW : (WS_OVERLAPPEDWINDOW | WS_VISIBLE), wx, wy,
                             r.right - r.left, r.bottom - r.top, nullptr, nullptr, wc.hInstance, nullptr);
    if (!h) {
        gowc::log("[window] CreateWindowEx failed (%lu)\n", GetLastError());
        g_failed = true;
        return;
    }
    if (no_activate) ShowWindow(h, SW_SHOWNOACTIVATE);
    if (settings::get(settings::kFullscreen)) apply_fullscreen(h, true);
    g_focus = GetForegroundWindow() == h;
    g_hwnd = h;
    gowc::log("[window] created %ux%u\n", width, height);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

bool headless_env() {
    const char* e = std::getenv("GOWC_HEADLESS");
    return e && *e && *e != '0';
}

}

bool create(uint32_t width, uint32_t height) {
    std::lock_guard lk(g_create_lock);
    if (g_hwnd.load()) return true;
    if (headless_env() || g_failed.load()) return false;
    if (width == 1280 && height == 720) {
        width = uint32_t(settings::get(settings::kWindowWidth));
        height = uint32_t(settings::get(settings::kWindowHeight));
    }
    std::thread(window_thread, width, height).detach();
    while (!g_hwnd.load() && !g_failed.load()) Sleep(1);
    return g_hwnd.load() != nullptr;
}

bool exists() { return g_hwnd.load() != nullptr; }
void* hwnd() { return g_hwnd.load(); }

void client_size(uint32_t& width, uint32_t& height) {
    RECT rc{};
    if (HWND h = g_hwnd.load()) GetClientRect(h, &rc);
    width = rc.right > 0 ? uint32_t(rc.right) : 1;
    height = rc.bottom > 0 ? uint32_t(rc.bottom) : 1;
}

bool fullscreen() { return g_fullscreen.load(); }

void set_fullscreen(bool on) {
    if (HWND h = g_hwnd.load()) PostMessageW(h, WM_GOWC_FULLSCREEN, on ? 1 : 0, 0);
}

void fitted_window_size(void* near_window, uint32_t& width, uint32_t& height) {
    const HMONITOR monitor = MonitorFromWindow(HWND(near_window), MONITOR_DEFAULTTOPRIMARY);
    const FittedSize fitted = fit_on_monitor(monitor, WS_OVERLAPPEDWINDOW, width, height);
    width = uint32_t(fitted.width);
    height = uint32_t(fitted.height);
}

void set_window_size(uint32_t width, uint32_t height) {
    if (HWND h = g_hwnd.load()) PostMessageW(h, WM_GOWC_SIZE, WPARAM(width), LPARAM(height));
}

void close() {
    if (HWND h = g_hwnd.load()) PostMessageW(h, WM_CLOSE, 0, 0);
}

bool has_focus() { return g_focus.load(); }

void set_status(const wchar_t* status) {
    {
        std::lock_guard lk(g_title_lock);
        std::swprintf(g_status, 160, L"%ls", status ? status : L"");
    }
    if (HWND h = g_hwnd.load()) PostMessageW(h, WM_GOWC_TITLE, 0, 0);
}

void add_message_hook(MessageHook hook) {
    for (auto& slot : g_hooks) {
        MessageHook expected = nullptr;
        if (slot.compare_exchange_strong(expected, hook)) return;
    }
    gowc::log("[window] too many message hooks\n");
}

void set_close_handler(void (*handler)()) { g_close = handler; }

}
