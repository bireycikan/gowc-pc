#pragma once
#include <string>

namespace gowc::updater {

enum class State { checking, newer, latest, failed, off };

const char* version();
void clean_old();
void start_check(void* notify_window, unsigned notify_message);
State state();
std::string newer_version();
void install(void* owner_hwnd);

}
