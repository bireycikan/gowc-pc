#include <cmath>
#include <cstring>

#include "gowc/types.h"

extern "C" {
gowc::s16 fn_0031a394(gowc::f64* px);
}

namespace gowc::ps3std {

static const f64 kAtanOctant[8] = {
    0.0,
    0.5235987755982989,
    1.5707963267948966,
    1.0471975511965979,
    1.5707963267948966,
    2.0943951023931957,
    3.141592653589793,
    2.6179938779914944,
};

static constexpr f64 kTanPi12 = 0.2679491924311227;
static constexpr f64 kSqrt3 = 1.732050807568877;
static constexpr f64 kAtanTiny = 7.450580596923828e-09;

// @gow1 0031a148 @gow2 002ed6b8
f64 atan_kernel(f64 x, u32 flags) {
    if (x > kTanPi12) {
        flags |= 1;
        x = (x * kSqrt3 - 1.0) / (x + kSqrt3);
    }
    if (x < -kAtanTiny || kAtanTiny < x) {
        f64 x2 = x * x;
        f64 num = x * x2 * (x2 * (x2 * 0.06383198950003616 + 0.6365876669047934) + 1.515627596569103) + x;
        f64 den = x2 * (x2 * (x2 * (x2 * 0.005066661382569808 + 0.1878662719730893) + 1.052907976872526) +
                        1.848960929902436) +
                  1.0;
        x = num / den;
    }
    if (flags & 2) x = -x;
    f64 add = kAtanOctant[flags & 7];
    if (flags & 8) return -(x + add);
    return x + add;
}

static u64 d_signbit(f64 v) {
    u64 u;
    std::memcpy(&u, &v, 8);
    return u >> 63;
}

// @gow1 00319400 @gow2 002ebf58
f64 atan2_d(f64 y, f64 x) {
    f64 y_cls = y;
    f64 x_cls = x;
    s16 cx = fn_0031a394(&x_cls);
    s16 cy = fn_0031a394(&y_cls);

    if (cx > 0 || cy > 0) {
        if (cy == 2) return y;
        if (cx == 2) return x;
        f64 v = (cx == cy) ? 1.0 : 0.0;
        u32 flags = 0;
        if (d_signbit(y)) flags = 8;
        if (d_signbit(x)) flags |= 6;
        if (cy == 1) flags ^= 2;
        return atan_kernel(v, flags);
    }

    u32 flags = 0;
    f64 ay = y;
    f64 ax = x;
    if (d_signbit(y)) {
        ay = -ay;
        flags = 8;
    }
    if (d_signbit(x)) {
        ax = -ax;
        flags ^= 6;
    }

    f64 ratio;
    if (ax >= ay) {
        ratio = (cx == 0) ? 0.0 : ay / ax;
    } else {
        flags ^= 2;
        ratio = ax / ay;
    }
    return atan_kernel(ratio, flags);
}

}

extern "C" {
gowc::f64 fn_0031a148(gowc::f64 x, gowc::u32 flags) { return gowc::ps3std::atan_kernel(x, flags); }
gowc::f64 fn_00319400(gowc::f64 y, gowc::f64 x) { return gowc::ps3std::atan2_d(y, x); }
}
