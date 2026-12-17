// PC: SETTINGS, in place of CREDITS, closes the menu and returns to the launcher
#include <windows.h>
#include <mmsystem.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "gamesel/settings_item.h"
#include "gowc/arena.h"
#include "platform/game_copy.h"
#include "platform/harness/harness.h"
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
    bool to_launcher = false;            // PC: SETTINGS: back to the launcher
};

struct Input {
    float ly = 0, lx = 0;
    bool up = false, down = false, left = false, right = false;
    bool cross = false, circle = false, quit_key = false;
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
        if (in.cross) {
            if (m.index == 2) m.overlay = kTiny;
            else m.leave = kTiny;
            if (m.index == 3) gowc::log("[gamesel] SETTINGS chosen\n");   // PC: back to the launcher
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
            } else if (m.index == 3) {
                m.to_launcher = true;   // PC: SETTINGS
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

Input read_input(Menu& m) {
    static bool was_cross = false, was_circle = false, was_esc = false;
    Input in;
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
    }
    const HWND w = HWND(gowc::platform::window::hwnd());
    const bool focus = !gowc::harness::script_only() && w && GetForegroundWindow() == w;
    const bool esc = focus && (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;   // PC: Esc quits
    in.quit_key = edge(esc, was_esc);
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

bool start_launcher() {
    if (std::getenv("GOWC_LAUNCHER")) return true;
    if (gowc::harness::enabled()) {
        gowc::log("[gamesel] harness run: the launcher is not started\n");
        return true;
    }
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring path(exe);
    path = path.substr(0, path.find_last_of(L"\\/") + 1) + L"gowc-launcher.exe";
    std::wstring cmd = L"\"" + path + L"\"";
    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(path.c_str(), cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        gowc::log("[gamesel] could not start %ls (error %lu)\n", path.c_str(), GetLastError());
        return false;
    }
    gowc::log("[gamesel] started %ls (pid %lu)\n", path.c_str(), pi.dwProcessId);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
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
    if (!gowc::game_copy::ensure()) return 0;
    gowc::sdk::libc_init();

    static const char* kItems[4] = {"gow_i1080.gtf", "gow_ii1080.gtf", "gow_bonus1080.gtf", "gow_credits1080.gtf"};
    static Image items[4], overlay;
    for (int i = 0; i < 4; ++i)
        if (!load_gtf(kItems[i], items[i])) {
            std::fprintf(stderr, "gamesel: cannot read data/%s from the game copy\n", kItems[i]);
            MessageBoxW(nullptr, L"The game-select pictures (PS3_GAME\\USRDIR\\data\\gow_*1080.gtf) could not be read "
                        L"from your game copy. Choose the disc image again in the launcher.", L"God of War Collection",
                        MB_ICONERROR);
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
        for (int n = 0; steps < due && n < 4 && !m.quit; ++n, ++steps) update(m, read_input(m));
        if (steps < due) steps = due;
        set_music_volume(1.0f - std::fabs(m.black));
        render(m, items, overlay, disp.buf[disp.back]);
        flip(disp);
    }
    PlaySoundA(nullptr, nullptr, 0);
    if (m.launch >= 0 && !start_game(m.launch)) return 1;
    if (m.to_launcher) start_launcher();   // PC: SETTINGS
    std::fflush(stderr);
    ExitProcess(0);
}
