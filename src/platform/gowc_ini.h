// SuperMedo God of War Collection PC - PC feature (no PS3 counterpart): the launcher's lines in gowc.ini.
//
// gowc.ini beside the exe holds what the launcher (launcher/) sets up and the PS3 kept in its system settings or
// its own drive: "disc=" (platform/game_copy.h), "userdata=" (the folder the PS3's hard drive is kept in), and the
// system language and enter button the games read through cellSysutilGetSystemParamInt ("language=",
// "enter_button=", the PS3's own values). A line that is missing, empty or out of range leaves the PS3 default:
// userdata beside the exe, English (US), Cross confirms.
#pragma once
#include <filesystem>
#include <optional>
#include <string>

namespace gowc::platform::gowc_ini {

// the value of `key` (case ignored, quotes and spaces around it removed); nullopt when the line is not there.
// The file is read once.
std::optional<std::string> value(const char* key);

// `key` as a whole number in [lo, hi]; `fallback` when it is missing or not one
int number(const char* key, int lo, int hi, int fallback);

// "userdata=": the folder the PS3's hard drive is kept in (a path relative to the exe's folder works too);
// userdata beside the exe when the line is missing or empty
std::filesystem::path userdata_folder();

}  // namespace gowc::platform::gowc_ini
