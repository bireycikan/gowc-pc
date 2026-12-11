#include <cmath>
#include <cstring>

#include "gow1/engine/frame_registry.h"
#include "gow1/engine/stopwatch.h"
#include "gow1/libm/libm.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" gowc::u8 g_006d2120[0x14];

namespace gowc::render {

// @gow1 001a649c @gow2 0029cf88
void invoke_callback5(u32 a, u32 b, u32 c, u32 d, u32 e, void (*fn)(u32, u32, u32, u32, u32)) { fn(a, b, c, d, e); }

}

namespace gowc::engine {

// @gow1 001705ec @gow2 00266344
const be<u32>* tag_chain_end(const be<u32>* p) {
    for (;;) {
        const u32 w = *p;
        if ((w & 0xf0000000u) == 0x70000000u) return p;
        p = ptr<be<u32>>(addr_of(p) + ((w << 4) & 0xffff0u) + 0x10);
    }
}

// @gow1 001dce1c @gow2 00263ca8
void fieldtest_reset(u8* f) {
    auto w = [f](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(f + off); };
    w(0x14) = u32(w(0x18));
    w(0x40) = 0x7fffffffu;
    w(0x48) = 0u;
    w(0x10) = 0u;
    w(0x2c) = 0x7fffffffu;
    w(0x28) = 0x7fffffffu;
    w(0x34) = 0u;
    w(0x30) = 0u;
    w(0x44) = 0u;
    w(0x3c) = 0u;
    w(0x38) = 0u;
}

// @gow1 001dcf10 @gow2 002d5c84
void frame_arena_unlist(u32 entry) {
    auto* head = reinterpret_cast<be<u32>*>(g_006d2120);
    u32 n = head[0];
    for (; n != addr_of(head); n = *ptr<be<u32>>(n))
        if (u32(ptr<be<u32>>(n)[2]) == entry) break;
    if (n == addr_of(head)) return;
    auto* node = ptr<be<u32>>(n);
    const u32 prev = node[1];
    *ptr<be<u32>>(prev) = u32(node[0]);
    const u32 next = node[0];
    node[0] = 0u;
    ptr<be<u32>>(next)[1] = prev;
    node[1] = 0u;
    mem::pool_free(mem::g_heaps.pool_12.get(), node);
}

// @gow1 001dce5c @gow2 00263ce8
void fieldtest_sample(u8* f, u32 a, u32 b, u32 c) {
    auto w = [f](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(f + off); };
    const s32 left = s32(w(0x14)) - 1;
    w(0x38) = u32(w(0x38)) + b;
    w(0x3c) = u32(w(0x3c)) + c;
    w(0x48) = u32(w(0x48)) + a;
    w(0x10) = u32(w(0x10)) + 1;
    w(0) = a;
    w(4) = b;
    w(8) = c;
    w(0x30) = b;
    w(0x28) = b;
    w(0x34) = c;
    w(0x2c) = c;
    w(0x44) = a;
    w(0x40) = a;
    w(0x14) = u32(left);
    if (left > 0) return;
    fieldtest_reset(f);
    w(0x14) = u32(w(0x18));
}

// @gow1 001bbacc @gow2 002b08c0
ObjHdr* frame_def_make(const u8* rec) {
    auto* def = ptr<const ObjDef>(frame_get(current_frame(), reinterpret_cast<const char*>(rec + 8)));
    ObjClass* c = g_006cffd0[obj_class(def->id)];
    ObjHdr* o = c->vt->create(c, def);
    ObjClass* oc = obj_class_of(o);
    oc->vt->activate(oc, o);
    return o;
}

}

namespace gowc::engine {

// @gow1 00272e78 @gow2 001942f0 @gow1 00272eb4 @gow2 0019432c
void timed_value_construct(u8* t, u32 a, f64 b, f64 c) {
    *reinterpret_cast<be<u32>*>(t) = a;
    *reinterpret_cast<be<f64>*>(t + 8) = b;
    *reinterpret_cast<be<f64>*>(t + 0x10) = c;
    stopwatch_construct(reinterpret_cast<Stopwatch*>(t + 0x18));
}

// @gow1 00267dd0 @gow2 00188de8
f32 point_falloff(const u8* src, const be<f32>* p) {
    auto f = [src](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(src + off)); };
    const f32 dy = f(0x28) - f32(p[1]);
    const f32 dx = f(0x24) - f32(p[0]);
    const f32 dz = f(0x2c) - f32(p[2]);
    const f32 d = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    constexpr f32 kEps = 1.1920929e-07f;
    const f32 dist = d >= kEps ? d : kEps;
    const f32 t = 1.0f - dist / f(0x40);
    return libm::powf(t <= 0.0f ? 0.0f : t, f(0x44));
}

}

namespace gowc::render {

// @gow1 00267ea8 @gow2 00188ec0
be<f32>* sphere_box(be<f32>* out, const u8* m) {
    const auto* s = reinterpret_cast<const be<f32>*>(m);
    const f32 r = s[0x40 / 4], cx = s[0x24 / 4], cy = s[0x28 / 4], cz = s[0x2c / 4];
    out[5] = r + cz;
    out[3] = r + cx;
    out[4] = r + cy;
    out[2] = cz - r;
    out[1] = cy - r;
    out[0] = cx - r;
    return out;
}

// @gow1 002199f0 @gow2 0016b6f0
u32 prim_triangle_count(s32 type, u32 count) {
    switch (type) {
    case 0: return count / 3;
    case 1:
    case 2: return count - 2;
    case 3: return count >> 1;
    default: return 0;
    }
}

// @gow1 002215f4 @gow2 00171334
void four_vectors_clear(u8* o) {
    for (u32 off = 0; off <= 0x30; off += 0x10) {
        auto* w = reinterpret_cast<be<u32>*>(o + off);
        if (u32(w[2]) != u32(w[1])) w[2] = u32(w[1]);
    }
}

// @gow1 00216a98 @gow2 00168798
void mesh_set_stream(u8* mesh, s32 i, u16 kind, u16 stride, u32 data, u32 offset) {
    auto* e = mesh + 8 + 16 * i;
    *reinterpret_cast<be<u16>*>(e + 0xe) = kind;
    *reinterpret_cast<be<u32>*>(e + 0) = data;
    *reinterpret_cast<be<u32>*>(e + 4) = offset;
    *reinterpret_cast<be<u32>*>(e + 8) = 0u;
    *reinterpret_cast<be<u16>*>(e + 0xc) = stride;
    const u32 bit = i > 1 ? 1u : 0u;
    auto* f = reinterpret_cast<be<u32>*>(mesh + 0xa8);
    *f = data != 0 ? (u32(*f) | bit) : (u32(*f) & ~bit);
}

// @gow1 0021a468 @gow2 0016c168
void strided_copy(const u8* src, u8* dst, u32 size, s32 count, s32 stride) {
    for (s32 i = 0; i < count; i++) {
        std::memcpy(dst, src, size);   // @lib gow1 0031c028 memcpy
        src += size;
        dst += stride;
    }
}

// @gow1 00267c70 @gow2 00188c88 @gow1 00267d20 @gow2 00188d38
void light_record_fill(u8* out, const u8* m, u32 word, const be<f32>* point, f32 a, f32 b, const be<f32>* p,
                       const be<f32>* q, f32 c, u8 flag, f32 d) {
    std::memcpy(out, m, 0x30);
    auto* o = reinterpret_cast<be<f32>*>(out);
    o[0x34 / 4] = f32(point[0]);
    o[0x38 / 4] = f32(point[1]);
    o[0x3c / 4] = f32(point[2]);
    *reinterpret_cast<be<u32>*>(out + 0x30) = word;
    o[0x40 / 4] = a;
    o[0x44 / 4] = b;
    o[0x4c / 4] = d;
    o[0x54 / 4] = f32(*p);
    out[0x48] = flag;
    o[0x5c / 4] = c;
    o[0x58 / 4] = f32(*q);
    out[0x50] = 0;
}

}
