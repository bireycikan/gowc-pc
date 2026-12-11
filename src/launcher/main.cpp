#include "gowc/arena.h"
#include "launcher/ids.h"
#include "launcher/updater.h"
#include "platform/game_copy.h"
#include "platform/settings.h"
#include "platform/window/window.h"

#include <windows.h>
#include <commctrl.h>
#include <objbase.h>
#include <shellapi.h>

#include <filesystem>
#include <string>

namespace gowc::launcher {

namespace {

constexpr UINT kUpdateChecked = WM_APP + 1;

game_copy::Status g_copy;

void set_icons(HWND dialog) {
    const HINSTANCE instance = GetModuleHandleW(nullptr);
    HICON large_icon = nullptr;
    HICON small_icon = nullptr;
    if (SUCCEEDED(LoadIconMetric(instance, MAKEINTRESOURCEW(1), LIM_LARGE, &large_icon)))
        SendMessageW(dialog, WM_SETICON, ICON_BIG, LPARAM(large_icon));
    if (SUCCEEDED(LoadIconMetric(instance, MAKEINTRESOURCEW(1), LIM_SMALL, &small_icon)))
        SendMessageW(dialog, WM_SETICON, ICON_SMALL, LPARAM(small_icon));
}

std::wstring copy_path_text(const game_copy::Status& s) {
    if (s.ok) return s.location.root.wstring();
    if (!s.set_path.empty()) return s.set_path.wstring();
    return L"No copy chosen yet.";
}

std::wstring copy_state_text(const game_copy::Status& s) {
    if (s.ok) {
        std::wstring text = (s.title.empty() ? std::wstring(L"Untitled copy") : s.title);
        if (!s.title_id.empty()) text += L" (" + s.title_id + L")";
        text += s.location.iso ? L", a disc image." : L", a folder.";
        if (!s.us_disc)
            text += L"\nThis is not the US disc (BCUS98229) the port was made from, so it may not work right.";
        return text;
    }
    if (!s.set_path.empty()) return L"This copy cannot be used. " + s.problem;
    return L"No game copy was found next to the launcher. Choose the folder with PS3_GAME in it, or a decrypted "
           L".iso file.";
}

std::string utf8(const std::wstring& w) {
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n > 0 ? n : 0), '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

std::filesystem::path exe_folder() {
    std::wstring exe(32768, L'\0');
    exe.resize(GetModuleFileNameW(nullptr, exe.data(), DWORD(exe.size())));
    return std::filesystem::path(exe).parent_path();
}

std::filesystem::path sibling(const wchar_t* name) { return exe_folder() / name; }

bool start_game(HWND dialog, const wchar_t* exe_name) {
    const std::filesystem::path exe = sibling(exe_name);
    std::wstring command = L"\"" + exe.wstring() + L"\"";
    STARTUPINFOW startup{};
    startup.cb = sizeof startup;
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup,
                        &process)) {
        const DWORD error = GetLastError();
        gowc::log("[launcher] could not start %s (error %lu)\n", utf8(exe.wstring()).c_str(), error);
        const std::wstring text = L"Could not start " + exe.wstring() + L" (error " + std::to_wstring(error) + L").";
        MessageBoxW(dialog, text.c_str(), L"God of War Collection PC", MB_OK | MB_ICONERROR);
        return false;
    }
    gowc::log("[launcher] started %s (pid %lu)\n", utf8(exe.wstring()).c_str(), process.dwProcessId);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}

std::filesystem::path saves_folder() {
    const std::filesystem::path userdata = sibling(L"userdata");
    const std::filesystem::path savedata = userdata / L"dev_hdd0" / L"home" / L"00000001" / L"savedata";
    std::error_code error;
    if (std::filesystem::is_directory(savedata, error)) return savedata;
    if (std::filesystem::is_directory(userdata, error)) return userdata;
    return {};
}

void open_folder(HWND dialog, const std::filesystem::path& folder) {
    const HINSTANCE result = ShellExecuteW(dialog, L"open", folder.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    if (INT_PTR(result) > 32) return;
    gowc::log("[launcher] could not open %s (error %lld)\n", utf8(folder.wstring()).c_str(),
              static_cast<long long>(INT_PTR(result)));
    const std::wstring text = L"Could not open " + folder.wstring() + L".";
    MessageBoxW(dialog, text.c_str(), L"God of War Collection PC", MB_OK | MB_ICONERROR);
}

void open_saves(HWND dialog) {
    const std::filesystem::path folder = saves_folder();
    if (folder.empty()) {
        MessageBoxW(dialog, L"There are no saves yet: the games make the folder the first time they save.",
                    L"God of War Collection PC", MB_OK | MB_ICONINFORMATION);
        return;
    }
    open_folder(dialog, folder);
}

namespace settings = platform::settings;

constexpr const wchar_t* kResolutions[] = {L"720p", L"1440p", L"4K"};

struct Toggle {
    int control;
    settings::Key key;
};

constexpr Toggle kToggles[] = {
    {GOWC_VSYNC, settings::kVSync},
    {GOWC_ANTI_ALIASING, settings::kAntiAliasing},
    {GOWC_UNLOCKED_FPS, settings::kUnlockedFps},
};

void show_graphics(HWND dialog) {
    const HWND resolution = GetDlgItem(dialog, GOWC_RESOLUTION);
    for (const wchar_t* name : kResolutions) SendMessageW(resolution, CB_ADDSTRING, 0, LPARAM(name));
    SendMessageW(resolution, CB_SETCURSEL, WPARAM(settings::get(settings::kRenderScale) - 1), 0);
    for (const Toggle& t : kToggles)
        CheckDlgButton(dialog, t.control, settings::get(t.key) ? BST_CHECKED : BST_UNCHECKED);
}

void set_resolution(HWND dialog) {
    const LRESULT pick = SendDlgItemMessageW(dialog, GOWC_RESOLUTION, CB_GETCURSEL, 0, 0);
    if (pick == CB_ERR) return;
    const int scale = int(pick) + 1;
    settings::set(settings::kRenderScale, scale);
    uint32_t width = 1280 * uint32_t(scale), height = 720 * uint32_t(scale);
    platform::window::fitted_window_size(dialog, width, height);
    settings::set(settings::kWindowWidth, int(width));
    settings::set(settings::kWindowHeight, int(height));
    gowc::log("[launcher] resolution %ls, window %ux%u\n", kResolutions[pick], width, height);
}

void set_toggle(HWND dialog, const Toggle& t) {
    const bool on = IsDlgButtonChecked(dialog, t.control) == BST_CHECKED;
    settings::set(t.key, on ? 1 : 0);
}

void show_copy(HWND dialog) {
    g_copy = game_copy::status();
    const std::wstring path = copy_path_text(g_copy);
    const std::wstring state = copy_state_text(g_copy);
    SetDlgItemTextW(dialog, GOWC_COPY_PATH, path.c_str());
    SetDlgItemTextW(dialog, GOWC_COPY_STATE, state.c_str());
    EnableWindow(GetDlgItem(dialog, GOWC_PLAY_GOW1), g_copy.ok);
    EnableWindow(GetDlgItem(dialog, GOWC_PLAY_GOW2), g_copy.ok);
    gowc::log("[launcher] game copy: %s: %s\n", utf8(path).c_str(), g_copy.ok ? "usable" : utf8(state).c_str());
}

std::wstring widen(const std::string& s) {
    if (s.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n > 0 ? n : 0), L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), n);
    return w;
}

const wchar_t* update_state_text(updater::State state) {
    switch (state) {
    case updater::State::checking:
        return L"Looking for updates...";
    case updater::State::newer:
        return L"A new version is out.";
    case updater::State::latest:
        return L"Up to date.";
    case updater::State::failed:
        return L"Could not look for updates.";
    case updater::State::off:
        return L"The update check is off.";
    }
    return L"";
}

void show_update(HWND dialog) {
    const updater::State state = updater::state();
    SetDlgItemTextW(dialog, GOWC_UPDATE_STATE, update_state_text(state));
    const HWND button = GetDlgItem(dialog, GOWC_UPDATE);
    if (state == updater::State::newer) {
        const std::wstring label = L"&Update to " + widen(updater::newer_version());
        SetWindowTextW(button, label.c_str());
        ShowWindow(button, SW_SHOW);
    } else {
        ShowWindow(button, SW_HIDE);
    }
}

INT_PTR CALLBACK dialog_proc(HWND dialog, UINT message, WPARAM wparam, LPARAM) {
    switch (message) {
    case WM_INITDIALOG:
        set_icons(dialog);
        show_copy(dialog);
        show_graphics(dialog);
        SetDlgItemTextW(dialog, GOWC_VERSION_TEXT, (L"Version " + widen(updater::version())).c_str());
        show_update(dialog);
        updater::start_check(dialog, kUpdateChecked);
        return TRUE;
    case kUpdateChecked:
        show_update(dialog);
        return TRUE;
    case WM_COMMAND:
        switch (LOWORD(wparam)) {
        case GOWC_COPY_CHANGE:
            if (game_copy::change(dialog, g_copy)) show_copy(dialog);
            return TRUE;
        case GOWC_PLAY_GOW1:
        case GOWC_PLAY_GOW2:
            if (g_copy.ok && start_game(dialog, LOWORD(wparam) == GOWC_PLAY_GOW1 ? L"gow1.exe" : L"gow2.exe"))
                EndDialog(dialog, 0);
            return TRUE;
        case GOWC_RESOLUTION:
            if (HIWORD(wparam) == CBN_SELCHANGE) set_resolution(dialog);
            return TRUE;
        case GOWC_VSYNC:
        case GOWC_ANTI_ALIASING:
        case GOWC_UNLOCKED_FPS:
            for (const Toggle& t : kToggles)
                if (t.control == LOWORD(wparam)) set_toggle(dialog, t);
            return TRUE;
        case GOWC_OPEN_SAVES:
            open_saves(dialog);
            return TRUE;
        case GOWC_OPEN_LOGS:
            open_folder(dialog, exe_folder());
            return TRUE;
        case GOWC_UPDATE:
            updater::install(dialog);
            show_update(dialog);
            return TRUE;
        case IDCANCEL:
            EndDialog(dialog, 0);
            return TRUE;
        default:
            return FALSE;
        }
    default:
        return FALSE;
    }
}

}

int run() {
    gowc::log_stdio();
    gowc::log("[launcher] version %s\n", GOWC_VERSION);
    updater::clean_old();
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    const INITCOMMONCONTROLSEX controls{sizeof(INITCOMMONCONTROLSEX), ICC_STANDARD_CLASSES};
    if (!InitCommonControlsEx(&controls)) gowc::log("[launcher] common controls could not be set up\n");
    const INT_PTR result = DialogBoxParamW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(GOWC_LAUNCHER_DIALOG), nullptr,
                                           dialog_proc, 0);
    if (result == -1) gowc::log("[launcher] the window could not be created (error %lu)\n", GetLastError());
    if (SUCCEEDED(com)) CoUninitialize();
    return result == -1 ? 1 : 0;
}

}

int main(int, char**) { return gowc::launcher::run(); }
