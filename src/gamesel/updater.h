// PC: the launcher's updater
#pragma once
#include <string>

namespace gowc::updater {

const char* version();
void clean_old();
void start_check();
std::string newer_version();
void install(void* owner_hwnd);

}
