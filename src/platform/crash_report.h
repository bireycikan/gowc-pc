#pragma once

struct _EXCEPTION_POINTERS;

namespace gowc::platform::crash_report {

void install();

bool wanted();

void on_log(const char* text);

bool write(_EXCEPTION_POINTERS* ep);

void finish(_EXCEPTION_POINTERS* ep);
bool terminate_after();

void register_harness_commands();

}
