#include "gow1/assets/c_ctype.h"

#include <cstdint>

extern "C" {
extern gowc::u8 g_00479d60[];
extern gowc::u8 g_00479e18[];
}

namespace gowc::assets {

// @gow1 002d2378 @gow2 001f1438
u8 regex_tolower_ctype(u8 ch) {
    return c_tolower(ch);
}

// @gow1 002d23ac @gow2 001f146c
u8 regex_toupper_ctype(u8 ch) {
    return c_toupper(ch);
}

// @gow1 002d23e0 @gow2 001f14a0
u16 regex_tolower_ascii(u16 ch) {
    if (u32(ch - 0x41) < 0x1a) ch = u16(ch + 0x20);
    return ch;
}

// @gow1 002d23f8 @gow2 001f14b8
u16 regex_toupper_ascii(u16 ch) {
    if (u32(ch - 0x61) < 0x1a) ch = u16(ch - 0x20);
    return ch;
}

// @gow1 002d2410 @gow2 001f14d0
u8 regex_escape_syntax_type(u8 ch) { return g_00479d60[ch]; }

// @gow1 002d2424 @gow2 001f14e4
u8 regex_syntax_type(u8 ch) { return g_00479e18[ch]; }

}
