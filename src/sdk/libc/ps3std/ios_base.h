#pragma once
#include "gowc/types.h"

namespace gowc::ps3std {

struct Locale;
struct IosBase;

using IosCallback = void(s32 event, IosBase* ios, s32 index);

struct IosArray {
    bep<IosArray> next;   // 0x00
    be<s32> index;        // 0x04
    be<s32> lo;           // 0x08
    bep<void> vp;         // 0x0c
};
GOWC_SIZE(IosArray, 0x10);

struct IosBaseVt {
    void (*dtor)(IosBase* self);      // 0x00
    void (*destroy)(IosBase* self);   // 0x04
};

struct IosBase {
    bep<const void> vt;   // 0x00
    be<s32> stdstr;       // 0x04
    be<u32> state;        // 0x08
    be<u32> except;       // 0x0c
    be<u32> fmtfl;        // 0x10
    be<s32> prec;         // 0x14
    be<s32> wide;         // 0x18
    bep<IosArray> arr;    // 0x1c
    bep<void> calls;      // 0x20
    bep<Locale> ploc;     // 0x24
};
GOWC_OFFSET(IosBase, ploc, 0x24);
GOWC_SIZE(IosBase, 0x28);

struct StdStreamTable {
    u8 refs[0xc];              // 0x00
    bep<IosBase> streams[9];   // 0x0c
};

enum : s32 { kEraseEvent = 0, kImbueEvent = 1, kCopyfmtEvent = 2 };
enum : u32 { kSkipws = 0x1, kDec = 0x200 };

extern const IosBaseVt g_ios_base_vt;

void ios_callfns(IosBase* self, s32 event);
void ios_tidy(IosBase* self);
void ios_register_callback(IosBase* self, IosCallback* fn, s32 index);
void ios_base_destruct(IosBase* self);
void ios_base_destroy(IosBase* self);
void ios_addstd(IosBase* self);
Locale* ios_imbue(Locale* ret, IosBase* self, const Locale* loc);
void ios_clear(IosBase* self, u32 state, bool reraise);
IosArray* ios_findarr(IosBase* self, s32 idx);
void ios_init(IosBase* self);
IosBase* ios_copyfmt(IosBase* self, const IosBase* right);

}
