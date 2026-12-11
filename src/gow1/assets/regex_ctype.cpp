#include "gow1/assets/c_ctype.h"

#include <cstdlib>
#include <cstring>

#include "sdk/libc/ps3std/string.h"

extern "C" {
extern gowc::be<gowc::u32> g_00479c78[];
}

namespace gowc::assets {

// @gow1 002ce0cc @gow2 001ed18c
u32 regex_ctype_test(u8 ch, u32 mask) {
    u16 bits = c_ctype(ch);

    if ((mask & 0x001) && (bits & 0x144)) return 1;
    if ((mask & 0x002) && (bits & 0x23e)) return 1;
    if ((mask & 0x004) && (bits & 0x080)) return 1;
    if ((mask & 0x008) && (bits & 0x002)) return 1;
    if ((mask & 0x010) && (bits & 0x010)) return 1;
    if ((mask & 0x020) && (bits & 0x212)) return 1;
    if ((mask & 0x040) && (bits & 0x020)) return 1;
    if ((mask & 0x080) && (bits & 0x008)) return 1;
    if ((mask & 0x100) && (bits & 0x001)) return 1;
    if ((mask & 0x200) && (bits & 0x144) && ch != 10 && ch != 13 && ch != 12) return 1;
    if (mask & 0x400) {
        return u32((u32(ch ^ 0x5f) - 1) >> 31);
    }
    return 0;
}

namespace {

constexpr const char* kClassNames[19] = {"alnum", "alpha", "blank", "cntrl", "d", "digit", "graph",
                                         "l", "lower", "print", "punct", "s", "space", "u", "unicode",
                                         "upper", "w", "word", "xdigit"};

bool range_less(const char* a1, const char* a2, const char* b1, const char* b2) {
    for (; a1 != a2 && b1 != b2; ++a1, ++b1) {
        if (u8(*a1) < u8(*b1)) return true;
        if (u8(*b1) < u8(*a1)) return false;
    }
    return a1 == a2 && b1 != b2;
}

}

// @gow1 00429f48 @gow2 003f8f58
s32 regex_default_class_id(const char* p1, const char* p2) {
    s32 first = 0;
    for (s32 count = 19; count > 0;) {
        const s32 half = count >> 1;
        const char* n = kClassNames[first + half];
        if (range_less(n, n + std::strlen(n), p1, p2)) {
            first += half + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    if (first == 19) return -1;
    const char* n = kClassNames[first];
    const u32 len = u32(std::strlen(n));
    if (len == u32(p2 - p1) && std::memcmp(p1, n, len) == 0) return first;
    return -1;
}

// @gow1 002ce328 @gow2 001ed3e8
u32 regex_lookup_classname(const char* p1, const char* p2) {
    s32 idx = regex_default_class_id(p1, p2);
    if (idx < 0) {
        ps3std::string s(p1, p2);
        for (u32 i = 0; i < s.size(); ++i) s[i] = char(c_tolower(u8(s[i])));
        idx = regex_default_class_id(s.begin(), s.begin() + s.size());
    }
    return g_00479c78[idx + 1];
}

// @gow1 002ce058 @gow2 001ed118
s32 regex_value(char c, s32 radix) {
    char b[2] = {c, 0};
    char* ep;
    const s32 result = s32(std::strtoul(b, &ep, radix));   // @lib gow1 0031f048 strtoul
    if (ep == b) return -1;
    return result;
}

}
