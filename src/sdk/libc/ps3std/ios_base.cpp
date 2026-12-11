#include "sdk/libc/ps3std/ios_base.h"

#include "gow1/mem/heap.h"
#include "sdk/libc/ps3std/exception.h"
#include "sdk/libc/ps3std/locale.h"

namespace gowc::ps3std {

namespace {

constexpr u32 kStatmask = 0x17;
constexpr u32 kBadbit = 0x4;
constexpr u32 kFailbit = 0x2;
constexpr s32 kLockStream = 2;

struct FnArray {
    bep<FnArray> next;       // 0x00
    be<s32> index;           // 0x04
    bfn<IosCallback> pfn;    // 0x08
};
GOWC_SIZE(FnArray, 0xc);

FnArray* calls_of(const IosBase* ios) { return static_cast<FnArray*>(ios->calls.get()); }

bool g_stub_ready = false;
IosArray g_stub;

}

StdStreamTable g_std_streams;   // @gow1 00811790 @gow2 0083ad00

const IosBaseVt g_ios_base_vt = {   // @gow1 004da150 @gow2 00518ce8
    ios_base_destruct, ios_base_destroy,
};

// @gow1 00333e88 @gow2 00382c40
void ios_callfns(IosBase* self, s32 event) {
    for (FnArray* p = calls_of(self); p; p = p->next) p->pfn.get()(event, self, p->index);
}

// @gow1 00333f10 @gow2 00382cc8
void ios_tidy(IosBase* self) {
    ios_callfns(self, kEraseEvent);
    for (IosArray* p = self->arr; p;) {
        IosArray* next = p->next;
        mem::free_checked(p);
        p = next;
    }
    self->arr = nullptr;
    for (FnArray* p = calls_of(self); p;) {
        FnArray* next = p->next;
        mem::free_checked(p);
        p = next;
    }
    self->calls = nullptr;
}

// @gow1 00333fa8 @gow2 00382d60
void ios_register_callback(IosBase* self, IosCallback* fn, s32 index) {
    auto* node = static_cast<FnArray*>(mem::alloc(sizeof(FnArray)));
    if (node) {
        node->next = calls_of(self);
        node->index = index;
        node->pfn = fn;
    }
    self->calls = node;
}

static bool ios_base_teardown(IosBase* self) {
    self->vt = &g_ios_base_vt;
    s32 idx = self->stdstr;
    if (idx != 0) {
        s8 left = s8(g_std_streams.refs[idx] - 1);
        g_std_streams.refs[idx] = u8(left);
        if (0 < left) return false;
    }
    ios_tidy(self);
    return true;
}

static void delete_ploc(IosBase* self) {
    if (Locale* loc = self->ploc) {
        locale_destruct(loc);
        mem::free_checked(loc);
    }
}

// @gow1 00334010 @gow2 00382dc8 @gow1 003344d0 @gow2 00383288
void ios_base_destruct(IosBase* self) {
    if (ios_base_teardown(self)) delete_ploc(self);
}

// @gow1 00334368 @gow2 00383120
void ios_base_destroy(IosBase* self) {
    if (ios_base_teardown(self)) delete_ploc(self);
    mem::free_checked(self);
}

// @gow1 00334148 @gow2 00382f00
void ios_addstd(IosBase* self) {
    lock_stdio_slot(kLockStream);
    for (self->stdstr = 1; s32(self->stdstr) < 8; self->stdstr = s32(self->stdstr) + 1) {
        IosBase* s = g_std_streams.streams[self->stdstr];
        if (!s || s == self) break;
    }
    s32 idx = self->stdstr;
    g_std_streams.streams[idx] = self;
    g_std_streams.refs[idx] = u8(g_std_streams.refs[idx] + 1);
    unlock_stdio_slot(kLockStream);
}

static void locale_assign(Locale* dst, const Locale* src) {
    if (src->ptr == dst->ptr) return;
    facet_release(dst->ptr);
    dst->ptr = src->ptr;
    facet_incref(dst->ptr);
}

// @gow1 003341f8 @gow2 00382fb0
Locale* ios_imbue(Locale* ret, IosBase* self, const Locale* loc) {
    ret->ptr = self->ploc->ptr;
    facet_incref(ret->ptr);
    locale_assign(self->ploc, loc);
    ios_callfns(self, kImbueEvent);
    return ret;
}

// @gow1 00334608 @gow2 003833c0
void ios_clear(IosBase* self, u32 state, bool reraise) {
    self->state = state & kStatmask;
    u32 hit = u32(self->state) & u32(self->except);
    if (hit == 0 || reraise) return;
    if (hit & kBadbit) throw_fatal("ios_base::badbit set");
    if (hit & kFailbit) throw_fatal("ios_base::failbit set");
    throw_fatal("ios_base::eofbit set");
}

// @gow1 00335214 @gow2 00383fcc
IosArray* ios_findarr(IosBase* self, s32 idx) {
    if (!g_stub_ready) {
        g_stub.vp = nullptr;
        g_stub.next = nullptr;
        g_stub.index = 0;
        g_stub.lo = 0;
        g_stub_ready = true;
    }
    if (idx < 0) {
        ios_clear(self, u32(self->state) | kBadbit, false);
        return &g_stub;
    }
    IosArray* q = nullptr;
    for (IosArray* p = self->arr; p; p = p->next) {
        if (s32(p->index) == idx) return p;
        if (!q && s32(p->lo) == 0 && !p->vp) q = p;
    }
    if (q) {
        q->index = idx;
        return q;
    }
    auto* node = static_cast<IosArray*>(mem::alloc(sizeof(IosArray)));
    if (node) {
        node->next = self->arr;
        node->index = idx;
        node->lo = 0;
        node->vp = nullptr;
    }
    self->arr = node;
    return node;
}

// @gow1 00335388 @gow2 00384140
void ios_init(IosBase* self) {
    auto* loc = static_cast<Locale*>(mem::alloc(sizeof(Locale)));
    if (loc) locale_construct(loc);
    self->calls = nullptr;
    self->except = 0;
    self->wide = 0;
    self->arr = nullptr;
    self->ploc = loc;
    self->fmtfl = kSkipws | kDec;
    self->prec = 6;
    ios_clear(self, 0, false);
}

// @gow1 0033541c @gow2 003841d4
IosBase* ios_copyfmt(IosBase* self, const IosBase* right) {
    if (self == right) return self;
    ios_tidy(self);
    locale_assign(self->ploc, right->ploc);
    self->prec = s32(right->prec);
    self->fmtfl = u32(right->fmtfl);
    self->wide = s32(right->wide);
    self->arr = nullptr;
    for (const IosArray* p = right->arr; p; p = p->next) {
        if (s32(p->lo) != 0 || p->vp) {
            ios_findarr(self, p->index)->lo = s32(p->lo);
            ios_findarr(self, p->index)->vp = p->vp.get();
        }
    }
    for (const FnArray* p = calls_of(right); p; p = p->next) ios_register_callback(self, p->pfn.get(), p->index);
    ios_callfns(self, kCopyfmtEvent);
    self->except = u32(right->except) & kStatmask;
    ios_clear(self, self->state, false);
    return self;
}

// @lib gow1 0033567c std @lib gow2 00384434 std
// @lib gow1 00335fc0 std @lib gow2 00384d78 std
// @lib gow1 0033adf8 std @lib gow2 00389bb0 std
// @lib gow1 0033a9a8 std @lib gow2 00389760 std
// @lib gow1 0033700c _GLOBAL__D @lib gow2 00385dc4 _GLOBAL__D
// @lib gow1 003372a0 _GLOBAL__D @lib gow2 00386058 _GLOBAL__D
// @lib gow1 0033be80 _GLOBAL__D @lib gow2 0038ac38 _GLOBAL__D
void std_streams_replaced() {}

}
