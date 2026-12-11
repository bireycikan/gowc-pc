#include "gowc/types.h"

extern "C" {
gowc::s32 fn_00327520(const char* path, gowc::s32 flags, gowc::s32 mode);
}

namespace gowc::ps3std {

// @gow1 0032dd78 @gow2 0037cb30
s32 fopen_open_flags(const char* path, u32 mode) {
    static constexpr s32 k_base[4] = {
        0,
        1,
        2,
        2,
    };
    s32 flags = k_base[mode & 3];
    if (mode & 4) flags |= 0x400;
    if (mode & 8) flags |= 0x200;
    if (mode & 0x10) flags |= 0x40;
    return fn_00327520(path, flags, 0x1b6);
}

}

extern "C" {
gowc::s32 fn_0032dd78(const char* path, gowc::u32 mode) {
    return gowc::ps3std::fopen_open_flags(path, mode);
}
}
