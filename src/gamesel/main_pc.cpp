// PC: Square changes the game copy: the copy dialogs, then the launcher starts again with the new one
// PC: Select installs a newer release when there is one (gamesel/updater.h)
// PC: PC Settings has one more row here, Add to Steam (gamesel/steam_shortcut.h)
#include <windows.h>
#include <mmsystem.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "gamesel/settings_item.h"
#include "gamesel/steam_shortcut.h"
#include "gamesel/updater.h"
#include "gowc/arena.h"
#include "platform/game_copy.h"
#include "platform/harness/harness.h"
#include "platform/input_bindings.h"
#include "platform/pc_menu.h"
#include "platform/pc_overlay.h"
#include "platform/pc_ui.h"
#include "platform/window.h"
#include "sdk/gcm_inline.h"
#include "sdk/libc.h"
#include "sdk/ps3_api.h"

namespace {

constexpr u32 kW = 1280, kH = 720, kPitch = kW * 4;
constexpr const char* kData = "/dev_bdvd/PS3_GAME/USRDIR/data/";

bool read_file(const std::string& ps3_path, std::vector<u8>& out) {
    CellFsStat st{};
    if (cellFsStat(ps3_path.c_str(), &st) != 0) return false;
    const u32 size = u32(st.st_size_lo);
    be<s32> fd;
    if (cellFsOpen(ps3_path.c_str(), 0, &fd, nullptr, 0) != 0) return false;
    out.resize(size);
    be<u64> got;
    const s32 r = cellFsRead(fd, out.data(), size, &got);
    cellFsClose(fd);
    return r == 0 && u64(got) == size;
}

struct Image {
    std::vector<u8> texels;
};

bool load_gtf(const char* name, Image& img) {
    std::vector<u8> f;
    if (!read_file(std::string(kData) + name, f) || f.size() < 0x30) return false;
    auto u16be = [&](size_t o) { return u32(f[o] << 8 | f[o + 1]); };
    auto u32be = [&](size_t o) { return u32(f[o]) << 24 | u32(f[o + 1]) << 16 | u32(f[o + 2]) << 8 | f[o + 3]; };
    const u32 off = u32be(0x10), fmt = f[0x18], w = u16be(0x20), h = u16be(0x22), pitch = u32be(0x28);
    if (fmt != 0xa5 || w != kW || h != kH || pitch != kPitch || f.size() < off + size_t(kPitch) * kH) {
        std::fprintf(stderr, "gamesel: %s: unexpected texture (format %02x %ux%u pitch %u)\n", name, fmt, w, h, pitch);
        return false;
    }
    img.texels.assign(f.begin() + off, f.begin() + off + size_t(kPitch) * kH);
    return true;
}

constexpr float kAlmostMinusOne = -0.99999988f;
constexpr float kTiny = 1.1920929e-7f;

struct Menu {
    int index = 0;
    float item_alpha[4] = {1, 0, 0, 0};
    float black = kAlmostMinusOne;       // +0x328
    float leave = 0;                     // +0x32c
    float overlay = 0;                   // +0x330
    bool stick_up = false, stick_down = false, dpad_up = false, dpad_down = false;   // +0x324
    bool lx_left = false, lx_right = false, dpad_left = false, dpad_right = false;   // PC: left/right too
    bool quit = false;                   // +0x344
    int launch = -1;
    bool change_copy = false;            // PC: square: choose another game copy
    bool do_update = false;              // PC: select: install the newer release
};

struct Input {
    float ly = 0, lx = 0;
    bool up = false, down = false, left = false, right = false;
    bool cross = false, circle = false, quit_key = false;
    bool controls = false;                                  // PC: triangle: the CONTROLS screen
    bool copy = false;                                      // PC: square: change the game copy
    bool update = false;                                    // PC: select: update the port
};

bool edge(bool now, bool& was) {
    const bool e = now && !was;
    was = now;
    return e;
}

void update(Menu& m, const Input& in) {
    if (m.overlay == 1.0f) {
        if (in.circle) m.overlay = kAlmostMinusOne;
    } else if (m.overlay == 0 && m.black == 0 && m.leave == 0) {
        int dir = 0;
        if (edge(in.ly < -0.5f, m.stick_up)) dir = -1;
        if (edge(in.ly > 0.5f, m.stick_down)) dir = 1;
        if (edge(in.up, m.dpad_up)) dir = -1;
        if (edge(in.down, m.dpad_down)) dir = 1;
        // PC: left / right move too, the PS3 menu reads up / down only
        if (edge(in.lx < -0.5f, m.lx_left)) dir = -1;
        if (edge(in.lx > 0.5f, m.lx_right)) dir = 1;
        if (edge(in.left, m.dpad_left)) dir = -1;
        if (edge(in.right, m.dpad_right)) dir = 1;
        if (dir) m.index = (m.index + dir + 4) % 4;
        if (in.controls) {
            gowc::platform::pc_menu::open(gowc::platform::pc_menu::kBindings);   // PC: the CONTROLS screen: the bindings
        } else if (in.copy) {
            m.change_copy = true;              // PC: the game-copy dialogs (main loop)
        } else if (in.update) {
            m.do_update = true;                // PC: the update, when there is one (main loop)
        } else if (in.cross) {
            if (m.index == 2) m.overlay = kTiny;
            else if (m.index == 3) gowc::platform::pc_menu::open(gowc::platform::pc_menu::kSettings);   // PC: SETTINGS, in place of the credits movie
            else m.leave = kTiny;
        } else if (in.circle || in.quit_key) {
            m.quit = true;          // PC: circle / Esc on the menu quits; the PS3 menu had no way out
        }
    }
    for (int i = 0; i < 4; ++i) {
        if (i == m.index) m.item_alpha[i] = std::min(1.0f, m.item_alpha[i] + 1 / 15.0f);
        else m.item_alpha[i] = std::max(0.0f, m.item_alpha[i] - 1 / 15.0f);
    }
    if (m.overlay < 0) m.overlay = std::min(0.0f, m.overlay + 1 / 15.0f);
    else if (m.overlay > 0) m.overlay = std::min(1.0f, m.overlay + 1 / 15.0f);
    if (m.leave > 0 && m.leave < 1) {
        m.leave += 1 / 60.0f;
        if (m.leave >= 1) {
            m.leave = 1;
            m.black = 0.0333335f;
            return;
        }
    }
    if (m.black < 0) {
        m.black = std::min(0.0f, m.black + 1 / 30.0f);
    } else if (m.black > 0) {
        m.black += 1 / 30.0f;
        if (m.black > 1) {
            m.black = 1;
            if (m.index == 0 || m.index == 1) {
                m.launch = m.index;
                m.quit = true;
            }
        }
    }
}

void render(const Menu& m, const Image* items, const Image& overlay, u8* dst) {
    const float keep = 1.0f - m.leave;
    float a[4];
    for (int i = 0; i < 4; ++i) a[i] = m.item_alpha[i] * keep;
    const float ov = std::fabs(m.overlay), dark = 1.0f - 0.9f * ov;
    const float fade = 1.0f - std::fabs(m.black);
    for (u32 y = 0; y < kH; ++y) {
        u8* d = dst + size_t(y) * kPitch;
        const size_t row = size_t(y) * kPitch;
        for (u32 x = 0; x < kW; ++x) {
            float c[3] = {0, 0, 0};
            for (int i = 0; i < 4; ++i) {
                if (a[i] <= 0) continue;
                const u8* t = items[i].texels.data() + row + x * 4;
                const float s = a[i] * (t[0] / 255.0f);
                for (int k = 0; k < 3; ++k) c[k] = t[k + 1] * s + c[k] * (1 - s);
            }
            if (ov != 0) {
                const u8* t = overlay.texels.data() + row + x * 4;
                const float s = ov * (t[0] / 255.0f);
                for (int k = 0; k < 3; ++k) c[k] = std::min(255.0f, c[k] * dark + t[k + 1] * s);
            }
            d[0] = 0xff;
            for (int k = 0; k < 3; ++k) d[k + 1] = u8(std::lround(std::clamp(c[k] * fade, 0.0f, 255.0f)));
            d += 4;
        }
    }
}

constexpr int kHintX0 = 118, kHintX1 = 326, kHintY0 = 612, kHintY1 = 652;

void erase_hint(Image& img) {
    auto px = [&](int x, int y) { return img.texels.data() + size_t(y) * kPitch + size_t(x) * 4; };
    const int n = kHintX1 - kHintX0, k = 8;
    std::vector<float> top(size_t(n) * 3), bot(size_t(n) * 3);
    for (int side = 0; side < 2; ++side) {
        std::vector<float>& out = side ? bot : top;
        for (int i = 0; i < n; ++i)
            for (int c = 0; c < 3; ++c) {
                float acc = 0;
                int cnt = 0;
                for (int dx = -k; dx <= k; ++dx)
                    for (int r = 0; r < 6; ++r) {
                        const int x = std::clamp(kHintX0 + i + dx, 0, int(kW) - 1);
                        const int y = side ? kHintY1 + r : kHintY0 - 6 + r;
                        acc += px(x, y)[c + 1];
                        ++cnt;
                    }
                out[size_t(i) * 3 + c] = acc / float(cnt);
            }
    }
    u32 seed = 12345;
    for (int y = kHintY0; y < kHintY1; ++y) {
        float t = float(y - kHintY0 + 1) / float(kHintY1 - kHintY0 + 1);
        t = t * t * (3 - 2 * t);
        const float fy = std::min({1.0f, float(y - kHintY0 + 1) / 4.0f, float(kHintY1 - y) / 4.0f});
        for (int i = 0; i < n; ++i) {
            seed = seed * 1664525u + 1013904223u;
            const float grain = 1.0f + (float(seed >> 8 & 0xffff) / 65535.0f - 0.5f) * 0.06f;
            const float f = std::min(1.0f, float(std::min(i, n - 1 - i)) / 8.0f) * fy;
            u8* d = px(kHintX0 + i, y);
            for (int c = 0; c < 3; ++c) {
                const float v = (top[size_t(i) * 3 + c] * (1 - t) + bot[size_t(i) * 3 + c] * t) * grain;
                d[c + 1] = u8(std::clamp(v * f + d[c + 1] * (1 - f), 0.0f, 255.0f));
            }
        }
    }
}

void add_hints(float alpha, float bonus) {
    namespace ov = gowc::platform::overlay;
    namespace bd = gowc::platform::bindings;
    const int set = bd::icon_set();
    const float cy = 632.0f, ih = 34.0f, cap = 15.0f;
    if (set != 3 && bonus > 0.0f) {
        const float bh = ih / 1.22f, iw = std::max(ih, gowc::platform::ui::action_icon_width(bd::kCircle, set, ih));
        ov::add_icon(bd::kCircle, (426.0f - iw * 0.5f) / kW, (cy - bh * 0.5f) / kH, (426.0f + iw * 0.5f) / kW,
                     (cy + bh * 0.5f) / kH, bonus, true);
    }
    alpha *= 1.0f - bonus;
    // PC: this build's version, small in the corner, and the update when there is one
    const std::string ver = std::string("v") + gowc::updater::version();
    const float vcap = 11.0f;
    ov::add_text(ver.c_str(), (1240.0f - gowc::platform::ui::text_width(ver.c_str(), vcap)) / kW, 690.0f / kH,
                 vcap / kH, alpha * 0.6f);
    const std::string newer = gowc::updater::newer_version();
    const std::string update = newer.empty() ? std::string() : "= Update to " + newer;
    if (set == 3) {
        ov::add_text("Triangle = Controls    Square = Game Copy", 345.0f / kW, cy / kH, cap / kH, alpha);
        if (!update.empty()) ov::add_text(("Select " + update).c_str(), 345.0f / kW, (cy + 28.0f) / kH, cap / kH, alpha);
        return;
    }
    float x = 126.0f;
    auto item = [&](int action, const char* text) {
        const float iw = std::max(ih, gowc::platform::ui::action_icon_width(action, set, ih));
        const float bh = ih / 1.22f;
        ov::add_icon(action, x / kW, (cy - bh * 0.5f) / kH, (x + iw) / kW, (cy + bh * 0.5f) / kH, alpha);
        x += iw + 10.0f;
        ov::add_text(text, x / kW, cy / kH, cap / kH, alpha);
        x += gowc::platform::ui::text_width(text, cap) + 34.0f;
    };
    item(bd::kCross, "= Select");
    item(bd::kTriangle, "= Controls");
    item(bd::kSquare, "= Game Copy");
    if (!update.empty()) item(bd::kSelect, update.c_str());
}

bool g_input_resync = false;

Input read_input(Menu& m) {
    static bool was_cross = false, was_circle = false, was_esc = false, was_triangle = false, was_square = false,
                was_select = false;
    Input in;
    const bool screen_was_open = gowc::platform::pc_menu::is_open();
    CellPadData pad{};
    if (cellPadGetData(0, &pad) == 0 && pad.len > 0) {
        const u32 d1 = pad.button[2], d2 = pad.button[3];
        in.up = d1 & 0x10;
        in.right = d1 & 0x20;
        in.down = d1 & 0x40;
        in.left = d1 & 0x80;
        in.lx = (int(pad.button[6]) * 2 - 255) / 255.0f;
        in.ly = (int(pad.button[7]) * 2 - 255) / 255.0f;
        in.cross = edge((d2 & 0x40) || (d1 & 0x08), was_cross);
        in.circle = edge(d2 & 0x20, was_circle);
        in.controls = edge(d2 & 0x10, was_triangle);   // PC: triangle: the CONTROLS screen
        in.copy = edge(d2 & 0x80, was_square);          // PC: square: change the game copy
        in.update = edge(d1 & 0x01, was_select);        // PC: select: update the port
    }
    const HWND w = HWND(gowc::platform::window::hwnd());
    const bool focus = !gowc::harness::script_only() && w && GetForegroundWindow() == w;
    // PC: Esc closes the controls screen when it is open (platform/pc_menu.cpp), not the launcher
    // PC: bindings::key_down(VK_ESCAPE, focus) also honours injected Esc when unfocused / script_only
    const bool esc = gowc::platform::bindings::key_down(VK_ESCAPE, focus);
    if (screen_was_open || gowc::platform::pc_menu::is_open()) {
        was_esc = true;
        in.cross = in.circle = in.controls = in.copy = in.update = false;
    }
    in.quit_key = edge(esc, was_esc);
    if (g_input_resync) {
        g_input_resync = false;
        return Input{};
    }
    (void)m;
    return in;
}

std::vector<u8> g_music;

// PC: GOWC_MUTE=1 / GOWC_HEADLESS, as sdk/audio.cpp's: no sound device is touched
bool music_muted() {
    static const bool muted = [] {
        const char* mute = std::getenv("GOWC_MUTE");
        return std::getenv("GOWC_HEADLESS") != nullptr || (mute && *mute && *mute != '0');
    }();
    return muted;
}

void start_music() {
    if (music_muted()) return;
    if (!read_file(std::string(kData) + "bootloader.wav", g_music)) {
        std::fprintf(stderr, "gamesel: no data/bootloader.wav, no music\n");
        return;
    }
    PlaySoundA(reinterpret_cast<LPCSTR>(g_music.data()), nullptr, SND_MEMORY | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
}

void set_music_volume(float v) {
    if (music_muted()) return;
    const DWORD q = DWORD(std::clamp(v, 0.0f, 1.0f) * 0xffff);
    waveOutSetVolume(nullptr, q | q << 16);
}

bool start_game(int which) {
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring path(exe);
    path = path.substr(0, path.find_last_of(L"\\/") + 1) + (which == 0 ? L"gow1.exe" : L"gow2.exe");
    std::wstring cmd = L"\"" + path + L"\"";
    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(path.c_str(), cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        const DWORD err = GetLastError();
        gowc::log("[gamesel] could not start %ls (error %lu)\n", path.c_str(), err);
        std::fprintf(stderr, "gamesel: could not start %ls (error %lu)\n", path.c_str(), err);
        return false;
    }
    gowc::log("[gamesel] started %ls (pid %lu)\n", path.c_str(), pi.dwProcessId);
    std::fprintf(stderr, "gamesel: started %ls (pid %lu)\n", path.c_str(), pi.dwProcessId);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

[[noreturn]] void restart() {
    PlaySoundA(nullptr, nullptr, 0);
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring cmd = L"\"" + std::wstring(exe) + L"\"";
    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(exe, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        std::fprintf(stderr, "gamesel: restarted with the new game copy (pid %lu)\n", pi.dwProcessId);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    } else {
        std::fprintf(stderr, "gamesel: could not restart (error %lu)\n", GetLastError());
    }
    std::fflush(stderr);
    ExitProcess(0);
}

struct Display {
    CellGcmContextData* ctx = nullptr;
    u8* buf[2] = {};
    u32 back = 0;
};

bool init_display(Display& d) {
    void* io = gowc::sdk::memalign(0x100000, 0x100000);
    bep<CellGcmContextData> ctx;
    if (!io || _cellGcmInitBody(&ctx, 0x80000, 0x100000, io) != 0) return false;
    d.ctx = ctx.get();
    CellGcmConfig cfg{};
    cellGcmGetConfiguration(&cfg);
    u8* local = static_cast<u8*>(cfg.localAddress.get());
    for (u32 i = 0; i < 2; ++i) {
        const u32 off = i * 0x400000;
        d.buf[i] = local + off;
        std::memset(d.buf[i], 0, size_t(kPitch) * kH);
        cellGcmSetDisplayBuffer(u8(i), off, kPitch, kW, kH);
    }
    cellGcmSetFlipMode(1);
    return true;
}

void flip(Display& d) {
    cellGcmResetFlipStatus();
    cellGcmSetFlip(d.ctx, d.back);
    cellGcmFlush(d.ctx);
    while (cellGcmGetFlipStatus() != 0) Sleep(1);
    d.back ^= 1;
}

}

int main(int, char**) {
    gowc::arena::init();
    gowc::harness::start(0);   // PC: TCP control server when GOWC_HARNESS is set
    gowc::log("[gamesel] version %s\n", gowc::updater::version());
    gowc::updater::clean_old();     // PC: what the last update left behind
    gowc::updater::start_check();   // PC: a newer release? (in the background)
    if (!gowc::game_copy::ensure()) return 0;
    gowc::sdk::libc_init();

    static const char* kItems[4] = {"gow_i1080.gtf", "gow_ii1080.gtf", "gow_bonus1080.gtf", "gow_credits1080.gtf"};
    static Image items[4], overlay;
    for (int i = 0; i < 4; ++i)
        if (!load_gtf(kItems[i], items[i])) {
            std::fprintf(stderr, "gamesel: cannot read data/%s from the game copy\n", kItems[i]);
            MessageBoxW(nullptr, L"The game-select pictures (PS3_GAME\\USRDIR\\data\\gow_*1080.gtf) could not be read "
                        L"from your game copy. Choose the copy again.", L"God of War Collection", MB_ICONERROR);
            if (gowc::game_copy::choose(nullptr)) restart();
            return 1;
        }
    if (!load_gtf("gow_bonusoverlay1080.gtf", overlay)) {
        std::fprintf(stderr, "gamesel: cannot read data/gow_bonusoverlay1080.gtf from the game copy\n");
        return 1;
    }
    {   // PC: CREDITS becomes SETTINGS in all four pictures (kept as they are when not found)
        uint8_t* pics[4] = {items[0].texels.data(), items[1].texels.data(), items[2].texels.data(), items[3].texels.data()};
        gowc::gamesel::credits_to_settings(pics, kPitch);
    }
    static Image items_pc[4];   // PC: the pictures with their baked button hint painted over
    for (int i = 0; i < 4; ++i) {
        items_pc[i] = items[i];
        erase_hint(items_pc[i]);
    }

    // PC: Add to Steam, a row of the PC Settings screen (gamesel/steam_shortcut.h); no Steam here: no row
    if (gowc::gamesel::steam::init([](const char* p, std::vector<uint8_t>& out) { return read_file(p, out); }))
        gowc::platform::pc_menu::add_extra_row({"Add to Steam", gowc::gamesel::steam::value, gowc::gamesel::steam::press});

    cellPadInit(4);
    Display disp;
    if (!init_display(disp)) {
        std::fprintf(stderr, "gamesel: display init failed\n");
        return 1;
    }
    start_music();

    Menu m;
    LARGE_INTEGER freq, t0, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t0);
    u64 steps = 0;
    while (!m.quit) {
        QueryPerformanceCounter(&now);
        const u64 due = u64((now.QuadPart - t0.QuadPart) * 60 / freq.QuadPart) + 1;
        for (int n = 0; steps < due && n < 4 && !m.quit && !m.change_copy && !m.do_update; ++n, ++steps) update(m, read_input(m));
        if (steps < due) steps = due;
        if (m.change_copy) {   // PC: square: the game-copy dialogs over the window; a new copy: start again
            m.change_copy = false;
            if (gowc::game_copy::choose(gowc::platform::window::hwnd())) restart();
            g_input_resync = true;
            QueryPerformanceCounter(&t0);
            steps = 0;
        }
        if (m.do_update) {   // PC: select: download and install the newer release; on success it restarts
            m.do_update = false;
            if (!gowc::updater::newer_version().empty()) {
                gowc::updater::install(gowc::platform::window::hwnd());
                g_input_resync = true;
                QueryPerformanceCounter(&t0);
                steps = 0;
            }
        }
        set_music_volume(1.0f - std::fabs(m.black));
        const bool ps_icons = gowc::platform::bindings::icon_set() == 3;
        render(m, ps_icons ? items : items_pc, overlay, disp.buf[disp.back]);
        // PC: the hints, faded like the pictures (their fade, the bonus overlay's darkening, the black)
        const float fade = 1.0f - std::fabs(m.black);
        add_hints((1.0f - m.leave) * fade, std::fabs(m.overlay) * fade);
        flip(disp);
    }
    PlaySoundA(nullptr, nullptr, 0);
    if (m.launch >= 0 && !start_game(m.launch)) return 1;
    std::fflush(stderr);
    ExitProcess(0);
}
