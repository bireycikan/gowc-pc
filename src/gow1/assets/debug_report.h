#pragma once
#include <cstdarg>

#include "gowc/types.h"

namespace gowc::assets {

extern bfn<s32(const char* line)> g_log_hook_first;
extern bfn<s32(const char* msg)> g_verify_handler;

u8 report_ignored();
void debug_break();
u32 set_log_hook(u32 hook);
u32 set_log_hook_first(u32 hook);
u32 set_verify_handler(u32 handler);
void report_nop_0();
void report_nop_1();
s32 verify_failed(const char* file, s32 line, const char* expr, const char* msg, const char* extra);
void assert_failed(const char* file, s32 line, const char* expr, const char* msg, const char* extra);
s32 default_verify_handler(const char* msg);
void report_fatal(const char* name, const char* msg);
void append_bounded(char* dst, s32 cap, be<s32>* len, const char* src);
void vreport_first(const char* fmt, va_list ap);
void vreport(const char* fmt, va_list ap);
void report_first(const char* fmt, ...);

}
