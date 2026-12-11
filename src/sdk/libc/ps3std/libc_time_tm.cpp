#include <ctime>

#include "gowc/types.h"

namespace gowc::ps3std {

static const s16 kDaysBefore[2][13] = {
    {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365},
    {0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366},
};

// @gow1 003231f4 @gow2 00371fac
s32 leap_adjust(u32 y, s32 leap_table) {
    s32 yi = s32(y);
    u32 ym1 = y - 1;
    s32 q = (s32(ym1) >> 2) + (s32(ym1) < 0 && (ym1 & 3) != 0 ? 1 : 0);
    if (yi < 1) {
        q = 0;
        if (yi < -3) q = ((4 - yi) >> 2) + 1;
    }
    bool leap_century = ((y & 3) == 0) && (y != 0);
    const s16* table = leap_century ? &kDaysBefore[1][0] : &kDaysBefore[0][0];
    (void)leap_table;
    (void)table;
    if (leap_century) return q + 1;
    return q;
}

// @lib gow1 00323284 _Ttotm @lib gow2 0037203c _Ttotm
std::tm* ttotm(std::tm* out, s64 secs, s32 dst_flag) {
    std::time_t t = std::time_t(secs);
    if (dst_flag) {
    }
    std::tm* src = std::localtime(&t);
    if (!src) return nullptr;
    static std::tm tls_tm;
    std::tm* dst = out ? out : &tls_tm;
    *dst = *src;
    return dst;
}

}

extern "C" {
gowc::s32 fn_003231f4(gowc::u32 y, gowc::s32 leap_table) {
    return gowc::ps3std::leap_adjust(y, leap_table);
}
std::tm* fn_00323284(std::tm* out, gowc::s64 secs, gowc::s32 dst_flag) {
    return gowc::ps3std::ttotm(out, secs, dst_flag);
}
}
