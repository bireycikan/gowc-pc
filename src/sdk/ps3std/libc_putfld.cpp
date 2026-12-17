#include "gowc/types.h"

namespace gowc::ps3std {

// @gow1 00333404 @gow2 003821bc
s32 putfld_locale_get_a(s32 a, void* , s32* out) {
    if (out) *out = 0;
    return a;
}

// @gow1 00333440 @gow2 003821f8
s32 putfld_locale_get_b(s32 a, void* , s32* out) {
    if (out) *out = 0;
    return a;
}

// @gow1 0033347c @gow2 00382234
s32 putfld_locale_nop_a(s32 a) { return a; }

// @gow1 003334a0 @gow2 00382258
s32 putfld_locale_nop_b(s32 a) { return a; }

// @gow1 003334c4 @gow2 0038227c
s32 putfld(void* , s32 , void* , s32 , void* ) { return 0; }

}

extern "C" {
gowc::s32 fn_00333404(gowc::s32 a, void* b, gowc::s32* out) {
    return gowc::ps3std::putfld_locale_get_a(a, b, out);
}
gowc::s32 fn_00333440(gowc::s32 a, void* b, gowc::s32* out) {
    return gowc::ps3std::putfld_locale_get_b(a, b, out);
}
gowc::s32 fn_0033347c(gowc::s32 a) { return gowc::ps3std::putfld_locale_nop_a(a); }
gowc::s32 fn_003334a0(gowc::s32 a) { return gowc::ps3std::putfld_locale_nop_b(a); }
gowc::s32 fn_003334c4(void* ctx, gowc::s32 arg, void* val, gowc::s32 conv, void* buf) {
    return gowc::ps3std::putfld(ctx, arg, val, conv, buf);
}
}
