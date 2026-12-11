#pragma once
#include "gowc/types.h"
#include "sdk/libc/ps3std/string.h"

namespace gowc::ps3std {

struct LocFacet;
struct LocFacetVt {
    void (*dtor)(LocFacet* self);      // 0x00
    void (*destroy)(LocFacet* self);   // 0x04
};

struct LocFacet {
    bep<const LocFacetVt> vt;   // 0x00
    be<s32> refs;               // 0x04
};
GOWC_SIZE(LocFacet, 8);

struct Locimp : LocFacet {
    bep<bep<LocFacet>> facetvec;   // 0x08
    be<u32> facetcount;            // 0x0c
    be<s32> catmask;               // 0x10
    u8 xparent;                    // 0x14
    u8 _pad15[3];
    string name;                   // 0x18
};
GOWC_SIZE(Locimp, 0x34);

struct Locale {
    bep<Locimp> ptr;   // 0x00
};
GOWC_SIZE(Locale, 4);

struct TimeInfo {
    bep<const char> am_pm;        // 0x00
    bep<const char> days;         // 0x04
    bep<const char> abday;        // 0x08
    bep<const char> day;          // 0x0c
    bep<const char> months;       // 0x10
    bep<const char> abmon;        // 0x14
    bep<const char> mon;          // 0x18
    bep<const char> formats[10];  // 0x1c
    bep<const char> era;          // 0x44
    bep<const char> alt_digits;   // 0x48
    bep<const char> isdst;        // 0x4c
    bep<const char> tzone;        // 0x50
};
GOWC_SIZE(TimeInfo, 0x54);

struct Locinfo {
    be<s32> lock;              // 0x00
    TimeInfo times;            // 0x04
    string oldlocname;         // 0x58
    string newlocname;         // 0x74
};
GOWC_OFFSET(Locinfo, oldlocname, 0x58);
GOWC_OFFSET(Locinfo, newlocname, 0x74);
GOWC_SIZE(Locinfo, 0x90);

struct Lconv {
    bep<const char> currency_symbol;     // 0x00
    bep<const char> int_curr_symbol;     // 0x04
    bep<const char> mon_decimal_point;   // 0x08
    bep<const char> mon_grouping;        // 0x0c
    bep<const char> mon_thousands_sep;   // 0x10
    bep<const char> negative_sign;       // 0x14
    bep<const char> positive_sign;       // 0x18
    char frac[14];                       // 0x1c
    u8 _pad2a[2];
    bep<const char> decimal_point;       // 0x2c
    bep<const char> grouping;            // 0x30
    bep<const char> thousands_sep;       // 0x34
    bep<const char> frac_grouping;       // 0x38
    bep<const char> frac_sep;            // 0x3c
    bep<const char> false_name;          // 0x40
    bep<const char> true_name;           // 0x44
    bep<const char> no;                  // 0x48
    bep<const char> yes;                 // 0x4c
    bep<const void> w_frac_grouping;     // 0x50
    bep<const void> w_frac_sep;          // 0x54
};
GOWC_OFFSET(Lconv, decimal_point, 0x2c);
GOWC_OFFSET(Lconv, false_name, 0x40);
GOWC_SIZE(Lconv, 0x58);

struct CTables {
    be<s16> ctype[257];
    be<s16> lower[257];
    be<s16> upper[257];
};
extern const CTables g_c_tables;

extern be<u32> g_locale_id_cnt;

void lock_stdio_slot(s32 idx);
void unlock_stdio_slot(s32 idx);
void lock_file(void* f);
void unlock_file(void* f);
void locks_init();
void locks_fini();
const be<s16>* get_ptolower();
const be<s16>* get_ptoupper();

void facet_incref(LocFacet* f);
void facet_release(LocFacet* f);

Locimp* get_global_locale();
void set_global_locale(Locimp* imp);
void locimp_construct(Locimp* self, bool transparent);
void locimp_destruct(LocFacet* self);
void locimp_destroy(LocFacet* self);
Locimp* locale_init();
const Locale* locale_classic();
Locale* locale_construct(Locale* self);
Locale* locale_empty(Locale* ret);
void locale_destruct(Locale* self);
bool locale_equal(const Locale* self, const Locale* right);
LocFacet* locale_getfacet(const Locale* self, u32 id);
void facet_register(LocFacet* f);
void facet_tidy_all();

Locinfo* locinfo_construct(Locinfo* self, const char* name);
void locinfo_destruct(Locinfo* self);

const TimeInfo* get_times();
const char* setlocale_c(s32 cat, const char* name);
Lconv* localeconv_c();

struct RecLock;
void mutex_construct(bep<RecLock>* m);
void mutex_destruct(bep<RecLock>* m);
void mutex_lock(bep<RecLock>* m);
void mutex_unlock(bep<RecLock>* m);

}
