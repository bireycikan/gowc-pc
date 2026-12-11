#include "gowc/arena.h"
#include "launcher/ids.h"

#include <windows.h>
#include <commctrl.h>

namespace gowc::launcher {

namespace {

void set_icons(HWND dialog) {
    const HINSTANCE instance = GetModuleHandleW(nullptr);
    HICON large_icon = nullptr;
    HICON small_icon = nullptr;
    if (SUCCEEDED(LoadIconMetric(instance, MAKEINTRESOURCEW(1), LIM_LARGE, &large_icon)))
        SendMessageW(dialog, WM_SETICON, ICON_BIG, LPARAM(large_icon));
    if (SUCCEEDED(LoadIconMetric(instance, MAKEINTRESOURCEW(1), LIM_SMALL, &small_icon)))
        SendMessageW(dialog, WM_SETICON, ICON_SMALL, LPARAM(small_icon));
}

INT_PTR CALLBACK dialog_proc(HWND dialog, UINT message, WPARAM wparam, LPARAM) {
    switch (message) {
    case WM_INITDIALOG:
        set_icons(dialog);
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wparam) == IDCANCEL) {
            EndDialog(dialog, 0);
            return TRUE;
        }
        return FALSE;
    default:
        return FALSE;
    }
}

}

int run() {
    gowc::log_stdio();
    gowc::log("[launcher] version %s\n", GOWC_VERSION);
    const INITCOMMONCONTROLSEX controls{sizeof(INITCOMMONCONTROLSEX), ICC_STANDARD_CLASSES};
    if (!InitCommonControlsEx(&controls)) gowc::log("[launcher] common controls could not be set up\n");
    const INT_PTR result = DialogBoxParamW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(GOWC_LAUNCHER_DIALOG), nullptr,
                                           dialog_proc, 0);
    if (result == -1) {
        gowc::log("[launcher] the window could not be created (error %lu)\n", GetLastError());
        return 1;
    }
    return 0;
}

}

int main(int, char**) { return gowc::launcher::run(); }
