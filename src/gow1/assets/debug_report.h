#pragma once
#include <cstdarg>

#include "gowc/types.h"

namespace gowc::assets {

extern bfn<s32(const char* line)> g_log_hook_first;
extern bfn<s32(const char* msg)> g_verify_handler;

u8 report_ignored();                                                   // 0x10aa40
void debug_break();                                                    // 0x102c3c
u32 set_log_hook(u32 hook);                                            // 0x10aa48
u32 set_log_hook_first(u32 hook);                                      // 0x10aa5c
u32 set_verify_handler(u32 handler);                                   // 0x10aa78
void report_nop_0();                                                   // 0x10aa70
void report_nop_1();                                                   // 0x10aa74
s32 verify_failed(const char* file, s32 line, const char* expr, const char* msg, const char* extra);   // 0x10aa90
void assert_failed(const char* file, s32 line, const char* expr, const char* msg, const char* extra);  // 0x10ab68
s32 default_verify_handler(const char* msg);                           // 0x10ac40
void report_fatal(const char* name, const char* msg);                  // 0x10ac70
void append_bounded(char* dst, s32 cap, be<s32>* len, const char* src);   // 0x10ac9c
void vreport_first(const char* fmt, va_list ap);                       // 0x10ad60
void vreport(const char* fmt, va_list ap);                             // 0x10ae00
void report_first(const char* fmt, ...);                               // 0x10aea0

}
