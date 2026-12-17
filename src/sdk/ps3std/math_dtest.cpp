#include <cstring>

#include "gowc/types.h"

namespace gowc::ps3std {

enum : s16 {
    kDZero = 0,
    kDInf = 1,
    kDNan = 2,
    kDFinite = -1,
};

static u64 d_bits(const f64* px) {
    u64 u;
    std::memcpy(&u, px, sizeof(u));
    return u;
}

static void d_store(f64* px, u64 u) { std::memcpy(px, &u, sizeof(u)); }

// @gow1 0031a394 @gow2 002ed904
s16 dtest_classify(f64* px) {
    u64 u = d_bits(px);
    u64 exp = (u >> 52) & 0x7ff;
    u64 frac = u & ((1ull << 52) - 1);
    if (exp == 0x7ff) return frac ? kDNan : kDInf;
    if (exp == 0 && frac == 0) return kDZero;
    return kDFinite;
}

// @gow1 0031a208 @gow2 002ed778
s16 dtest(f64* px, s64 bits) {
    u64 u = d_bits(px);
    u64 exp = (u >> 52) & 0x7ff;
    u64 frac = u & ((1ull << 52) - 1);

    if (exp == 0x7ff) {
        if (frac == 0) return kDInf;
        return kDNan;
    }
    if (exp == 0 && frac == 0) return kDZero;

    s16 shift = s16(-bits - s64(exp) + 0x433);
    if (shift < 1) return kDZero;
    if (shift > 0x34) {
        d_store(px, (u & (1ull << 63)));
        return kDFinite;
    }

    u64 mask = (shift >= 64) ? ~0ull : ((1ull << u32(shift)) - 1ull);
    u64 cleared = u & mask;
    u &= ~mask;
    d_store(px, u);
    if (cleared == 0) return kDZero;
    return kDFinite;
}

}

extern "C" {
gowc::s16 fn_0031a208(gowc::f64* px, gowc::s64 bits) { return gowc::ps3std::dtest(px, bits); }
gowc::s16 fn_0031a394(gowc::f64* px) { return gowc::ps3std::dtest_classify(px); }
// @gow1 0031a388
gowc::s16 fn_0031a388(gowc::u16* words) {
    words[1] = 0;
    words[2] = 0;
    return -1;
}
}
