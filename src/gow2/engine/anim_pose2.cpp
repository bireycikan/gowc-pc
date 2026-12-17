#include <bit>
#include <cmath>

#include "gowc/types.h"

extern "C" gowc::u8 g_006b9acc[8];

namespace gowc::engine {

namespace {

constexpr f32 kEps = 0.000244140625f;

struct KeyRange2 {
    be<u16> len;     // 0x00
    be<u16> start;   // 0x02
    be<u16> tail;    // 0x04
    be<u16> data;    // 0x06
};

s32 to_s32(f32 v) {
    if (std::isnan(v)) return INT32_MIN;
    if (v >= 2147483648.0f) return INT32_MAX;
    if (v < -2147483648.0f) return INT32_MIN;
    return s32(v);
}
s64 to_s64(f32 v) {
    if (std::isnan(v)) return INT64_MIN;
    if (v >= 9223372036854775808.0f) return INT64_MAX;
    if (v < -9223372036854775808.0f) return INT64_MIN;
    return s64(v);
}

u32 slw(u32 x, u32 n) { return (n & 0x20) ? 0 : x << (n & 0x1f); }
s32 sraw(s32 x, u32 n) { return (n & 0x20) ? (x >> 31) : (x >> (n & 0x1f)); }

u16 rd16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
s16 rds16(const u8* p) { return s16(rd16(p)); }
f32 rdf(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }
u32 rd32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

f32 frames(f32 period, s32 n) { return period * f32(n); }
s32 range_end(const KeyRange2* r) { return s32(u32(r->start) + u32(r->len) + (u32(r->tail) & 0x3fff) - 1); }
u32 range_data(const KeyRange2* r) { return ((u32(r->tail) & 0xc000) << 2) | u32(r->data); }

u32 key_data(const u8* item, const KeyRange2* r, const u8* keys) {
    return addr_of(item) + (u32(item[3]) << 16) + range_data(r) + rd16(keys + 2);
}
const u8* key_shifts(const u8* keys) { return keys + 4 + ((u32(keys[0]) << 1) & 0x1fe); }
u32 bit_index(u32 low) { return u32(std::countr_zero(low)); }

struct KeyPos {
    u32 k;
    u32 left;
    f32 frac;
    f32 frac_e;
};
KeyPos key_pos(f32 t, f32 period, const KeyRange2* r) {
    const f32 inv = 1.0f / period;
    const u32 start = r->start;
    const u32 len = r->len;
    f32 at = t;
    u32 k = u32(to_s32(inv * (t + kEps))) - start;
    if (k >= len) {
        k = len - 1;
        at = period * f32(s32(start + k));
    }
    if (s32(k) < 0) {
        k = 0;
        at = period * f32(start);
    }
    KeyPos p;
    p.k = k;
    f32 scale;
    const f32 base = period * f32(k + start);
    if (k + 2 < len) {
        p.left = 2;
        scale = 1.0f / (period * 1.0f);
    } else {
        p.left = len - k;
        scale = 0.0f;
        if (p.left > 1) scale = 1.0f / (f32(s32(p.left - 1)) * period);
    }
    p.frac = scale * (at - base);
    if (p.frac < 0.0f) {
        p.frac = 0.0f;
        p.frac_e = kEps;
    } else {
        p.frac_e = p.frac + kEps;
    }
    return p;
}

bool between_keys(const KeyPos& p) { return !(p.left <= 1 || p.frac - kEps <= 0.0f || p.frac_e >= 1.0f); }

}

// @gow2 0040f414
void pose_rot_keys_apply2(f32 t, f32 period, const u8* item, be<u32>* target, const u8* range, const u8* keys) {
    const auto* r = reinterpret_cast<const KeyRange2*>(range);
    const KeyPos p = key_pos(t, period, r);
    be<u32>* out = target + rd16(item);
    const u32 stride = u32(keys[1]) * 2;
    const u32 groups = keys[0];
    if (between_keys(p)) {
        const s32 wgt = to_s32(p.frac * 16384.0f);
        const u8* src0 = ptr<u8>(key_data(item, r, keys) + p.k * stride);
        const u8* src1 = src0 + stride;
        u32 n = 0;
        for (u32 g = 0; g < groups; ++g, out += 16) {
            u32 mask = rd16(keys + 4 + g * 2);
            while (mask) {
                const u32 low = mask & (0u - mask);
                mask ^= low;
                const s32 a = rds16(src0 + n * 2);
                const s32 b = rds16(src1 + n * 2);
                out[bit_index(low)] = (u32(a) << 14) + u32(wgt) * u32(b - a);
                ++n;
            }
        }
        return;
    }
    const u8* src = ptr<u8>(key_data(item, r, keys) + p.k * stride + stride * u32(to_s64(p.frac_e)));
    for (u32 g = 0; g < groups; ++g, out += 16) {
        u32 mask = rd16(keys + 4 + g * 2);
        while (mask) {
            const u32 low = mask & (0u - mask);
            mask ^= low;
            out[bit_index(low)] = u32(s32(rds16(src))) << 14;
            src += 2;
        }
    }
}

// @gow2 00410514
void pose_rot_delta_add2(f32 t0, f32 t1, f32 period, f32 w, const u8* item, be<u32>* target, const u8* range,
                         const u8* keys) {
    const auto* r = reinterpret_cast<const KeyRange2*>(range);
    const f32 inv = 1.0f / period;
    const s32 start = s32(u32(r->start));
    const s32 len = s32(u32(r->len));
    f32 a0 = t0, a1 = t1;
    s32 k0 = s32(u32(to_s32(inv * (t0 + kEps))) - u32(start));
    s32 k1 = s32(u32(to_s32(inv * (t1 + kEps))) - u32(start));
    if (k0 < 0) {
        k0 = 0;
        a0 = period * f32(start);
    }
    if (k1 < 0) {
        k1 = 0;
        a1 = period * f32(start);
    }
    if (k0 >= len) k0 = len - 1;
    if (k1 >= len) k1 = len - 1;
    const u32 stride = keys[1];
    u8 own[256] = {};
    own[0] = u8(s8(item[2]) >> 4);
    const u8* shifts = stride == 1 ? own : key_shifts(keys);
    be<u32>* out = target + rd16(item);
    const u32 groups = keys[0];
    const u32 data = key_data(item, r, keys);
    if (k1 == k0) {
        const s32 delta = to_s32(w * (inv * (a1 - a0)) * 16384.0f);
        const u8* src = ptr<u8>(data + stride * u32(k0));
        u32 n = 0;
        for (u32 g = 0; g < groups; ++g, out += 16) {
            u32 mask = rd16(keys + 4 + g * 2);
            while (mask) {
                const u32 low = mask & (0u - mask);
                mask ^= low;
                const s32 s = s8(shifts[n]);
                const s32 v = s8(src[n]);
                const u32 m = s >= 0 ? u32(sraw(delta, u32(s))) : slw(u32(delta), u32(-s));
                out[bit_index(low)] = u32(out[bit_index(low)]) + m * u32(v);
                ++n;
            }
        }
        return;
    }
    const u8* src1 = ptr<u8>(data + u32(k1) * stride);
    const u8* src0 = ptr<u8>(data + u32(k0) * stride);
    const f32 x0 = f32(s32(k0 + start));
    const f32 x1 = f32(s32(k1 + start));
    f32 wa, wb;
    if (k1 - k0 >= 0) {
        wb = w * std::fmaf(a1, inv, -x1);
        wa = (1.0f - std::fmaf(a0, inv, -x0)) * w;
    } else {
        wa = w * -std::fmaf(a0, inv, -x0);
        wb = w * -(1.0f - std::fmaf(a1, inv, -x1));
    }
    const s32 a = to_s32(wa * 16384.0f);
    const s32 b = to_s32(wb * 16384.0f);
    u32 n = 0;
    for (u32 g = 0; g < groups; ++g, out += 16) {
        u32 mask = rd16(keys + 4 + g * 2);
        while (mask) {
            const u32 low = mask & (0u - mask);
            mask ^= low;
            const s32 s = s8(shifts[n]);
            const u32 v0 = u32(s32(s8(src0[n])));
            const u32 v1 = u32(s32(s8(src1[n])));
            u32 add;
            if (s >= 0) add = v0 * u32(sraw(a, u32(s))) + v1 * u32(sraw(b, u32(s)));
            else add = v0 * slw(u32(a), u32(-s)) + v1 * slw(u32(b), u32(-s));
            out[bit_index(low)] = u32(out[bit_index(low)]) + add;
            ++n;
        }
    }
}

// @gow2 0040f7f8
void pose_pos_delta_add2(f32 t0, f32 t1, f32 period, f32 w, const u8* item, be<u32>* target, const u8* range,
                         const u8* keys) {
    const auto* r = reinterpret_cast<const KeyRange2*>(range);
    const f32 inv = 1.0f / period;
    const s32 start = s32(u32(r->start));
    const s32 len = s32(u32(r->len));
    f32 a0 = t0, a1 = t1;
    s32 k0 = s32(u32(to_s32(inv * (t0 + kEps))) - u32(start));
    s32 k1 = s32(u32(to_s32(inv * (t1 + kEps))) - u32(start));
    if (k0 < 0) {
        k0 = 0;
        a0 = period * f32(start);
    }
    if (k1 < 0) {
        k1 = 0;
        a1 = period * f32(start);
    }
    if (k0 >= len) k0 = len - 1;
    if (k1 >= len) k1 = len - 1;
    const u32 stride = keys[1];
    auto* out = reinterpret_cast<be<f32>*>(target + rd16(item));
    f32 scale[1024] = {};
    auto shift_scale = [](s32 s) { return s >= 0 ? 1.0f / f32(s32(slw(1, u32(s)))) : f32(s32(slw(1, u32(-s)))); };
    if (stride == 1) {
        scale[0] = shift_scale(s32(s8(item[2]) >> 4));
    } else {
        const u8* shifts = key_shifts(keys);
        for (u32 j = 0; j < stride; ++j) scale[j] = shift_scale(s8(shifts[j]));
    }
    const u32 groups = keys[0];
    const u32 data = key_data(item, r, keys);
    if (k1 == k0) {
        const f32 f = w * (inv * (a1 - a0));
        const u8* src = ptr<u8>(data + ((u32(k0) * stride) << 1));
        u32 n = 0;
        for (u32 g = 0; g < groups; ++g, out += 16) {
            u32 mask = rd16(keys + 4 + g * 2);
            while (mask) {
                const u32 low = mask & (0u - mask);
                mask ^= low;
                be<f32>& o = out[bit_index(low)];
                o = std::fmaf(f * f32(rds16(src + n * 2)), scale[n], f32(o));
                ++n;
            }
        }
        return;
    }
    const u8* src1 = ptr<u8>(data + ((u32(k1) * stride) << 1));
    const u8* src0 = ptr<u8>(data + ((u32(k0) * stride) << 1));
    const f32 x0 = f32(s32(k0 + start));
    const f32 x1 = f32(s32(k1 + start));
    f32 wa, wb;
    if (k1 - k0 >= 0) {
        wb = w * std::fmaf(a1, inv, -x1);
        wa = (1.0f - std::fmaf(a0, inv, -x0)) * w;
    } else {
        const f32 nw = -w;
        wb = nw * (1.0f - std::fmaf(a1, inv, -x1));
        wa = nw * std::fmaf(a0, inv, -x0);
    }
    u32 n = 0;
    for (u32 g = 0; g < groups; ++g, out += 16) {
        u32 mask = rd16(keys + 4 + g * 2);
        while (mask) {
            const u32 low = mask & (0u - mask);
            mask ^= low;
            be<f32>& o = out[bit_index(low)];
            const f32 o1 = std::fmaf(wa * f32(rds16(src0 + n * 2)), scale[n], f32(o));
            o = std::fmaf(scale[n], wb * f32(rds16(src1 + n * 2)), o1);
            ++n;
        }
    }
}

constexpr f32 kScaleKeyUnit2 = std::bit_cast<f32>(0x3a000080u);

// @gow2 0040fd44
void pose_scale_keys_apply2(f32 t, f32 period, const u8* item, be<u32>* target, const u8* range, const u8* keys) {
    const auto* r = reinterpret_cast<const KeyRange2*>(range);
    const KeyPos p = key_pos(t, period, r);
    auto* out = reinterpret_cast<be<f32>*>(target + rd16(item));
    const u32 stride = u32(keys[1]) * 2;
    const u32 groups = keys[0];
    const u8* src = ptr<u8>(key_data(item, r, keys) + p.k * stride);
    if (p.left > 1 && p.frac - kEps > 0.0f && !(p.frac_e >= 1.0f)) {
        for (u32 g = 0; g < groups; ++g, out += 16) {
            u32 mask = rd16(keys + 4 + g * 2);
            while (mask) {
                const u32 low = mask & (0u - mask);
                mask ^= low;
                const f32 b = f32(rd16(src + stride));
                const f32 a = f32(rd16(src));
                out[bit_index(low)] = std::fmaf(p.frac, b - a, a) * kScaleKeyUnit2;
                src += 2;
            }
        }
        return;
    }
    if (!groups) return;
    src += stride * u32(to_s64(p.frac_e));
    for (u32 g = 0; g < groups; ++g, out += 16) {
        u32 mask = rd16(keys + 4 + g * 2);
        while (mask) {
            const u32 low = mask & (0u - mask);
            mask ^= low;
            out[bit_index(low)] = f32(rd16(src)) * kScaleKeyUnit2;
            src += 2;
        }
    }
}

// @gow2 004100d0
void pose_cubic_keys_apply2(f32 t, f32 period, const u8* item, be<u32>* target, const u8* range, const u8* keys) {
    const auto* r = reinterpret_cast<const KeyRange2*>(range);
    const KeyPos p = key_pos(t, period, r);
    const s32 len = s32(u32(r->len));
    be<u32>* out = target + rd16(item);
    const u32 stride = u32(keys[1]) * 4;
    const u32 groups = keys[0];
    u32 src = key_data(item, r, keys) + p.k * stride;
    if (between_keys(p)) {
        if (!groups) return;
        const s32 k = s32(p.k);
        const s32 km1 = (k - 1) & ~((k - 1) >> 31);
        const s32 kp1 = (k + 1 < len - 1) ? k + 1 : len - 1;
        const s32 kp2 = (k + 2 < len - 1) ? k + 2 : len - 1;
        const u32 off0 = u32(km1 - k) * stride;
        const u32 off2 = u32(kp1 - k) * stride;
        const u32 off3 = u32(kp2 - k) * stride;
        const f32 u = p.frac;
        const f32 v = 1.0f - u;
        const f32 vv = v * v;
        const f32 uu = u * u;
        const f32 b3 = u * uu;
        const f32 b2 = (v * 3.0f) * uu;
        const f32 b0 = vv * v;
        const f32 b1 = u * (vv * 3.0f);
        for (u32 g = 0; g < groups; ++g, out += 16) {
            u32 mask = rd16(keys + 4 + g * 2);
            if (!mask) continue;
            u32 n = 0;
            while (mask) {
                const u32 low = mask & (0u - mask);
                mask ^= low;
                const f32 p0 = rdf(ptr<u8>(src + off0 + n));
                const f32 p1 = rdf(ptr<u8>(src + n));
                const f32 p2 = rdf(ptr<u8>(src + off2 + n));
                const f32 p3 = rdf(ptr<u8>(src + off3 + n));
                const f32 c1 = std::fmaf(p2 - p0, 0.2f, p1);
                const f32 c2 = std::fmaf(p3 - p1, -0.2f, p2);
                f32 x = b1 * c1;
                x = std::fmaf(b0, p1, x);
                x = std::fmaf(c2, b2, x);
                reinterpret_cast<be<f32>*>(out)[bit_index(low)] = std::fmaf(p2, b3, x);
                n += 4;
            }
            src += n;
        }
        return;
    }
    if (!groups) return;
    src += stride * u32(to_s64(p.frac_e));
    for (u32 g = 0; g < groups; ++g, out += 16) {
        u32 mask = rd16(keys + 4 + g * 2);
        while (mask) {
            const u32 low = mask & (0u - mask);
            mask ^= low;
            out[bit_index(low)] = u32(*ptr<be<u32>>(src));
            src += 4;
        }
    }
}

void float_keys_apply2(f32 t, f32 period, const u8* item, be<u32>* target, const u8* range, const u8* keys);

namespace {

using KeysApply2 = void (*)(f32 t, f32 period, const u8* item, be<u32>* target, const u8* range, const u8* keys);
using DeltaApply2 = void (*)(f32 t0, f32 t1, f32 period, f32 w, const u8* item, be<u32>* target, const u8* range,
                             const u8* keys);

struct PoseList2 {
    u32 entry;
    u32 target;
    u32 mask;
    KeysApply2 apply;
    DeltaApply2 delta;
    f32 weight;
    bool step_if_less;
};

const u8* item_sub(const u8* item) {
    return item + (u32(item[3]) << 16) + range_data(reinterpret_cast<const KeyRange2*>(item + 4));
}

bool step_hits(const KeyRange2* r, f32 prev, f32 cur, f32 period, bool forward, bool delta) {
    if (forward) {
        if (prev + kEps >= frames(period, range_end(r))) return false;
        if (delta) return !(cur - kEps <= frames(period, s32(u32(r->start))));
        return cur + kEps >= frames(period, s32(u32(r->start)));
    }
    if (prev - kEps <= frames(period, s32(u32(r->start)))) return false;
    return cur - kEps <= frames(period, range_end(r));
}

const u8* item_step(const PoseList2& L, const u8* item, f32 prev, f32 cur, f32 period, be<u32>* target) {
    const auto* r = reinterpret_cast<const KeyRange2*>(item + 4);
    if (u16(r->len) != 0) {
        const u8* keys = (item[2] & 2) ? item_sub(item) : g_006b9acc;
        if (u16(r->len) == 0xffff && u16(r->start) == 0xffff) return keys;
        if (L.delta && (item[2] & 1)) L.delta(prev, cur, period, L.weight, item, target, item + 4, keys);
        else L.apply(cur, period, item, target, item + 4, keys);
        return keys;
    }
    const u8* sub = item_sub(item);
    const u8* keys = (item[2] & 2) ? sub + 2 + u32(sub[1]) * 8 : g_006b9acc;
    u32 j = 0;
    if (L.delta) {
        const u32 nd = sub[0];
        for (; j != nd; ++j) {
            const u8* rr = sub + 2 + j * 8;
            const bool forward = j == 0 ? !(cur <= prev) : prev < cur;
            if (step_hits(reinterpret_cast<const KeyRange2*>(rr), prev, cur, period, forward, true))
                L.delta(prev, cur, period, L.weight, item, target, rr, keys);
        }
    }
    const u32 n = sub[1];
    for (const u32 first = j; j < n; ++j) {
        const u8* rr = sub + 2 + j * 8;
        const bool forward = j == first ? !(cur <= prev) : prev < cur;
        if (step_hits(reinterpret_cast<const KeyRange2*>(rr), prev, cur, period, forward, false))
            L.apply(cur, period, item, target, rr, keys);
    }
    return keys;
}

void key_items_advance2(const u8* items, u32 first, u32 count, f32 t0, f32 t1, f32 period, be<u32>* target,
                        be<u16>* masks, const PoseList2& L) {
    for (u32 n = first; n < count; ++n) {
        const u8* item = items + n * 12;
        const auto* r = reinterpret_cast<const KeyRange2*>(item + 4);
        if (!(t1 <= t0)) {
            if (!(t0 + kEps < frames(period, range_end(r)))) continue;
            if (t1 + kEps < frames(period, s32(u32(r->start)))) continue;
        } else {
            if (t0 - kEps <= frames(period, s32(u32(r->start)))) continue;
            if (frames(period, range_end(r)) < t1 - kEps) continue;
        }
        f32 prev = t0;
        if (period < std::fabs(t1 - t0)) {
            const f32 step = L.step_if_less ? (t0 < t1 ? period : -period) : (t1 <= t0 ? -period : period);
            f32 cur = t0;
            while (period < std::fabs(t1 - cur)) {
                cur = cur + step;
                item_step(L, item, prev, cur, period, target);
                prev = cur;
            }
        }
        const u8* keys = item_step(L, item, prev, t1, period, target);
        const u32 word0 = rd16(item);
        const u32 at = word0 >> 4;
        if (item[2] & 2) {
            for (u32 g = 0; g < keys[0]; ++g) masks[at + g] |= rd16(keys + 4 + g * 2);
        } else {
            masks[at] |= u16(1u << (word0 & 0xf));
        }
    }
}

be<u32>& word(u8* p) { return *reinterpret_cast<be<u32>*>(p); }

void pose_list_advance2(u8* e, const u8* clip, f32 t0, f32 t1, f32 period, const PoseList2& L) {
    be<u32>* target = *reinterpret_cast<bep<be<u32>>*>(e + L.target);
    key_items_advance2(clip + rd32(clip + L.entry + 8), 0, rd16(clip + L.entry + 2), t0, t1, period, target,
                       reinterpret_cast<be<u16>*>(e + L.mask), L);
}

const PoseList2 k_rot2 = {0x60, 0x5c, 0x70, pose_rot_keys_apply2, pose_rot_delta_add2, 1.0f, false};
const PoseList2 k_scale2 = {0x80, 0x64, 0x170, pose_scale_keys_apply2, nullptr, 0.0f, false};
const PoseList2 k_pos2 = {0x70, 0x60, 0xf0, float_keys_apply2, pose_pos_delta_add2, 0.00390625f, false};
const PoseList2 k_cubic2 = {0x90, 0x60, 0xf0, pose_cubic_keys_apply2, nullptr, 0.0f, true};
const PoseList2 k_morph2 = {0, 0, 0, pose_rot_keys_apply2, pose_rot_delta_add2, 1.0f, false};

}

// @gow2 002218e4
void pose_eval_advance2(u8* e, f32 t0, f32 t1) {
    if (rd32(e + 0x1f4) != 0) {
        const f32 w = rdf(e + 0x1c) * rdf(e + 0x20) * rdf(e + 0x28);
        if (w == 1.0f) {
            word(*reinterpret_cast<bep<u8>*>(e + 0x50) + 0x218) = 1;
            word(e + 0x1f4) = 0;
        }
    }
    const u8* clip = *reinterpret_cast<bep<u8>*>(e + 0x3c);
    const u32 format = (rd32(clip) >> 12) & 0xf;
    const f32 length = rdf(clip + 0x14);
    const f32 period = rdf(clip + 0x6c);
    if (!(length >= t0) && length < t1) t0 = length;
    auto channel = [e]() -> u8* { return *reinterpret_cast<bep<u8>*>(e + 0x50); };

    if (rd16(clip + 0x62)) {
        pose_list_advance2(e, clip, t0, t1, period, k_rot2);
        word(channel() + 0x5c) |= format & 5;
    }
    if (rd16(clip + 0x82)) {
        pose_list_advance2(e, clip, t0, t1, period, k_scale2);
        word(channel() + 0x5c) |= format & 5;
    }
    if (rd16(clip + 0x72)) {
        pose_list_advance2(e, clip, t0, t1, period, k_pos2);
        word(channel() + 0x5c) |= 2;
    }
    if (rd32(channel() + 0x24) > 3 && rd16(clip + 0x92)) {
        pose_list_advance2(e, clip, t0, t1, period, k_cubic2);
        word(channel() + 0x5c) |= 2;
    }
}

// @gow2 0022a150
void morph_eval_advance2(u8* e, f32 t0, f32 t1) {
    const u8* clip = *reinterpret_cast<bep<u8>*>(e + 0x3c);
    be<u16>* masks = *reinterpret_cast<bep<be<u16>>*>(e + 0x74);
    const f32 period = rdf(clip + 0x6c);
    for (u32 i = 0; i < rd32(e + 0x68); ++i) {
        const u8* entry = clip + 0x60 + (rd32(e + 0x64) + i) * 16;
        be<u32>* target = ptr<be<u32>>(rd32(ptr<u8>(rd32(e + 0x5c)) + i * 4));
        key_items_advance2(clip + rd32(entry + 8), rd32(e + 0x6c), rd16(entry + 2), t0, t1, period, target,
                           masks + i * 0x3e, k_morph2);
    }
}

}
