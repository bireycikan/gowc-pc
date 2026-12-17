#include <cmath>
#include <climits>
#include <cstring>

#include "gowc/types.h"
#include "gow2/render/effects.h"

namespace gowc::render {

void warp_buffers_construct(WarpBuffers* w);   // 0x2cc8a4
void warp_buffers_destruct(WarpBuffers* w);    // 0x2ca8ec

namespace {

f32 getf(const u8* b, u32 off) { return *reinterpret_cast<const be<f32>*>(b + off); }
void setf(u8* b, u32 off, f32 v) { *reinterpret_cast<be<f32>*>(b + off) = v; }
s16 geth(const u8* b, u32 off) { return s16(u16(*reinterpret_cast<const be<u16>*>(b + off))); }
void seth(u8* b, u32 off, u32 v) { *reinterpret_cast<be<u16>*>(b + off) = u16(v); }

s32 trunc_s32(f32 v) {
    if (std::isnan(v)) return INT32_MIN;
    if (v >= 2147483648.0f) return INT32_MAX;
    if (v < -2147483648.0f) return INT32_MIN;
    return s32(v);
}

void lerp_f(u8* out, const u8* a, const u8* b, u32 off, f32 t) {
    const f32 av = getf(a, off);
    setf(out, off, std::fmaf(t, getf(b, off) - av, av));
}
void lerp_fs(u8* out, const u8* a, const u8* b, u32 off, u32 n, f32 t) {
    for (u32 i = 0; i < n; ++i) lerp_f(out, a, b, off + i * 4, t);
}
void lerp_h(u8* out, const u8* a, const u8* b, u32 off, f32 t) {
    const s32 d = s32(geth(b, off)) - s32(geth(a, off));
    seth(out, off, u32(trunc_s32(t * f32(d))) + u16(geth(a, off)));
}

}

// @gow2 002c8074
u32 warp_state_same2(const u8* a, const u8* b) {
    for (u32 i = 1; i < 6; ++i)
        if (a[i] != b[i]) return 0;
    return a[6] == b[6] ? 1 : 0;
}

// @gow2 002c7924
void warp_lerp1_2(u8* out, const u8* a, const u8* b, f32 t) {
    out[0] = a[0];
    out[1] = a[1];
    lerp_fs(out, a, b, 4, 6, t);
}
// @gow2 002c79bc
void warp_lerp2_2(u8* out, const u8* a, const u8* b, f32 t) { lerp_fs(out, a, b, 0, 2, t); }
// @gow2 002c7a08
void warp_lerp3_2(u8* out, const u8* a, const u8* b, f32 t) {
    lerp_h(out, a, b, 0, t);
    lerp_h(out, a, b, 2, t);
    lerp_fs(out, a, b, 4, 5, t);
}
// @gow2 002c7b24
void warp_lerp4_2(u8* out, const u8* a, const u8* b, f32 t) { lerp_fs(out, a, b, 0, 8, t); }
// @gow2 002cbd40
void warp_lerp5_2(u8* out, const u8* a, const u8* b, f32 t) { lerp_fs(out, a, b, 0, 8, t); }
// @gow2 002cbf34
void warp_lerp6_2(u8* out, const u8* a, const u8* b, f32 t) {
    lerp_fs(out, a, b, 0x30, 3, t);
    lerp_fs(out, a, b, 0x40, 3, t);
    lerp_fs(out, a, b, 0, 12, t);
    lerp_f(out, a, b, 0x3c, t);
}
// @gow2 002cbdec
void warp_lerp7_2(u8* out, const u8* a, const u8* b, f32 t) {
    lerp_fs(out, a, b, 0, 12, t);
    lerp_fs(out, a, b, 0x30, 3, t);
}
// @gow2 002c7e38
void warp_lerp8_2(u8* out, const u8* a, const u8* b, f32 t) {
    for (u32 i = 0; i < 4; ++i) lerp_h(out, a, b, i * 2, t);
}
// @gow2 002c7f80
void warp_lerp9_2(u8* out, const u8* a, const u8* b, f32 t) { lerp_fs(out, a, b, 0, 8, t); }

// @gow2 002caaa4
WarpBuffers* warp_buffers_copy2(WarpBuffers* dst, WarpBuffers* src) {
    std::memcpy(dst->_00, src->_00, 0x10);
    std::memcpy(dst->buf(0), src->buf(0), 10);
    std::memcpy(dst->buf(8), src->buf(8), 8);
    std::memcpy(dst->buf(9), src->buf(9), 0x20);
    static const u32 sizes[8] = {0, 0x1c, 8, 0x18, 0x20, 0x20, 0x50, 0x3c};
    static const int order[7] = {1, 2, 3, 5, 4, 6, 7};
    for (int i : order)
        if (const u8* s = src->buf(i)) std::memcpy(dst->buf(i), s, sizes[i]);
    dst->ready = src->ready;
    return dst;
}

// @gow2 002caf04
void warp_copy_faded2(WarpBuffers* src, WarpBuffers* dst, f32 f) {
    warp_buffers_copy2(dst, src);
    dst->ready = u8(trunc_s32(f32(src->ready) * f));
}

// @gow2 002cc10c
s32 warp_blend2(WarpBuffers* a, WarpBuffers* b, WarpBuffers* out, f32 t) {
    if (!warp_state_same2(a->buf(0), b->buf(0))) {
        if (t < 0.5f)
            warp_copy_faded2(a, out, std::fmaf(t, -2.0f, 1.0f));
        else
            warp_copy_faded2(b, out, (t + t) - 1.0f);
        return 0;
    }
    std::memcpy(out->buf(0), a->buf(0), 10);
    warp_lerp8_2(out->buf(8), a->buf(8), b->buf(8), t);
    warp_lerp9_2(out->buf(9), a->buf(9), b->buf(9), t);
    switch (out->buf(0)[1]) {
    case 1: warp_lerp1_2(out->buf(1), a->buf(1), b->buf(1), t); break;
    case 2: warp_lerp2_2(out->buf(2), a->buf(2), b->buf(2), t); break;
    case 3: warp_lerp3_2(out->buf(3), a->buf(3), b->buf(3), t); break;
    case 4: warp_lerp4_2(out->buf(4), a->buf(4), b->buf(4), t); break;
    default: break;
    }
    switch (out->buf(0)[2]) {
    case 1: warp_lerp5_2(out->buf(5), a->buf(5), b->buf(5), t); break;
    case 2: warp_lerp6_2(out->buf(6), a->buf(6), b->buf(6), t); break;
    case 3: warp_lerp7_2(out->buf(7), a->buf(7), b->buf(7), t); break;
    default: break;
    }
    const u32 ar = a->ready;
    out->ready = u8(u32(trunc_s32(t * f32(s32(u32(b->ready) - ar)))) + ar);
    return 1;
}

namespace {
WarpBuffers g_mix_group2, g_mix_total2;
WarpBuffers* key_set(const EffectKey* k) { return ptr<WarpBuffers>(u32(k->owner)); }
}

// @gow2 0042d7a4
s32 warp_from_keys2(WarpBuffers* out, EffectKey* k) {
    WarpBuffers* group_set = &g_mix_group2;
    WarpBuffers* total_set = &g_mix_total2;
    warp_buffers_construct(group_set);
    warp_buffers_construct(total_set);
    f32 total = 0.0f;
    s32 mixed = 0;
    WarpBuffers* cur = nullptr;
    if (k) {
        WarpBuffers* acc = nullptr;
        for (;;) {
            const s32 number = k->key;
            cur = nullptr;
            f32 sum = 0.0f;
            do {
                sum += f32(k->value);
                if (cur) {
                    warp_blend2(cur, key_set(k), group_set, f32(k->value) / sum);
                    mixed = 1;
                    cur = group_set;
                } else {
                    cur = key_set(k);
                }
                k = k->next.get();
            } while (k && s32(k->key) == number);
            total += sum;
            const f32 w = sum <= 1.0f ? sum : 1.0f;
            if (acc) {
                warp_blend2(acc, cur, total_set, w);
                mixed = 1;
                acc = total_set;
                if (!k) {
                    cur = total_set;
                    break;
                }
            } else {
                if (!k) break;
                warp_buffers_copy2(total_set, cur);
                acc = total_set;
            }
        }
        if (!(total <= 0.9999f)) {
            warp_buffers_copy2(out, cur);
            warp_buffers_destruct(total_set);
            warp_buffers_destruct(group_set);
            return mixed;
        }
    }
    warp_copy_faded2(cur, out, total);
    warp_buffers_destruct(total_set);
    warp_buffers_destruct(group_set);
    return mixed;
}

}
