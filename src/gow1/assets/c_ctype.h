#pragma once
#include "gowc/types.h"

namespace gowc::assets {

enum : u16 {
    kCtypeXdigit = 0x001,
    kCtypeUpper = 0x002,
    kCtypeSpaceChar = 0x004,
    kCtypePunct = 0x008,
    kCtypeLower = 0x010,
    kCtypeDigit = 0x020,
    kCtypeSpaceCtl = 0x040,
    kCtypeCntrl = 0x080,
    kCtypeBlankCtl = 0x400,
};

u16 c_ctype(u8 c);

inline u8 c_tolower(u8 c) { return (c_ctype(c) & kCtypeUpper) ? u8(c + 0x20) : c; }
inline u8 c_toupper(u8 c) { return (c_ctype(c) & kCtypeLower) ? u8(c - 0x20) : c; }

}
