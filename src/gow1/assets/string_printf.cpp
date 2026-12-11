#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <new>

#include "gow1/assets/asset_path.h"
#include "gow1/core/log.h"

namespace gowc::assets {

// @gow1 0010baf4 @gow2 001f2cdc
string* string_printf(string* out, const char* fmt, ...) {
    char buf[0x800];
    va_list ap;
    va_start(ap, fmt);
    std::vsprintf(buf, fmt, ap);
    va_end(ap);
    new (out) string();
    out->assign(buf);
    return out;
}

}

namespace gowc::assets {

bfn<s32(const char* line)> g_log_hook_first;   // @gow1 00562734

// @gow1 0010b2c4 @gow2 001f24ac @gow1 0010b028 @gow2 001f2210
void debug_log(const char* fmt, ...) {
    char line[0x4010];
    va_list ap;
    va_start(ap, fmt);
    va_list ap2;
    va_copy(ap2, ap);
    std::vsprintf(line, fmt, ap);
    if (!(g_log_hook_first && g_log_hook_first(line))) core::log_printf("%s", line);
    std::vsprintf(line, fmt, ap2);
    va_end(ap2);
    va_end(ap);
    if (core::g_log_hook && core::g_log_hook(line)) return;
    core::log_printf("%s", line);
}


// @gow1 0010b188 @gow2 001f2370
void debug_vlog(const char* fmt, va_list ap) {
    char line[0x4010];
    va_list ap2;
    va_copy(ap2, ap);
    std::vsprintf(line, fmt, ap);
    if (!(g_log_hook_first && g_log_hook_first(line))) core::log_printf("%s", line);
    std::vsprintf(line, fmt, ap2);
    va_end(ap2);
    if (core::g_log_hook && core::g_log_hook(line)) return;
    core::log_printf("%s", line);
}

// @gow1 0010b428 @gow2 001f2610
char* str_reverse(char* s) {
    if (!s || !*s) return s;
    char* p = s;
    char* q = s + std::strlen(s) - 1;
    while (p < q) {
        *p ^= *q;
        *q ^= *p;
        *p ^= *q;
        ++p;
        --q;
    }
    return s;
}

}

#include <cstdio>

namespace gowc::assets {

// @gow1 001025e8 @gow2 00193064
string* vec3_to_string(string* out, const be<f32>* v) {
    return string_printf(out, "%f %f %f", f64(f32(v[0])), f64(f32(v[1])), f64(f32(v[2])));
}

// @gow1 0010265c @gow2 001930d8 @gow1 00102710 @gow2 0019318c
void vec3_from_string(be<f32>* v, const string* s) {
    f32 x = v[0], y = v[1], z = v[2];
    std::sscanf(s->c_str(), "%f %f %f", &x, &y, &z);
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

}
