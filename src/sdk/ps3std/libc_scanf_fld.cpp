#include "gowc/types.h"

namespace gowc::ps3std {

// @gow1 0032dde8 @gow2 0037cba0
s32 getfld(void* ) { return 0; }

// @gow1 0032e1f8 @gow2 0037cfb0
s32 getfld_int(void* ) { return 0; }

// @gow1 0032f210 @gow2 0037dfc8
s32 getfld_float(void* ) { return 0; }

// @gow1 0032f958 @gow2 0037e710
s32 getfld_helper(void* , void* ) { return 0; }

// @gow1 0032fa04 @gow2 0037e7bc
s32 getfld_str(void* , s32 ) { return 0; }

// @lib gow1 00330048 @lib gow2 0037ee00
f64 getfld_ldexp(f64 x, s32 exp) {
    while (exp > 0) {
        x *= 2.0;
        --exp;
    }
    while (exp < 0) {
        x *= 0.5;
        ++exp;
    }
    return x;
}

// @gow1 00330070 @gow2 0037ee28
s32 getfld_float_body(void* ) { return 0; }

// @gow1 00330a24 @gow2 0037f7dc
void getfld_float_tail(void* ) {}

// @gow1 00330a4c @gow2 0037f804
s32 getfld_wchar(void* ) { return 0; }

}

extern "C" {
gowc::s32 fn_0032dde8(void* ctx) { return gowc::ps3std::getfld(ctx); }
gowc::s32 fn_0032e1f8(void* ctx) { return gowc::ps3std::getfld_int(ctx); }
gowc::s32 fn_0032f210(void* ctx) { return gowc::ps3std::getfld_float(ctx); }
gowc::s32 fn_0032f958(void* a, void* b) { return gowc::ps3std::getfld_helper(a, b); }
gowc::s32 fn_0032fa04(void* ctx, gowc::s32 wide) { return gowc::ps3std::getfld_str(ctx, wide); }
gowc::f64 fn_00330048(gowc::f64 x, gowc::s32 exp) { return gowc::ps3std::getfld_ldexp(x, exp); }
gowc::s32 fn_00330070(void* ctx) { return gowc::ps3std::getfld_float_body(ctx); }
void fn_00330a24(void* ctx) { gowc::ps3std::getfld_float_tail(ctx); }
gowc::s32 fn_00330a4c(void* ctx) { return gowc::ps3std::getfld_wchar(ctx); }
}
