#include "platform/input/dualsense.h"

#include <windows.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <setupapi.h>
#include <xinput.h>

#include <algorithm>
#include <mutex>
#include <thread>
#include <vector>

#include "gowc/arena.h"

namespace gowc::platform::dualsense {
namespace {

constexpr USHORT kSonyVendor = 0x054c, kDualSense = 0x0ce6;
constexpr USAGE kPageDesktop = 0x01, kPageButton = 0x09;
constexpr USAGE kUsageGamePad = 0x05;
constexpr USAGE kUsageX = 0x30, kUsageY = 0x31, kUsageZ = 0x32, kUsageRx = 0x33, kUsageRy = 0x34, kUsageRz = 0x35,
                kUsageHat = 0x39;

struct Range { LONG lo = 0, hi = 255; bool present = false; };

struct Device {
    HANDLE file = INVALID_HANDLE_VALUE;
    PHIDP_PREPARSED_DATA pp = nullptr;
    std::vector<char> report;
    std::vector<USAGE> usages;
    Range x, y, z, rz, rx, ry, hat;
};

std::mutex g_lock;
bindings::RawPad g_state{};
bool g_connected = false;

const WORD kButtonOf[] = {
    0,
    XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_B, XINPUT_GAMEPAD_Y,
    XINPUT_GAMEPAD_LEFT_SHOULDER, XINPUT_GAMEPAD_RIGHT_SHOULDER, 0, 0,
    XINPUT_GAMEPAD_BACK, XINPUT_GAMEPAD_START, XINPUT_GAMEPAD_LEFT_THUMB, XINPUT_GAMEPAD_RIGHT_THUMB,
};

Range value_range(const std::vector<HIDP_VALUE_CAPS>& caps, USAGE usage) {
    for (const HIDP_VALUE_CAPS& c : caps) {
        if (c.UsagePage != kPageDesktop) continue;
        const USAGE lo = c.IsRange ? c.Range.UsageMin : c.NotRange.Usage;
        const USAGE hi = c.IsRange ? c.Range.UsageMax : c.NotRange.Usage;
        if (usage >= lo && usage <= hi) return {c.LogicalMin, c.LogicalMax, true};
    }
    return {};
}

void close(Device& d) {
    if (d.pp) HidD_FreePreparsedData(d.pp);
    if (d.file != INVALID_HANDLE_VALUE) CloseHandle(d.file);
    d = Device{};
}

bool open(const wchar_t* path, Device& d) {
    d.file = CreateFileW(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (d.file == INVALID_HANDLE_VALUE) return false;
    HIDD_ATTRIBUTES attr{};
    attr.Size = sizeof attr;
    HIDP_CAPS caps{};
    if (!HidD_GetAttributes(d.file, &attr) || attr.VendorID != kSonyVendor || attr.ProductID != kDualSense || !HidD_GetPreparsedData(d.file, &d.pp) ||
        HidP_GetCaps(d.pp, &caps) != HIDP_STATUS_SUCCESS || caps.UsagePage != kPageDesktop || caps.Usage != kUsageGamePad ||
        caps.InputReportByteLength == 0) {
        close(d);
        return false;
    }
    CloseHandle(d.file);
    d.file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (d.file == INVALID_HANDLE_VALUE) {
        close(d);
        return false;
    }
    std::vector<HIDP_VALUE_CAPS> values(caps.NumberInputValueCaps);
    USHORT n = caps.NumberInputValueCaps;
    if (n && HidP_GetValueCaps(HidP_Input, values.data(), &n, d.pp) != HIDP_STATUS_SUCCESS) n = 0;
    values.resize(n);
    d.x = value_range(values, kUsageX);
    d.y = value_range(values, kUsageY);
    d.z = value_range(values, kUsageZ);
    d.rz = value_range(values, kUsageRz);
    d.rx = value_range(values, kUsageRx);
    d.ry = value_range(values, kUsageRy);
    d.hat = value_range(values, kUsageHat);
    d.report.resize(caps.InputReportByteLength);
    d.usages.resize(std::max<ULONG>(1, HidP_MaxUsageListLength(HidP_Input, kPageButton, d.pp)));
    gowc::log("[dualsense] connected: report %u bytes, %u buttons, sticks %s, triggers %s, d-pad %s\n",
              caps.InputReportByteLength, unsigned(d.usages.size()),
              d.x.present && d.y.present && d.z.present && d.rz.present ? "yes" : "no",
              d.rx.present && d.ry.present ? "yes" : "no", d.hat.present ? "yes" : "no");
    return true;
}

bool find(Device& d) {
    GUID hid{};
    HidD_GetHidGuid(&hid);
    HDEVINFO set = SetupDiGetClassDevsW(&hid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) return false;
    bool found = false;
    SP_DEVICE_INTERFACE_DATA iface{};
    iface.cbSize = sizeof iface;
    for (DWORD i = 0; !found && SetupDiEnumDeviceInterfaces(set, nullptr, &hid, i, &iface); ++i) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &iface, nullptr, 0, &need, nullptr);
        if (need < sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W)) continue;
        std::vector<char> buf(need);
        auto* detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buf.data());
        detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        if (!SetupDiGetDeviceInterfaceDetailW(set, &iface, detail, need, nullptr, nullptr)) continue;
        found = open(detail->DevicePath, d);
    }
    SetupDiDestroyDeviceInfoList(set);
    return found;
}

ULONG value(Device& d, USAGE usage, const Range& r, ULONG fallback) {
    ULONG v = 0;
    if (!r.present || HidP_GetUsageValue(HidP_Input, kPageDesktop, 0, usage, &v, d.pp, d.report.data(),
                                         ULONG(d.report.size())) != HIDP_STATUS_SUCCESS)
        return fallback;
    return v;
}

float unit(ULONG v, const Range& r) {
    if (r.hi <= r.lo) return 0.5f;
    return std::clamp(float(LONG(v) - r.lo) / float(r.hi - r.lo), 0.0f, 1.0f);
}

int16_t stick(ULONG v, const Range& r, bool flip) {
    float f = unit(v, r) * 2.0f - 1.0f;
    if (flip) f = -f;
    return int16_t(std::clamp(f * 32767.0f, -32768.0f, 32767.0f));
}

bindings::RawPad parse(Device& d) {
    bindings::RawPad p{};
    ULONG n = ULONG(d.usages.size());
    if (HidP_GetUsages(HidP_Input, kPageButton, 0, d.usages.data(), &n, d.pp, d.report.data(), ULONG(d.report.size())) !=
        HIDP_STATUS_SUCCESS)
        n = 0;
    for (ULONG i = 0; i < n; ++i)
        if (d.usages[i] < sizeof kButtonOf / sizeof kButtonOf[0]) p.buttons |= kButtonOf[d.usages[i]];
    const ULONG mid = 128;
    p.lx = stick(value(d, kUsageX, d.x, mid), d.x, false);
    p.ly = stick(value(d, kUsageY, d.y, mid), d.y, true);
    p.rx = stick(value(d, kUsageZ, d.z, mid), d.z, false);
    p.ry = stick(value(d, kUsageRz, d.rz, mid), d.rz, true);
    p.lt = uint8_t(unit(value(d, kUsageRx, d.rx, 0), d.rx) * 255.0f + 0.5f);
    p.rt = uint8_t(unit(value(d, kUsageRy, d.ry, 0), d.ry) * 255.0f + 0.5f);
    const ULONG hat = value(d, kUsageHat, d.hat, ~0ul);
    if (d.hat.present && LONG(hat) >= d.hat.lo && LONG(hat) <= d.hat.hi) {
        static const WORD kHat[8] = {
            XINPUT_GAMEPAD_DPAD_UP, XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_RIGHT, XINPUT_GAMEPAD_DPAD_RIGHT,
            XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_RIGHT, XINPUT_GAMEPAD_DPAD_DOWN,
            XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT, XINPUT_GAMEPAD_DPAD_LEFT,
            XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_LEFT,
        };
        const LONG dir = LONG(hat) - d.hat.lo;
        if (dir < 8) p.buttons |= kHat[dir];
    }
    return p;
}

void reader() {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    Device d;
    for (;;) {
        if (!find(d)) {
            Sleep(1000);
            continue;
        }
        DWORD got = 0;
        while (ReadFile(d.file, d.report.data(), DWORD(d.report.size()), &got, nullptr)) {
            if (got == 0) continue;
            const bindings::RawPad p = parse(d);
            std::lock_guard lk(g_lock);
            g_state = p;
            g_connected = true;
        }
        gowc::log("[dualsense] disconnected (error %lu)\n", GetLastError());
        {
            std::lock_guard lk(g_lock);
            g_state = bindings::RawPad{};
            g_connected = false;
        }
        close(d);
    }
}

}

bool read(bindings::RawPad& out) {
    static std::once_flag started;
    std::call_once(started, [] { std::thread(reader).detach(); });
    std::lock_guard lk(g_lock);
    out = g_state;
    return g_connected;
}

}
