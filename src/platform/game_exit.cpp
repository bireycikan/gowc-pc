#include "platform/game_exit.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <atomic>
#include <chrono>
#include <string>
#include <thread>

#include "gowc/arena.h"
#include "platform/pc_menu.h"
#include "platform/window.h"

namespace gowc::platform::game_exit {
namespace {

std::atomic<int> g_saving{0};
std::atomic<bool> g_leaving{false};

#ifdef _WIN32
std::wstring launcher_path() {
    wchar_t exe[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (!n || n >= MAX_PATH) return {};
    std::wstring path(exe, n);
    path = path.substr(0, path.find_last_of(L"\\/") + 1) + L"gamesel.exe";
    const DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY) ? path : std::wstring();
}

bool start_launcher() {
    const std::wstring path = launcher_path();
    if (path.empty()) return false;
    std::wstring cmd = L"\"" + path + L"\"";
    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(path.c_str(), cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        gowc::log("[exit] could not start the launcher (error %lu)\n", GetLastError());
        return false;
    }
    gowc::log("[exit] launcher started (pid %lu)\n", pi.dwProcessId);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}
#endif

void leave(bool to_launcher) {
    if (g_leaving.exchange(true)) return;
    std::thread([to_launcher] {
        using namespace std::chrono;
        const auto t0 = steady_clock::now();
        while (g_saving.load() > 0 && steady_clock::now() - t0 < seconds(20)) std::this_thread::sleep_for(milliseconds(10));
        if (g_saving.load() > 0) gowc::log("[exit] a save is still being written after 20 s: closing anyway\n");
        gowc::log("[exit] %s chosen in PC Settings\n", to_launcher ? "Exit to launcher" : "Exit to desktop");
#ifdef _WIN32
        if (to_launcher) start_launcher();
#endif
        window::request_close();
    }).detach();
}

const char* value() { return g_leaving.load() ? "Closing..." : ""; }
void press_launcher() { leave(true); }
void press_desktop() { leave(false); }

}

void install() {
#ifdef _WIN32
    if (!launcher_path().empty())
        pc_menu::add_extra_row({"Exit to launcher", value, press_launcher, "Exit to launcher? Press again",
                                "Unsaved progress lost", true});
#endif
    pc_menu::add_extra_row({"Exit to desktop", value, press_desktop, "Exit to desktop? Press again",
                            "Unsaved progress lost", true});
}

SaveWrite::SaveWrite() { g_saving.fetch_add(1); }
SaveWrite::~SaveWrite() { g_saving.fetch_sub(1); }

}
