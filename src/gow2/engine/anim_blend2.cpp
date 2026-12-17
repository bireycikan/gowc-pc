#include <cmath>

#include "gow2/engine/pc_frames2.h"   // PC: per-frame shares at an unlocked frame rate
#include "gow1/engine/object.h"

namespace gowc::engine {

f32 class3_eval_dt2(u8* e);                  // 0x2267d0
f32 obj_time_rate2(ObjHdr* o, s32 group);   // 0x24be88

namespace {

template <typename T>
T& fld(u8* base, u32 off) { return *reinterpret_cast<T*>(base + off); }

u8* node(u32 link) { return link ? ptr<u8>(link - 4) : nullptr; }
u8* first_eval(u8* track) { return node(fld<be<u32>>(track, 0xc)); }
u8* next_eval(u8* e) { return node(fld<be<u32>>(e, 4)); }
f32 getf(u8* o, u32 off) { return fld<be<f32>>(o, off); }
void setf(u8* o, u32 off, f32 v) { fld<be<f32>>(o, off) = v; }
u8* clip_of(u8* e) { return ptr<u8>(u32(fld<be<u32>>(e, 0x3c))); }
f32 clip_len(u8* e) { u8* c = clip_of(e); return c ? getf(c, 0x14) : 0.0f; }
f32 clip_dist(u8* e) { u8* c = clip_of(e); return c ? getf(c, 0x10) : 0.0f; }
s32 clip_slot(u8* e, s32 i) { u8* c = clip_of(e); return c ? s32(s16(u16(fld<be<u16>>(c, 0x18)))) : i; }
f32 anim_step(u8* ch) {
    u8* a = ptr<u8>(u32(fld<be<u32>>(ch, 0x14)));
    const f32 rate = getf(a, 0x2c);
    return rate * obj_time_rate2(reinterpret_cast<ObjHdr*>(a), s16(u16(fld<be<u16>>(a, 0x2a))));
}

void wrap_phase(u8* ch, f32 p) {
    if (p > 1.0f) setf(ch, 0x50, p - f32(s32(p)));
}

f32 clamp01(f32 w) {
    if (!(w > 0.0f)) return 0.0f;
    return w < 1.0f ? w : 1.0f;
}

void eval_time(u8* e, f32 t) {
    const f32 end = clip_len(e) + class3_eval_dt2(e);
    setf(e, 0xc, t < end ? t : end);
}

struct Slot {
    u8* e;
    f32 len;
    f32 speed;
};

}

// @gow2 0021403c
void anim_track_blend_xy2(u8* ch, u8* track, f32 x, f32 y) {
    (void)ch;
    const f32 pos = std::fmaf(x, 0.5f, 0.5f);
    const s32 n = fld<be<s32>>(track, 0x18);
    u8* list[64] = {};
    u8* e = first_eval(track);
    for (s32 i = 0; i < n; ++i) {
        list[clip_slot(e, i) & 63] = e;
        setf(e, 0x1c, 0.0f);
        eval_time(e, pos * clip_len(e));
        e = next_eval(e);
    }
    if (n <= 0) return;
    const f32 fpos = ((y + 1.0f) * 0.5f) * f32(u32(n - 1));
    const s32 idx = s32(s64(fpos));
    const f32 frac = fpos - f32(idx);
    if (list[idx & 63]) setf(list[idx & 63], 0x1c, 1.0f - frac);
    if (n - 1 > idx && list[(idx + 1) & 63]) setf(list[(idx + 1) & 63], 0x1c, 1.0f - (1.0f - frac));
}

// @gow2 00213e20
void anim_track_blend_aim2(u8* ch, u8* track, f32 x, f32 y) {
    (void)ch;
    const s32 n = fld<be<s32>>(track, 0x18);
    u8* list[64] = {};
    u8* e = first_eval(track);
    for (s32 i = 0; i < n && i < 64; ++i) {
        list[i] = e;
        setf(e, 0x1c, 0.0f);
        eval_time(e, std::fmaf(x, 0.5f, 0.5f) * clip_len(e));
        e = next_eval(e);
    }
    auto put = [&](s32 i, f32 v) { if (list[i]) setf(list[i], 0x1c, v); };
    if (y <= 0.0f) {
        put(2, -y);
        put(3, y + 1.0f);
    } else if (y < 0.5f) {
        put(2, y + y);
        put(1, std::fmaf(y, -2.0f, 1.0f));
    } else {
        const f32 d = y - 0.5f;
        put(2, std::fmaf(d, -2.0f, 1.0f));
        put(0, d + d);
    }
}

// @gow2 00214510
s32 anim_track_blend_line2(u8* ch, u8* track, f32 a, f32 f, f32 g, s32 advanced) {
    u8* e = first_eval(track);
    const s32 n = fld<be<s32>>(track, 0x18);
    bool timed = true;
    if (!advanced) {
        const f32 step = anim_step(ch);
        const f32 len = clip_len(e);
        const f32 dist = clip_dist(e);
        if (dist == 0.0f) {
            timed = false;
        } else {
            const f32 speed = (dist * g) / len;
            const f32 p = (step * (f / speed)) / len + getf(ch, 0x50);
            setf(ch, 0x50, p);
            wrap_phase(ch, p);
            advanced = 1;
        }
    }
    const f32 spacing = 2.0f / f32(s32(n - 1));
    f32 pos = -1.0f;
    for (s32 i = 0; i < n; ++i) {
        setf(e, 0x1c, clamp01(1.0f - std::fabs(a - pos) / spacing));
        if (timed) {
            eval_time(e, clip_len(e) * getf(ch, 0x50));
            setf(e, 0x10, 0.0f);
        }
        e = next_eval(e);
        pos = pos + spacing;
    }
    return advanced;
}

// @gow2 002141e4
s32 anim_track_blend_4way2(u8* ch, u8* track, f32 a, f32 b, f32 f, f32 g, s32 advanced, s32 on) {
    if (!on) return advanced;
    const f32 wa = std::fabs(a), wb = std::fabs(b);
    if (!(wa + wb > 0.99f)) return advanced;
    u8* first = first_eval(track);
    const s32 n = fld<be<s32>>(track, 0x18);
    f32 m = -a;
    if (!(m > -1.0f)) m = -1.0f;
    const s32 ia = m < a ? 2 : 0;
    s32 ib = 1;
    m = -b;
    if (!(m > -1.0f)) {
        m = -1.0f;
        ib = 0;
    }
    if (!(m >= b)) ib = 3;
    if (!advanced) {
        f32 len_sum = 0.0f, dist_sum = 0.0f;
        u8* e = first;
        for (s32 i = 0; i < n; ++i) {
            if (i == ia) {
                len_sum = std::fmaf(clip_len(e), wa, len_sum);
                dist_sum = std::fmaf(wa, g * clip_dist(e), dist_sum);
            }
            if (i == ib) {
                len_sum = std::fmaf(clip_len(e), wb, len_sum);
                dist_sum = std::fmaf(wb, g * clip_dist(e), dist_sum);
            }
            e = next_eval(e);
        }
        const f32 speed = dist_sum / len_sum;
        const f32 p = ((anim_step(ch) * (f / speed)) / len_sum) + getf(ch, 0x50);
        setf(ch, 0x50, p);
        wrap_phase(ch, p);
        advanced = 1;
    }
    u8* e = first;
    for (s32 i = 0; i < n; ++i) {
        setf(e, 0x1c, i == ia ? wa : i == ib ? wb : 0.0f);
        eval_time(e, clip_len(e) * getf(ch, 0x50));
        setf(e, 0x10, 0.0f);
        e = next_eval(e);
    }
    return advanced;
}

// @gow2 0021306c
s32 anim_track_blend_speed2(u8* ch, u8* track, f32 a, f32 c, f32 f, f32 g, s32 advanced, be<s32>* picked) {
    const f32 step = anim_step(ch);
    u8* e = first_eval(track);
    const s32 n = fld<be<s32>>(track, 0x18);
    Slot list[32];
    s32 fixed = 0, cur = 0;
    bool four = false;
    if (n > 3) {
        four = n == 4;
        fixed = four ? 2 : 3;
        for (s32 i = 0; i < fixed; ++i) {
            list[i] = {e, clip_len(e), 0.0f};
            setf(e, 0x1c, 0.0f);
            setf(e, 0x10, 0.0f);
            e = next_eval(e);
        }
        cur = fixed;
    }
    for (s32 i = fixed; i < n && i < 32; ++i) {
        const f32 len = clip_len(e);
        const f32 sp = (g * clip_dist(e)) / len;
        list[i] = {e, len, sp};
        if (getf(ch, 0x54) > sp) cur = i;
        setf(e, 0x1c, 0.0f);
        setf(e, 0x10, 0.0f);
        e = next_eval(e);
    }
    auto ev = [&](s32 i) { return list[i].e; };
    auto advance = [&](f32 speed, f32 len) { setf(ch, 0x50, getf(ch, 0x50) + (step * (f / speed)) / len); };
    auto split_fixed = [&](s32 x, f32 w) {
        if (four) {
            const f32 s = clamp01(w * std::fabs(a));
            setf(ev(a < 0.0f ? 1 : 0), 0x1c, s);
            setf(ev(x), 0x1c, w - s);
        } else if (!(c == 0.0f)) {
            const f32 s = w * c;
            setf(ev(0), 0x1c, s);
            setf(ev(x), 0x1c, w - s);
        } else {
            const f32 s = clamp01(w * std::fabs(a));
            setf(ev(a < 0.0f ? 2 : 1), 0x1c, s);
            setf(ev(x), 0x1c, w - s);
        }
    };
    if (n > 0) {
        const f32 speed = list[cur].speed;
        const f32 want = getf(ch, 0x54);
        if (want < speed || (!fixed && cur == n - 1)) {
            setf(ev(cur), 0x1c, 1.0f);
            if (!advanced) advance(speed, list[cur].len);
        } else if (cur == n - 1) {
            if (!advanced) advance(speed, list[cur].len);
            split_fixed(cur, 1.0f);
        } else {
            const Slot& nx = list[cur + 1];
            const f32 t = (want - speed) / (nx.speed - speed);
            const f32 u = 1.0f - t;
            if (!advanced) {
                const f32 sp = std::fmaf(speed, u, nx.speed * t);
                const f32 len = std::fmaf(u, list[cur].len, t * nx.len);
                advance(sp, len);
            }
            setf(ev(cur), 0x1c, clamp01(u));
            if (fixed && cur == n - 2) split_fixed(cur + 1, clamp01(t));
            else setf(ev(cur + 1), 0x1c, clamp01(t));
        }
    }
    if (!advanced) {
        advanced = 1;
        wrap_phase(ch, getf(ch, 0x50));
    }
    for (s32 i = 0; i < n && i < 32; ++i) eval_time(list[i].e, list[i].len * getf(ch, 0x50));
    *picked = cur;
    return advanced;
}

// @gow2 002136ac
void anim_track_blend_8way2(u8* ch, u8* track, f32 a, f32 b, f32 f, f32 g) {
    if (!(std::fmaf(a, a, b * b) > 0.99f)) return;
    const s32 n = fld<be<s32>>(track, 0x18);
    u8* list[8] = {};
    f32 old[8] = {};
    u8* e = first_eval(track);
    for (s32 i = 0; i < n; ++i) {
        const s32 k = clip_slot(e, i) & 7;
        list[k] = e;
        old[k] = getf(e, 0x1c);
        e = next_eval(e);
    }
    u8* e0 = list[0];
    if (!e0) return;
    const f32 len0 = clip_len(e0);
    const f32 sp0 = (g * clip_dist(e0)) / len0;
    f32 speed, t, u, len1;
    if (n == 4) {
        speed = sp0;
        len1 = 0.0f;
        t = 0.0f;
        u = 1.0f;
    } else {
        u8* e4 = list[4];
        len1 = e4 ? clip_len(e4) : 0.0f;
        const f32 sp1 = e4 ? (g * clip_dist(e4)) / clip_len(e4) : 0.0f;
        f32 s = sp0 < f ? f : sp0;
        speed = s < sp1 ? s : sp1;
        t = (speed - sp0) / (sp1 - sp0);
        u = 1.0f - t;
    }
    f32 want[8] = {};
    if (a >= 0.0f) {
        want[5] = t * a;
        want[1] = u * a;
    } else {
        want[7] = t * -a;
        want[3] = u * -a;
    }
    if (b >= 0.0f) {
        want[6] = t * b;
        want[2] = u * b;
    } else {
        want[4] = t * -b;
        want[0] = u * -b;
    }
    const f32 step = anim_step(ch);
    f32 sum = 0.0f;
    const f32 most = step * 4.0f;
    for (s32 i = 0; i < n && i < 8; ++i) {
        f32 d = want[i] - old[i];
        if (!(d > -most)) d = -most;
        if (!(d < most)) d = most;
        want[i] = d + old[i];
        sum = sum + want[i];
    }
    f32 rate = 1.0f;
    if (!(speed <= 0.001f)) rate = f / (speed * std::fmaf(u, len0, len1 * t));
    f32 phase = std::fmaf(rate, step, getf(e0, 0xc) / len0);
    if (phase >= 1.0f) phase = phase - 1.0f;
    if (!(sum >= 0.01f)) return;
    for (s32 i = 0; i < n && i < 8; ++i) {
        u8* x = list[i];
        if (!x) continue;
        setf(x, 0x1c, want[i]);
        setf(x, 0x10, 0.0f);
        eval_time(x, phase * clip_len(x));
    }
}

// @gow2 00213ac4
void anim_track_blend_10way2(u8* ch, u8* track, f32 a, f32 b, f32 f, f32 g) {
    const s32 n = fld<be<s32>>(track, 0x18);
    u8* list[10] = {};
    u8* e = first_eval(track);
    for (s32 i = 0; i < n; ++i) {
        const s32 k = clip_slot(e, i);
        if (k >= 0 && k < 10) list[k] = e;
        e = next_eval(e);
    }
    u8* e0 = list[0];
    if (!e0) return;
    const f32 step = anim_step(ch);
    const f32 len0 = clip_len(e0);
    const f32 dist0 = clip_dist(e0);
    f32 phase = std::fmaf((f * len0) / ((dist0 * 16.0f) * g), step, getf(e0, 0xc)) / len0;
    f32 mag = std::sqrt(std::fmaf(a, a, b * b));
    if (mag > 1.0f) {
        b = b / mag;
        a = a / mag;
        mag = 1.0f;
    }
    f32 u = 1.0f, t = 0.0f;
    if (n != 5) {
        const f32 sp0 = g * dist0;
        const f32 sp1 = list[5] ? g * clip_dist(list[5]) : 0.0f;
        f32 s = f;
        if (f <= sp0) s = sp0;
        if (!(s < sp1)) s = sp1;
        t = (s - sp0) / (sp1 - sp0);
        u = 1.0f - t;
    }
    f32 w[10] = {};
    w[5] = 1.0f - mag * t;
    w[0] = 1.0f - mag * u;
    if (a >= 0.0f) {
        w[7] = a * t;
        w[2] = a * u;
    } else {
        w[9] = -a * t;
        w[4] = -a * u;
    }
    if (b >= 0.0f) {
        w[6] = b * t;
        w[1] = b * u;
    } else {
        w[8] = -b * t;
        w[3] = -b * u;
    }
    while (phase >= 1.0f) phase = phase - 1.0f;
    for (s32 i = 0; i < n && i < 10; ++i) {
        u8* x = list[i];
        if (!x) continue;
        setf(x, 0x1c, w[i]);
        setf(x, 0x10, 0.0f);
        eval_time(x, clip_len(x) * phase);
    }
}

// @gow2 002147a8
s32 anim_channel_blend2(u8* ch, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, u32 flags) {
    be<s32> result = -1;
    const bool speeds = (flags & 0x400e00u) != 0;
    if (speeds) {
        const f32 s = getf(ch, 0x54);
        setf(ch, 0x54, std::fmaf(f - s, pc_ease2(0.075f), s));
    }
    s32 any = 0;
    u8* end = ch + 0x14;
    for (u8* t = node(fld<be<u32>>(ch, 0x18)); t != end; t = node(fld<be<u32>>(t, 4))) {
        const u32 tf = fld<be<u32>>(t, 0x14);
        if (!(tf & 0x20)) continue;
        const u32 k = tf & 0x1ec0e90u;
        if (!(flags & k) || (tf & 0x90)) continue;
        switch (k) {
        case 0x800:
        case 0x400000: any = anim_track_blend_line2(ch, t, a, f, g, any); break;
        case 0x200: any = anim_track_blend_speed2(ch, t, a, c, f, g, any, &result); break;
        case 0x400: {
            u8* e0 = first_eval(t);
            const f32 w = e0 ? getf(e0, 0x24) : 0.0f;
            any = anim_track_blend_4way2(ch, t, a, b, f, g, any, w >= 0.0f ? 1 : 0);
            break;
        }
        case 0x40000:
        case 0x80000:
            if (tf & 8) anim_track_blend_xy2(ch, t, d, e);
            else anim_track_blend_xy2(ch, t, a, b);
            break;
        case 0x200000: anim_track_blend_aim2(ch, t, a, b); break;
        case 0x800000: anim_track_blend_8way2(ch, t, a, b, f, g); break;
        case 0x1000000: anim_track_blend_10way2(ch, t, a, b, f, g); break;
        default: break;
        }
    }
    if (speeds && !any) setf(ch, 0x50, 0.0f);
    return result;
}

// @gow2 0020e824
s32 anim_player_blend2(u8* player, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, u32 flags) {
    s32 result = -1;
    u8* head = player + 0x20;
    for (u32 link = fld<be<u32>>(head, 0); ptr<u8>(link) != head; link = fld<be<u32>>(ptr<u8>(link), 0)) {
        u8* ch = node(link);
        if (!vcall<s32>(ch, 9)) continue;
        const s32 r = anim_channel_blend2(ch, a, b, c, d, e, f, g, flags);
        if (r != -1) result = r;
    }
    return result;
}

}
