#include "platform/ps_pad.h"

#ifndef _WIN32
namespace gowc::platform::ps_pad {
bool read(bindings::RawPad&) { return false; }
void rumble(uint8_t, uint8_t) {}
}
#else

#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <xinput.h>

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "gowc/arena.h"

namespace gowc::platform::ps_pad {
namespace {

enum Kind { kNone, kDs4, kDualSense };

struct Dev {
    HANDLE h = INVALID_HANDLE_VALUE;
    Kind kind = kNone;
    bool bt = false;
    bool vib2 = false;
    USHORT in_len = 0, out_len = 0;
};

std::mutex g_lock;
bindings::RawPad g_state{};
bool g_connected = false;
std::atomic<uint32_t> g_want{0};
std::once_flag g_started;

Kind kind_of(USHORT vid, USHORT pid) {
    if (vid != 0x054c) return kNone;
    switch (pid) {
        case 0x05c4: case 0x09cc: case 0x0ba0: return kDs4;
        case 0x0ce6: case 0x0df2: return kDualSense;
        default: return kNone;
    }
}

uint32_t crc32(const uint8_t* p, size_t n, uint32_t c = 0xffffffffu) {
    for (size_t i = 0; i < n; ++i) {
        c ^= p[i];
        for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xedb88320u & (0u - (c & 1)));
    }
    return c;
}
void put_crc(uint8_t* r, size_t n) {
    const uint8_t hdr = 0xa2;
    const uint32_t c = ~crc32(r, n, crc32(&hdr, 1));
    std::memcpy(r + n, &c, 4);
}

void close_dev(Dev& d) {
    if (d.h != INVALID_HANDLE_VALUE) {
        CancelIo(d.h);
        CloseHandle(d.h);
    }
    d = Dev{};
}

bool open_first(Dev& d) {
    GUID g;
    HidD_GetHidGuid(&g);
    HDEVINFO set = SetupDiGetClassDevsW(&g, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) return false;
    bool found = false;
    SP_DEVICE_INTERFACE_DATA ifd{};
    ifd.cbSize = sizeof ifd;
    for (DWORD i = 0; !found && SetupDiEnumDeviceInterfaces(set, nullptr, &g, i, &ifd); ++i) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &ifd, nullptr, 0, &need, nullptr);
        if (need < sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W)) continue;
        std::vector<uint8_t> buf(need);
        auto* det = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buf.data());
        det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        if (!SetupDiGetDeviceInterfaceDetailW(set, &ifd, det, need, nullptr, nullptr)) continue;
        std::wstring path(det->DevicePath);
        for (wchar_t& c : path) c = wchar_t(towlower(c));
        if (path.find(L"054c") == std::wstring::npos) continue;
        HANDLE h = CreateFileW(det->DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                               OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        HIDD_ATTRIBUTES at{};
        at.Size = sizeof at;
        const Kind k = HidD_GetAttributes(h, &at) ? kind_of(at.VendorID, at.ProductID) : kNone;
        HIDP_CAPS caps{};
        PHIDP_PREPARSED_DATA pp = nullptr;
        if (k != kNone && HidD_GetPreparsedData(h, &pp)) {
            HidP_GetCaps(pp, &caps);
            HidD_FreePreparsedData(pp);
        }
        if (k == kNone || caps.UsagePage != 1 || (caps.Usage != 5 && caps.Usage != 4) || caps.InputReportByteLength < 10) {
            CloseHandle(h);
            continue;
        }
        d.h = h;
        d.kind = k;
        d.in_len = caps.InputReportByteLength;
        d.out_len = caps.OutputReportByteLength;
        d.bt = caps.InputReportByteLength > 64;
        if (k == kDualSense && caps.FeatureReportByteLength >= 64) {
            std::vector<uint8_t> f(caps.FeatureReportByteLength, 0);
            f[0] = 0x20;
            if (HidD_GetFeature(h, f.data(), ULONG(f.size()))) d.vib2 = (f[44] | f[45] << 8) >= 0x0215;
        }
        gowc::log("[pad] %s found (%s, reports in %u out %u%s)\n", k == kDs4 ? "DualShock 4" : at.ProductID == 0x0df2 ? "DualSense Edge" : "DualSense",
                  d.bt ? "Bluetooth" : "USB", d.in_len, d.out_len, d.vib2 ? ", vibration 2" : "");
        found = true;
    }
    SetupDiDestroyDeviceInfoList(set);
    return found;
}

int16_t axis(uint8_t v, bool flip) {
    int a = int(v) - 128;
    if (a >= -2 && a <= 2) return 0;
    if (flip) a = -a;
    const int x = a * 258;
    return int16_t(x < -32768 ? -32768 : x > 32767 ? 32767 : x);
}

bool parse(const Dev& d, const uint8_t* r, DWORD n, bindings::RawPad& o) {
    const uint8_t* s = nullptr;
    bool full = false;
    if (d.kind == kDualSense) {
        if (r[0] == 0x01 && !d.bt && n >= 11) s = r + 1, full = true;
        else if (r[0] == 0x31 && n >= 12) s = r + 2, full = true;
        else if (r[0] == 0x01 && n >= 10) s = r + 1;
    } else {
        if (r[0] == 0x01 && n >= 10) s = r + 1;
        else if (r[0] == 0x11 && n >= 12) s = r + 3;
    }
    if (!s) return false;
    uint8_t b0, b1, b2, l2, r2;
    if (full) l2 = s[4], r2 = s[5], b0 = s[7], b1 = s[8], b2 = s[9];
    else b0 = s[4], b1 = s[5], b2 = s[6], l2 = s[7], r2 = s[8];
    WORD w = 0;
    const int hat = b0 & 0x0f;
    if (hat == 0 || hat == 1 || hat == 7) w |= XINPUT_GAMEPAD_DPAD_UP;
    if (hat >= 1 && hat <= 3) w |= XINPUT_GAMEPAD_DPAD_RIGHT;
    if (hat >= 3 && hat <= 5) w |= XINPUT_GAMEPAD_DPAD_DOWN;
    if (hat >= 5 && hat <= 7) w |= XINPUT_GAMEPAD_DPAD_LEFT;
    if (b0 & 0x10) w |= XINPUT_GAMEPAD_X;
    if (b0 & 0x20) w |= XINPUT_GAMEPAD_A;
    if (b0 & 0x40) w |= XINPUT_GAMEPAD_B;
    if (b0 & 0x80) w |= XINPUT_GAMEPAD_Y;
    if (b1 & 0x01) w |= XINPUT_GAMEPAD_LEFT_SHOULDER;
    if (b1 & 0x02) w |= XINPUT_GAMEPAD_RIGHT_SHOULDER;
    if (b1 & 0x10) w |= XINPUT_GAMEPAD_BACK;
    if (b1 & 0x20) w |= XINPUT_GAMEPAD_START;
    if (b1 & 0x40) w |= XINPUT_GAMEPAD_LEFT_THUMB;
    if (b1 & 0x80) w |= XINPUT_GAMEPAD_RIGHT_THUMB;
    if (b2 & 0x02) w |= XINPUT_GAMEPAD_BACK;
    o = bindings::RawPad{};
    o.buttons = w;
    o.lt = l2;
    o.rt = r2;
    o.lx = axis(s[0], false);
    o.ly = axis(s[1], true);
    o.rx = axis(s[2], false);
    o.ry = axis(s[3], true);
    return true;
}

bool write_motors(const Dev& d, uint32_t want, OVERLAPPED& ov) {
    static uint8_t seq = 0;
    const uint8_t large = uint8_t(want >> 8), small = uint8_t(want);
    std::vector<uint8_t> r(std::max<size_t>(d.out_len, 78), 0);
    size_t len = d.out_len;
    if (d.kind == kDualSense) {
        uint8_t* c;
        if (!d.bt) {
            r[0] = 0x02;
            c = &r[1];
        } else {
            r[0] = 0x31;
            r[1] = uint8_t((seq++ & 0x0f) << 4);
            r[2] = 0x10;
            c = &r[3];
        }
        c[0] = d.vib2 ? 0x02 : 0x03;
        c[2] = small;
        c[3] = large;
        if (d.vib2) c[38] = 0x04;
        if (d.bt) put_crc(r.data(), 74);
    } else if (!d.bt) {
        r[0] = 0x05;
        r[1] = 0x01;
        r[4] = small;
        r[5] = large;
    } else {
        r[0] = 0x11;
        r[1] = 0xc0;
        r[3] = 0x01;
        r[6] = small;
        r[7] = large;
        put_crc(r.data(), 74);
    }
    if (len < (d.bt ? 78u : d.kind == kDualSense ? 48u : 32u)) return false;
    ResetEvent(ov.hEvent);
    DWORD done = 0;
    if (!WriteFile(d.h, r.data(), DWORD(len), nullptr, &ov) && GetLastError() != ERROR_IO_PENDING) return false;
    if (WaitForSingleObject(ov.hEvent, 100) != WAIT_OBJECT_0) {
        CancelIo(d.h);
        return false;
    }
    return GetOverlappedResult(d.h, &ov, &done, FALSE) != 0;
}

void run() {
    SetThreadDescription(GetCurrentThread(), L"gowc ps pad");
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    Dev d;
    std::vector<uint8_t> in;
    OVERLAPPED rov{}, wov{};
    rov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    wov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    bool pending = false;
    uint32_t sent = ~0u;
    int write_fails = 0;
    for (;;) {
        if (d.h == INVALID_HANDLE_VALUE) {
            {
                std::lock_guard lk(g_lock);
                g_connected = false;
            }
            if (!open_first(d)) {
                Sleep(1500);
                continue;
            }
            in.assign(d.in_len, 0);
            pending = false;
            sent = ~0u;
            write_fails = 0;
        }
        if (!pending) {
            ResetEvent(rov.hEvent);
            if (!ReadFile(d.h, in.data(), d.in_len, nullptr, &rov) && GetLastError() != ERROR_IO_PENDING) {
                gowc::log("[pad] PlayStation controller gone (read error %lu)\n", GetLastError());
                close_dev(d);
                continue;
            }
            pending = true;
        }
        if (WaitForSingleObject(rov.hEvent, 8) == WAIT_OBJECT_0) {
            pending = false;
            DWORD got = 0;
            if (!GetOverlappedResult(d.h, &rov, &got, FALSE)) {
                gowc::log("[pad] PlayStation controller gone (read error %lu)\n", GetLastError());
                close_dev(d);
                continue;
            }
            bindings::RawPad p;
            if (got && parse(d, in.data(), got, p)) {
                std::lock_guard lk(g_lock);
                g_state = p;
                g_connected = true;
            }
        }
        const uint32_t want = g_want.load();
        if (want != sent && write_fails < 8) {
            if (write_motors(d, want, wov)) sent = want;
            else if (++write_fails == 8) gowc::log("[pad] the PlayStation controller's motors take no reports\n");
        }
    }
}

void start() {
    std::call_once(g_started, [] {
        const char* e = std::getenv("GOWC_NO_PS_PAD");
        if (e && *e && *e != '0') return;
        std::thread(run).detach();
    });
}

}

bool read(bindings::RawPad& out) {
    start();
    std::lock_guard lk(g_lock);
    if (!g_connected) return false;
    out = g_state;
    return true;
}

void rumble(uint8_t large, uint8_t small) {
    start();
    g_want = uint32_t(large) << 8 | small;
}

}
#endif
