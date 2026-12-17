#pragma once
#include "sdk/ps3std/exception.h"
#include "sdk/ps3std/string.h"
#include "gow1/assets/std_error.h"
#include <cstring>

#include "gowc/types.h"

namespace gowc::render {
ps3std::string* string_assign(ps3std::string* s, const char* p);   // 0x3b5c98
}

namespace gowc::xml {

struct StdString {
    static constexpr u32 npos = 0xffffffffu;
    static constexpr u32 kBufSize = 16;

    u8 alval[4];              // 0x00
    union {
        char buf[16];         // 0x04
        bep<char> ptr;        // 0x04
    } bx;
    be<u32> size;             // 0x14
    be<u32> res;              // 0x18

    char* myptr() { return u32(res) >= kBufSize ? bx.ptr.get() : bx.buf; }
    const char* myptr() const { return u32(res) >= kBufSize ? bx.ptr.get() : bx.buf; }
    const char* c_str() const { return myptr(); }
    u32 length() const { return size; }
    bool empty() const { return u32(size) == 0; }
    void eos(u32 n) {
        size = n;
        myptr()[n] = 0;
    }
    bool inside(const char* p) const {
        const char* b = myptr();
        return !(p < b || b + u32(size) <= p);
    }
};
GOWC_OFFSET(StdString, bx, 0x04);
GOWC_OFFSET(StdString, size, 0x14);
GOWC_OFFSET(StdString, res, 0x18);
GOWC_SIZE(StdString, 0x1c);

struct StdIStream;
struct StdOStream;

struct File;

}

namespace gowc::ps3std {
int istream_get(xml::StdIStream* in);   // 0x443850
}

extern "C" {

int fn_0031b5a4(int c, gowc::xml::File* f);
gowc::u32 fn_0031bb88(const void* p, gowc::u32 size, gowc::u32 n, gowc::xml::File* f);
int fn_00324568(gowc::xml::File* f, const char* fmt, ...);
int fn_0031b698(const char* s, gowc::xml::File* f);
gowc::xml::File* fn_0031b530(const char* name, const char* mode);
int fn_0031b150(gowc::xml::File* f);
int fn_0031bab8(gowc::xml::File* f, gowc::s32 offset, int whence);
gowc::s32 fn_0031bb2c(gowc::xml::File* f);
gowc::u32 fn_0031b8b4(void* p, gowc::u32 size, gowc::u32 n, gowc::xml::File* f);
}

namespace gowc::xml {

StdString* string_append(StdString* s, const char* p, u32 n);   // 0x43fd30
StdOStream* ostream_put_cstr(StdOStream* os, const char* s);        // 0x43dc60
StdOStream* ostream_put_string(StdOStream* os, const StdString* s); // 0x43d3a0

inline void str_tidy_ool(StdString* s, bool built, u32 newsize) {
    assets::string_tidy(reinterpret_cast<ps3std::string*>(s), built, newsize);
}
inline bool str_grow_ool(StdString* s, u32 newsize, bool trim) {
    return assets::string_grow(reinterpret_cast<ps3std::string*>(s), newsize, trim);
}
inline StdString* str_assign_ool(StdString* s, const StdString* right, u32 pos, u32 count) {
    return reinterpret_cast<StdString*>(assets::string_assign(reinterpret_cast<ps3std::string*>(s),
                                                              reinterpret_cast<const ps3std::string*>(right), pos, count));
}

inline void str_construct(StdString* s) {
    s->res = StdString::kBufSize - 1;
    s->eos(0);
}
inline void str_destruct(StdString* s) { str_tidy_ool(s, true, 0); }
inline bool str_grow(StdString* s, u32 n, bool trim = false) { return str_grow_ool(s, n, trim); }
inline void str_xran(const StdString*) { ps3std::xran(); }   // 0x339e04
inline void str_xlen(const StdString*) { ps3std::xlen(); }   // 0x33972c

inline StdString* str_assign(StdString* s, const char* p) {
    return reinterpret_cast<StdString*>(render::string_assign(reinterpret_cast<ps3std::string*>(s), p));
}
inline StdString* str_assign(StdString* s, const StdString* r, u32 pos, u32 count) {
    return str_assign_ool(s, r, pos, count);
}
inline StdString* str_assign(StdString* s, const StdString* r) { return str_assign_ool(s, r, 0, StdString::npos); }
inline StdString* str_assign(StdString* s, const char* p, u32 n) {
    if (s->inside(p)) return str_assign_ool(s, s, u32(p - s->myptr()), n);
    if (str_grow(s, n)) {
        std::memcpy(s->myptr(), p, n);
        s->eos(n);
    }
    return s;
}

inline StdString* str_append(StdString* s, const char* p, u32 n) { return string_append(s, p, n); }
inline StdString* str_append(StdString* s, const char* p) { return string_append(s, p, u32(std::strlen(p))); }
inline StdString* str_append(StdString* s, const StdString* r, u32 off = 0, u32 count = StdString::npos) {
    if (u32(r->size) < off) str_xran(s);
    u32 num = u32(r->size) - off;
    if (num < count) count = num;
    if (StdString::npos - u32(s->size) <= count) str_xlen(s);
    if (count != 0) {
        u32 newsize = u32(s->size) + count;
        if (str_grow(s, newsize)) {
            std::memcpy(s->myptr() + u32(s->size), r->myptr() + off, count);
            s->eos(newsize);
        }
    }
    return s;
}
inline void str_push_back(StdString* s, char c) {
    if (StdString::npos - u32(s->size) <= 1) str_xlen(s);
    u32 n = u32(s->size) + 1;
    if (str_grow(s, n)) {
        s->myptr()[u32(s->size)] = c;
        s->eos(n);
    }
}
inline void str_reserve(StdString* s, u32 newcap) {
    if (u32(s->size) <= newcap && u32(s->res) != newcap) {
        u32 len = s->size;
        if (str_grow(s, newcap, true)) s->eos(len);
    }
}
inline StdString* str_erase(StdString* s, u32 off, u32 count = StdString::npos) {
    if (u32(s->size) < off) str_xran(s);
    if (u32(s->size) - off < count) count = u32(s->size) - off;
    if (count != 0) {
        char* p = s->myptr();
        std::memmove(p + off, p + off + count, u32(s->size) - off - count);
        s->eos(u32(s->size) - count);
    }
    return s;
}
inline int str_compare(const StdString* a, const StdString* b) {
    u32 an = a->size, bn = b->size;
    int r = std::memcmp(a->myptr(), b->myptr(), an < bn ? an : bn);
    if (r != 0) return r;
    return an < bn ? -1 : (an == bn ? 0 : 1);
}
inline u32 str_find(const StdString* s, char c, u32 off = 0) {
    u32 n = s->size;
    if (off < n) {
        const char* base = s->myptr();
        const void* hit = std::memchr(base + off, static_cast<unsigned char>(c), n - off);
        if (hit) return u32(static_cast<const char*>(hit) - base);
    }
    return StdString::npos;
}

inline u8* stream_ios(const void* stream) {
    u32 vptr = *static_cast<const be<u32>*>(stream);
    s32 off = *ptr<be<s32>>(vptr - 12);
    return const_cast<u8*>(static_cast<const u8*>(stream)) + off;
}
inline u32 stream_state(const void* stream) { return *reinterpret_cast<be<u32>*>(stream_ios(stream) + 8); }
inline bool stream_good(const void* stream) { return stream_state(stream) == 0; }

}
