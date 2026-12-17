#pragma once
#include "gowc/types.h"
#include "gow1/render/shared_count.h"

namespace gowc::fx {

using render::SharedCount;
using render::SharedCountVt;
using render::SharedPtr;
using render::shared_release;

struct Vec3 {
    be<f32> x, y, z;
};
GOWC_SIZE(Vec3, 0x0c);

struct EvalCtx {
    bep<s32> rng;   // +0x00
};

struct EvalLoadCtx {
    bep<void> reader;     // +0x00
    bep<void> factories;  // +0x04
    be<u32> flags;        // +0x08
};
GOWC_SIZE(EvalLoadCtx, 0x0c);

struct EvalBase;
struct EvalBaseVt {
    void (*dtor)(EvalBase* self);                         // 0x00
    void (*destroy)(EvalBase* self);                      // 0x04
    void (*load)(EvalBase* self, EvalLoadCtx* ctx, u32);   // 0x08
    void (*slot_0c)(EvalBase* self, ...);                 // 0x0c
    void (*slot_10)(EvalBase* self, ...);                 // 0x10
    void (*slot_14)(EvalBase* self, ...);                 // 0x14
    void (*slot_18)(EvalBase* self, ...);                 // 0x18
    void (*slot_1c)(EvalBase* self, ...);                 // 0x1c
    void (*slot_20)(EvalBase* self, ...);                 // 0x20
};
struct EvalBase {
    bep<const EvalBaseVt> vt;   // +0x00
};

using EvalSlot = void (*)(EvalBase* self, ...);
struct EvalVt : EvalBaseVt {
    EvalSlot slot_24;   // 0x24
    EvalSlot slot_28;   // 0x28
    EvalSlot slot_2c;   // 0x2c
};
static_assert(sizeof(EvalVt) == 12 * sizeof(void*));

struct FloatEval : EvalBase {};
struct FloatEvalVt : EvalBaseVt {
};
inline f32 eval_float(FloatEval* e, EvalCtx* ctx) {
    using Fn = f32 (*)(FloatEval*, EvalCtx*);
    return reinterpret_cast<Fn>(e->vt->slot_20)(e, ctx);
}

struct VectorEval : EvalBase {};
inline void eval_vector(f32* out, VectorEval* e, EvalCtx* ctx) {
    using Fn = void (*)(f32*, VectorEval*, EvalCtx*);
    reinterpret_cast<Fn>(e->vt->slot_20)(out, e, ctx);
}

struct ColorEval : EvalBase {};
inline void eval_color(f32* out4, ColorEval* e, EvalCtx* ctx) {
    using Fn = void (*)(f32*, ColorEval*, EvalCtx*);
    reinterpret_cast<Fn>(e->vt->slot_20)(out4, e, ctx);
}

template <class T>
inline void release_eval(SharedPtr<T>& p) {
    if (SharedCount* pn = p.pn.get()) shared_release(pn);
    p.px = nullptr;
    p.pn = nullptr;
}

struct EvalInputSlot {
    bep<void> a;       // +0x00
    bep<void> b;       // +0x04
    u8 flag;           // +0x08
    u8 live;           // +0x09
    u8 _0a[2];
    u8 _0c[8];
    be<u32> _14;       // +0x14
    be<u32> _18;       // +0x18
    be<u32> _1c;       // +0x1c
};
GOWC_SIZE(EvalInputSlot, 0x20);

extern const EvalBaseVt g_eval_base_vt;   // 0x4d9468
u32 eval_base_ret0(EvalBase*, ...);
void eval_base_dtor(EvalBase* self);      // 0x408580
void eval_base_destroy(EvalBase* self);   // 0x408550
void eval_base_nop(EvalBase*, ...);       // 0x40852c

inline const SharedCountVt& g_eval_shared_float_vt = render::g_shared_count_eval_float_vt;     // 0x4d94b0
inline const SharedCountVt& g_eval_shared_vector_vt = render::g_shared_count_eval_vector_vt;   // 0x4d8380
inline const SharedCountVt& g_eval_shared_color_vt = render::g_shared_count_eval_color_vt;     // 0x4d8360
inline const SharedCountVt& g_eval_shared_bool_vt = render::g_shared_count_eval_bool_vt;       // 0x4d9490

struct EvalBinWriter {
    bep<void> _00;
    bep<u8> buf;     // +0x04
    be<u32> base;    // +0x08
    be<u32> cursor;  // +0x0c
};
GOWC_OFFSET(EvalBinWriter, cursor, 0x0c);

inline void eval_write_be_u32(u8* dst, u32 value) {
    be<u32> be_v = value;
    dst[0] = reinterpret_cast<const u8*>(&be_v)[0];
    dst[1] = reinterpret_cast<const u8*>(&be_v)[1];
    dst[2] = reinterpret_cast<const u8*>(&be_v)[2];
    dst[3] = reinterpret_cast<const u8*>(&be_v)[3];
}

inline u32 eval_serialize_header(void* obj, u32 nbytes, EvalBinWriter* w, void* helper) {
    using HelperFn = u32 (*)(void*, EvalBinWriter*, void*);
    const void* hvt = *reinterpret_cast<bep<const void>*>(helper);
    auto* slot0 = reinterpret_cast<const void* const*>(hvt)[0];
    u32 tag = reinterpret_cast<HelperFn>(const_cast<void*>(slot0))(helper, w, obj);

    u32 cur = u32(w->cursor);
    u8* buf = w->buf.get();
    while ((cur & 3) != 0) {
        buf[cur] = 0xcd;
        cur = u32(w->cursor) + 1;
        w->cursor = cur;
    }
    for (u32 i = 0; i < nbytes; ++i) buf[cur + i] = reinterpret_cast<const u8*>(obj)[i];
    w->cursor = cur + nbytes;
    eval_write_be_u32(buf + cur, tag);
    return cur;
}

inline u32 eval_serialize_child_tag(EvalBase* child, EvalBinWriter* w, void* helper) {
    if (!child) return 0;
    using SerFn = u32 (*)(EvalBase*, EvalBinWriter*, void*);
    const EvalBaseVt* vt = child->vt.get();
    return reinterpret_cast<SerFn>(vt->slot_14)(child, w, helper);
}

EvalBase* factory_create_child(EvalLoadCtx* ctx, u32 vt_byte_off, u32 hash, u16 size, u32 arg);

template <class T>
inline void bind_shared_child(SharedPtr<T>& slot, T* px, const SharedCountVt* count_vt) {
    SharedCount* old = slot.pn.get();
    slot.px = px;
    slot.pn = render::shared_count_new(px, count_vt);
    if (old) shared_release(old);
}

s32 eval_load_child(EvalBase* child, EvalLoadCtx* ctx, u16 size, u32 arg);   // 0x2bdb14
struct EvalRangeOut;
void eval_range_float(EvalBase* self, EvalRangeOut* out);        // 0x2bdc9c
void eval_range_bool(EvalBase* self, EvalRangeOut* out);         // 0x2bdeb0
void eval_range_vector(EvalBase* self, EvalRangeOut* out);       // 0x2bde64
void eval_range_color(EvalBase* self, EvalRangeOut* out);        // 0x2bde18
void eval_range_pve_motion(EvalBase* self, EvalRangeOut* out);   // 0x2bddcc
void eval_range_pve_emit(EvalBase* self, EvalRangeOut* out);     // 0x2bdd80
void eval_range_6(EvalBase* self, EvalRangeOut* out);            // 0x2bdd34
void eval_range_ude(EvalBase* self, EvalRangeOut* out);          // 0x2bdce8

}
