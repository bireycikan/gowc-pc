#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct StdString {
    static constexpr u32 npos = 0xffffffffu;
    static constexpr u32 kBufSize = 16;
    static constexpr u32 kMaxSize = 0xfffffffeu;

    u8 alval[4];              // 0x00
    union {
        char buf[16];         // 0x04
        bep<char> ptr;        // 0x04
    } bx;
    be<u32> size;             // 0x14
    be<u32> res;              // 0x18

    char* myptr() { return u32(res) >= kBufSize ? bx.ptr.get() : bx.buf; }
    const char* myptr() const { return u32(res) >= kBufSize ? bx.ptr.get() : bx.buf; }
};
GOWC_OFFSET(StdString, bx, 0x04);
GOWC_OFFSET(StdString, size, 0x14);
GOWC_OFFSET(StdString, res, 0x18);
GOWC_SIZE(StdString, 0x1c);

void construct(StdString* s, const char* text);   // 0x36f518
void destruct(StdString* s);                      // 0x103db8
void copy_construct(StdString* s, const StdString* right);   // 0x3708e8

void assign(StdString* s, const StdString* right);

void tidy(StdString* s, bool built, u32 newsize = 0);
inline void eos(StdString* s, u32 n) {
    s->size = n;
    s->myptr()[n] = 0;
}
bool grow(StdString* s, u32 newsize, bool trim = false);

}
