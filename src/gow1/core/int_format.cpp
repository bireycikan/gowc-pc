#include <cstdarg>
#include <cstdio>

#include <memory>
#include <new>

#include "gowc/types.h"
#include "sdk/libc/ps3std/string.h"

extern "C" char g_00562738[];
extern "C" char g_00563738[];

namespace gowc::core {

// @gow1 0010b4fc @gow2 001f26e4
const char* int_format(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    char* out = g_00562738;
    for (; *fmt; ++fmt) {
        if (*fmt != '%') {
            *out++ = *fmt;
            continue;
        }
        ++fmt;
        s32 v = va_arg(ap, s32);
        if (v > 9) {
            *out++ = char('0' + v / 10);
            *out++ = char('0' + v % 10);
        } else {
            *out++ = char('0' + v);
        }
        if (!*fmt) break;
    }
    *out = 0;
    va_end(ap);
    return g_00562738;
}

// @gow1 0010b614 @gow2 001f27fc
const char* string_format(const char* fmt, ...) {
    char* out = g_00562738 + 0x800;
    out[0] = 0;
    va_list ap;
    va_start(ap, fmt);
    std::vsprintf(out, fmt, ap);
    va_end(ap);
    return out;
}

// @gow1 0010b78c @gow2 001f2974
static void format_string_init_and_destruction(int initialize, int priority) {
    auto* str = reinterpret_cast<ps3std::basic_string<char>*>(g_00563738);
    if (initialize == 1) {
        if (priority == 0xffff) new (str) ps3std::basic_string<char>();
    } else if (initialize == 0 && priority == 0xffff) {
        std::destroy_at(str);
    }
}
// @gow1 0010b870 @gow2 001f2a58
void format_string_static_init() { format_string_init_and_destruction(1, 0xffff); }
// @gow1 0010b860 @gow2 001f2a48
void format_string_static_term() { format_string_init_and_destruction(0, 0xffff); }

}
