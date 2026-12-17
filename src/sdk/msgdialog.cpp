#ifdef _WIN32
#include <windows.h>
#endif

#include <cstdio>
#include <cstdlib>
#include <string>

#include "platform/gowc_ini.h"
#include "platform/window.h"
#include "sdk/ps3_api.h"

using namespace gowc;

namespace {

constexpr u32 kMsgDialogButtonYesNo = 0x10;
constexpr u32 kMsgDialogButtonMask = 0x70;
constexpr s32 kMsgDialogButtonYes = 1;
constexpr s32 kMsgDialogButtonNo = 2;
constexpr s32 kGameErrDialogNoSpaceExit = 0x66;

bool headless() {
    const char* e = std::getenv("GOWC_HEADLESS");
    return (e && *e && *e != '0') || platform::window::offscreen();
}

#ifdef _WIN32
std::wstring widen(const char* utf8) {
    const int n = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, nullptr, 0);
    std::wstring w(n > 0 ? size_t(n) : 1, L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, utf8, -1, w.data(), n);
    return w;
}

bool ask(const char* msg, bool yes_no) {
    if (headless()) return true;
    const std::wstring text = widen(msg);
    const UINT kind = yes_no ? MB_YESNO | MB_ICONQUESTION : MB_OK | MB_ICONINFORMATION;
    return MessageBoxW(nullptr, text.c_str(), L"God of War Collection", kind | MB_SETFOREGROUND) != IDNO;
}
#else
bool ask(const char* msg, bool yes_no) {
    (void)yes_no;
    std::fprintf(stderr, "[msgdialog] auto-yes: %s\n", msg ? msg : "");
    return true;
}
#endif

}

extern "C" {

// @sdk cellMsgDialogOpen2
s32 cellMsgDialogOpen2(u32 type, const char* msg, CellMsgDialogCallback cb, void* user_data, void*) {
    std::fprintf(stderr, "[msgdialog] %s\n", msg ? msg : "");
    const bool yes_no = (type & kMsgDialogButtonMask) == kMsgDialogButtonYesNo;
    const bool yes = ask(msg ? msg : "", yes_no);
    if (cb) cb(yes ? kMsgDialogButtonYes : kMsgDialogButtonNo, user_data);
    return 0;
}

// @sdk cellGame_B0A1F8C6
s32 cellGame_B0A1F8C6(s32 type, s32 err_need_size_kb, const char* dir_name) {
    char msg[256];
    std::snprintf(msg, sizeof(msg), "There is not enough free space to save. %d KB more is needed.%s%s",
                  err_need_size_kb, dir_name ? " " : "", dir_name ? dir_name : "");
    std::fprintf(stderr, "[gamedialog] type 0x%x: %s\n", type, msg);
    ask(msg, false);
    if (type == kGameErrDialogNoSpaceExit) std::exit(1);
    return 0;
}

}

// @sdk cellSysutilGetSystemParamInt
extern "C" s32 cellSysutilGetSystemParamInt(s32 id, be<s32>* value) {
    switch (id) {
    case 0x111:
        *value = platform::gowc_ini::number("language", 0, 19, 1);
        return 0;
    case 0x112:
        *value = platform::gowc_ini::number("enter_button", 0, 1, 1);
        return 0;
    default: return s32(0x80010003);
    }
}
