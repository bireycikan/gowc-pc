#include "gowc/arena.h"
#include "launcher/ids.h"
#include "platform/game_copy.h"

#include <windows.h>
#include <commctrl.h>
#include <objbase.h>

#include <filesystem>
#include <string>

namespace gowc::launcher {

namespace {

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

std::filesystem::path sibling(const wchar_t* name) {
    std::wstring exe(32768, L'\0');
    exe.resize(GetModuleFileNameW(nullptr, exe.data(), DWORD(exe.size())));
    return std::filesystem::path(exe).parent_path() / name;
}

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

INT_PTR CALLBACK dialog_proc(HWND dialog, UINT message, WPARAM wparam, LPARAM) {
    switch (message) {
    case WM_INITDIALOG:
        set_icons(dialog);
        show_copy(dialog);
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
