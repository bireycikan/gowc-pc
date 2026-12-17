#pragma once
#include <filesystem>
#include <optional>
#include <string>

namespace gowc::platform::gowc_ini {

std::optional<std::string> value(const char* key);

int number(const char* key, int lo, int hi, int fallback);

std::filesystem::path userdata_folder();

}
