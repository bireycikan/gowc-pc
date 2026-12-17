#pragma once
#include "gow1/xml/std_string.h"
#include "gowc/types.h"

namespace gowc::xml {

struct Facet;
struct Streambuf;
struct Ios;
using OStream = StdOStream;
struct OStringStream;

struct FacetVt {
    void (*dtor)(Facet* self);      // 0x00
    void (*destroy)(Facet* self);   // 0x04
};

struct Facet {
    bep<const void> vt;   // 0x00
    be<s32> refs;         // 0x04
};
GOWC_SIZE(Facet, 8);
extern const FacetVt g_facet_vt;   // 0x4d9fc0

struct Locale {
    bep<Facet> ptr;   // 0x00
};
GOWC_SIZE(Locale, 4);

struct Ctype;
struct CtypeVt : FacetVt {
    char (*tolower_c)(const Ctype* self, char c);                                   // 0x08
    const char* (*tolower_r)(const Ctype* self, char* first, const char* last);     // 0x0c
    char (*toupper_c)(const Ctype* self, char c);                                   // 0x10
    const char* (*toupper_r)(const Ctype* self, char* first, const char* last);     // 0x14
    char (*widen_c)(const Ctype* self, char c);                                     // 0x18
    const char* (*widen_r)(const Ctype* self, const char* first, const char* last, char* dest);   // 0x1c
    char (*narrow_c)(const Ctype* self, char c, char dflt);                         // 0x20
    const char* (*narrow_r)(const Ctype* self, const char* first, const char* last, char dflt,
                            char* dest);                                            // 0x24
};
struct Ctype : Facet {
    bep<const be<s16>> table;     // 0x08
    bep<const be<s16>> tolotab;   // 0x0c
    bep<const be<s16>> touptab;   // 0x10
    be<s32> delfl;                // 0x14
};
GOWC_SIZE(Ctype, 0x18);

struct Numpunct;
struct NumpunctVt : FacetVt {
    char (*decimal_point)(const Numpunct* self);                       // 0x08
    char (*thousands_sep)(const Numpunct* self);                       // 0x0c
    StdString* (*grouping)(StdString* ret, const Numpunct* self);      // 0x10
    StdString* (*falsename)(StdString* ret, const Numpunct* self);     // 0x14
    StdString* (*truename)(StdString* ret, const Numpunct* self);      // 0x18
};
struct Numpunct : Facet {
    bep<char> grouping;    // 0x08
    char dp;               // 0x0c
    char kseparator;       // 0x0d
    u8 _pad0e[2];
    bep<char> falsename;   // 0x10
    bep<char> truename;    // 0x14
};
GOWC_SIZE(Numpunct, 0x18);

struct StreamPos {
    be<s32> off;       // 0x00
    u8 fpos[12];       // 0x04
    u8 mystate[8];     // 0x10
};
GOWC_SIZE(StreamPos, 0x18);

struct StreambufVt {
    void (*dtor)(Streambuf* self);                                                // 0x00
    void (*destroy)(Streambuf* self);                                             // 0x04
    void (*lock)(Streambuf* self);                                                // 0x08
    void (*unlock)(Streambuf* self);                                              // 0x0c
    s32 (*overflow)(Streambuf* self, s32 c);                                      // 0x10
    s32 (*pbackfail)(Streambuf* self, s32 c);                                     // 0x14
    s32 (*showmanyc)(Streambuf* self);                                            // 0x18
    s32 (*underflow)(Streambuf* self);                                            // 0x1c
    s32 (*uflow)(Streambuf* self);                                                // 0x20
    s32 (*xsgetn)(Streambuf* self, char* p, s32 count);                           // 0x24
    s32 (*xsputn)(Streambuf* self, const char* p, s32 count);                     // 0x28
    StreamPos* (*seekoff)(StreamPos* ret, Streambuf* self, s32 off, s32 way, u32 which);   // 0x2c
    StreamPos* (*seekpos)(StreamPos* ret, Streambuf* self, StreamPos pos, u32 which);      // 0x30
    Streambuf* (*setbuf)(Streambuf* self, char* p, s32 count);                    // 0x34
    s32 (*sync)(Streambuf* self);                                                 // 0x38
    void (*imbue)(Streambuf* self, const Locale* loc);                            // 0x3c
};

struct Streambuf {
    bep<const StreambufVt> vt;     // 0x00
    be<u32> mylock;                // 0x04
    bep<char> gfirst;              // 0x08
    bep<char> pfirst;              // 0x0c
    bep<bep<char>> igfirst;        // 0x10
    bep<bep<char>> ipfirst;        // 0x14
    bep<char> gnext;               // 0x18
    bep<char> pnext;               // 0x1c
    bep<bep<char>> ignext;         // 0x20
    bep<bep<char>> ipnext;         // 0x24
    bep<char> gend;                // 0x28
    bep<char> pend;                // 0x2c
    bep<bep<char>> igend;          // 0x30
    bep<bep<char>> ipend;          // 0x34
    bep<Locale> plocale;           // 0x38
    u8 _pad3c[4];
    be<s64> gcount;                // 0x40
    be<s64> gcount2;               // 0x48
    bep<be<s64>> igcount;          // 0x50
    bep<be<s64>> igcount2;         // 0x54
};
GOWC_OFFSET(Streambuf, plocale, 0x38);
GOWC_OFFSET(Streambuf, gcount, 0x40);
GOWC_OFFSET(Streambuf, igcount, 0x50);
GOWC_SIZE(Streambuf, 0x58);

enum : u32 {
    kSbAllocated = 1,
    kSbConstant = 2,
    kSbNoread = 4,
    kSbAppend = 8,
};

struct StringBuf : Streambuf {
    bep<char> seekhigh;   // 0x58
    be<u32> mystate;      // 0x5c
    u8 _pad60[8];         // 0x60
};
GOWC_SIZE(StringBuf, 0x68);

struct IosVt {
    void (*dtor)(Ios* self);      // 0x00
    void (*destroy)(Ios* self);   // 0x04
};

struct Ios {
    bep<const IosVt> vt;     // 0x00
    be<s32> stdstr;          // 0x04
    be<u32> state;           // 0x08
    be<u32> except;          // 0x0c
    be<u32> fmtfl;           // 0x10
    be<s32> prec;            // 0x14
    be<s32> wide;            // 0x18
    bep<void> arr;           // 0x1c
    bep<void> calls;         // 0x20
    bep<Locale> ploc;        // 0x24
    bep<Streambuf> strbuf;   // 0x28
    bep<OStream> tiestr;     // 0x2c
    char fillch;             // 0x30
    u8 _pad31[3];
};
GOWC_OFFSET(Ios, ploc, 0x24);
GOWC_OFFSET(Ios, fillch, 0x30);
GOWC_SIZE(Ios, 0x34);

enum : u32 {
    kIosUnitbuf = 0x2,
    kIosUppercase = 0x4,
    kIosShowbase = 0x8,
    kIosShowpoint = 0x10,
    kIosShowpos = 0x20,
    kIosLeft = 0x40,
    kIosInternal = 0x100,
    kIosAdjustfield = 0x1c0,
    kIosOct = 0x400,
    kIosHex = 0x800,
    kIosBasefield = 0xe00,
    kIosScientific = 0x1000,
    kIosFixed = 0x2000,
    kIosFloatfield = 0x3000,
    kIosBoolalpha = 0x4000,
    kIosBadbit = 4,
    kIosFailbit = 2,
};

struct OStreamVt {
    void (*dtor)(OStream* self);      // 0x00
    void (*destroy)(OStream* self);   // 0x04
};

template <class Slots>
struct alignas(8) VbaseVt {
    u32 _pad;
    be<s32> vbase;
    be<s32> top;
    be<u32> rtti;
    Slots slots;
};

struct StdOStream {
    bep<const OStreamVt> vt;   // 0x00
};

struct OStringStream : OStream {
    u8 _pad04[4];
    StringBuf sb;   // 0x08
    Ios ios;        // 0x70
};
GOWC_SIZE(OStringStream, 0xa8);   // 0xa4

struct OStreambufIter {
    u8 failed;   // 0x00
    u8 _pad[3];
    bep<Streambuf> sb;   // 0x04
};
GOWC_SIZE(OStreambufIter, 8);

struct NumPut;
struct NumPutVt : FacetVt {
    OStreambufIter* (*put_b)(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase, char fill,
                             bool v);    // 0x08
    OStreambufIter* (*put_l)(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase, char fill,
                             s32 v);     // 0x0c
    OStreambufIter* (*put_ul)(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase, char fill,
                              u32 v);    // 0x10
    OStreambufIter* (*put_ll)(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase, char fill,
                              s64 v);    // 0x14
    OStreambufIter* (*put_ull)(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase,
                               char fill, u64 v);   // 0x18
    OStreambufIter* (*put_d)(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase, char fill,
                             double v);  // 0x1c
    OStreambufIter* (*put_ld)(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase, char fill,
                              double v); // 0x20
    OStreambufIter* (*put_p)(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase, char fill,
                             u64 v);     // 0x24
};
struct NumPut : Facet {
    be<u32> cvt_page;       // 0x08
    be<u32> cvt_mbcurmax;   // 0x0c
};
GOWC_SIZE(NumPut, 0x10);

inline Ios* stream_ios_of(const OStream* os) {
    auto* vt = reinterpret_cast<const u8*>(os->vt.get());
    s32 off = *reinterpret_cast<const be<s32>*>(vt - 12);
    return reinterpret_cast<Ios*>(const_cast<u8*>(reinterpret_cast<const u8*>(os)) + off);
}

void locale_destruct(Locale* self);                                              // 0x43c324
const Numpunct* use_numpunct(const Locale* loc);                                 // 0x43e1a8
OStream* ostream_put_string(OStream* os, const StdString* s);                    // 0x43d3a0
OStream* ostream_put_cstr(OStream* os, const char* s);                           // 0x43dc60
void ostringstream_construct(OStringStream* self, u32 mode);                     // 0x43e4e0
void ostringstream_destruct(OStringStream* self);                                // 0x442fb8
void ostringstream_destroy(OStringStream* self);                                 // 0x442dc4
void stringbuf_destruct(Streambuf* self);                                        // 0x4424a8
OStreambufIter* num_put_iput(OStreambufIter* ret, const void* self, OStreambufIter dest, Ios* iosbase,
                             char fill, char* buf, u32 count);                   // 0x43ece8
StdString* string_append(StdString* s, const char* p, u32 n);                    // 0x43fd30
const NumPut* use_num_put(const Locale* loc);
OStream* ostream_put_int(OStream* os, s32 value);
void ostringstream_str(const OStringStream* os, StdString* result);

extern const VbaseVt<OStreamVt> g_ostringstream_vt;   // 0x4d9e64
extern const StreambufVt g_stringbuf_vt;             // 0x4d9ef0

}
