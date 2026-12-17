#include <cmath>

#include "gow1/engine/object.h"
#include "gow2/render/effects.h"

extern "C" {
extern gowc::u8 g_0054ed0c[0x20];
extern gowc::u8 g_0058da44[0x3c];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::f32> g_0056baec;
extern gowc::be<gowc::u32> g_007f43a4;
extern gowc::u8 g_005775b8[0x3b4];
}
namespace gowc::engine {
void* find_hashed(u32 hash);                          // 0x2b26c4
void c26_obj_play2(void* emitter, u32 sound);         // 0x2a3f68
void c26_obj_stop_sound2(void* emitter, u32 sound);   // 0x2a35b0
s32 c26_obj_has_sound2(void* emitter, u32 sound);     // 0x2a350c
}

namespace gowc::game {

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* K() { return g_0054ed0c; }
u8* S() { return g_0058da44; }
u8* gbl() { return p8(u32(g_00576790)); }
u8* tweak() { return gbl() + 0x374; }
u8* hero() { return p8(u32(w(p8(u32(g_00577968)), 4))); }

void effect_key(u32 off, f32 v) {
    const u32 fx = w(S(), off);
    render::render_effect_key_add(ptr<render::RenderEffect>(u32(w(p8(fx), 8))), 5, fx, v);
}

f32 unit(f32 x, f32& rest) {
    if (x <= 0.0f) x = 0.0f;
    else if (!(x < 1.0f)) {
        rest = 0.0f;
        return 1.0f;
    }
    rest = 1.0f - x;
    return x;
}

f32 bar_cap() {
    const u32 at8 = addr_of(gbl()) + 8;
    const u32 off = *ptr<be<u32>>(at8);
    const u32 tab = off ? u32(s32(off) >> 12) + at8 : 0u;
    return f32(s16(*ptr<be<u16>>(tab + u32(g_005775b8[0x88]) * 2)));
}
}

// @gow2 00112968
void fates_mode_set2(s32 on, s32 drain, s32 follow, s32 restart) {
    u8* p = hero();
    u8* t = tweak();
    u8* s = S();
    if (on == 0) {
        f(K(), 0) = 1.0f;
        const f32 d = f(t, 0x18);
        const f32 rate = d == 0.0f ? 1.0f : 1.0f / d;
        f(s, 0x18) = rate;
        f(s, 0x1c) = -(f32(g_0056baec) / rate);
        if (u32(w(p, 0x16c)) & 0x400000u) {
            void* emitter = p8(u32(w(p, 0x1a0)));
            if (void* h = engine::find_hashed(w(t, 0x20))) {
                if (engine::c26_obj_has_sound2(emitter, addr_of(h))) engine::c26_obj_stop_sound2(emitter, addr_of(h));
            }
            if (void* h = engine::find_hashed(w(t, 0x24))) {
                if (!engine::c26_obj_has_sound2(emitter, addr_of(h))) engine::c26_obj_play2(emitter, addr_of(h));
            }
        }
        w(s, 0) = u32(w(s, 0)) & ~1u;
        return;
    }
    w(s, 0) = drain ? (u32(w(s, 0)) | 2u) : (u32(w(s, 0)) & ~2u);
    w(s, 0) = follow ? (u32(w(s, 0)) | 4u) : (u32(w(s, 0)) & ~4u);
    f(K(), 0) = 0.0f;
    const f32 d = f(t, 0x14);
    f(s, 0x18) = d == 0.0f ? -1.0f : -1.0f / d;
    f(s, 4) = f(K(), 8);
    w(s, 0x1c) = 0u;
    if (restart) {
        w(s, 0x20) = 0u;
    } else {
        const f32 a = f(K(), 0xc), b = f(K(), 0x10);
        f(s, 0x20) = a <= b ? b : a;
    }
    f(p8(u32(g_007f43a4)), 0xc4) = f32(f(K(), 0x14)) * 65536.0f;
    if (!(u32(w(p, 0x16c)) & 0x400000u)) {
        void* emitter = p8(u32(w(p, 0x1a0)));
        if (void* h = engine::find_hashed(w(t, 0x20))) engine::c26_obj_play2(emitter, addr_of(h));
        if (void* h = engine::find_hashed(w(t, 0x1c))) engine::c26_obj_play2(emitter, addr_of(h));
    }
    w(s, 0) = u32(w(s, 0)) | 1u;
}

// @gow2 001136d8
void fates_bar_frame2() {
    const f32 dt = g_0056baec;
    u8* k = K();
    u8* s = S();
    u8* t = tweak();
    if (f32(f(k, 4)) != f32(f(k, 0))) {
        f32 v = std::fmaf(dt, f(s, 0x18), f(k, 4));
        if (v <= 0.0f) v = 0.0f;
        else if (!(v < 1.0f)) v = 1.0f;
        f(k, 4) = v;
    }
    u8* p = hero();
    if (f32(f(k, 4)) == 1.0f) w(p, 0x16c) = u32(w(p, 0x16c)) & ~0x400000u;
    else w(p, 0x16c) = u32(w(p, 0x16c)) | 0x400000u;

    const u32 bits = w(s, 0);
    if (!(bits & 1)) {
        const f32 cap = bar_cap();
        f32 v = std::fmaf(f(t, 0x10), dt, f(g_005775b8, 0x64));
        if (v <= 0.0f) v = 0.0f;
        f(g_005775b8, 0x64) = v < cap ? v : cap;
    } else if (bits & 2) {
        const f32 cap = bar_cap();
        f32 v = f32(f(g_005775b8, 0x64)) - dt * f32(f(t, 0xc));
        if (v <= 0.0f) v = 0.0f;
        if (!(v < cap)) v = cap;
        f(g_005775b8, 0x64) = v;
        if (v <= 0.0f) fates_mode_set2(0, 1, 0, 1);
    }

    const f32 step = f(s, 0x1c);
    f32 alpha;
    if (step < 0.0f) {
        alpha = step + f32(f(s, 4));
        f(s, 4) = alpha;
        if (alpha < 0.0f) {
            f(s, 4) = 0.0f;
            return;
        }
    } else {
        alpha = f(s, 4);
        if (step > 0.0f) {
            alpha = step + alpha;
            f(s, 4) = alpha;
        }
        if (alpha > 1.0f) {
            alpha = 1.0f;
            f(s, 0x1c) = 0.0f;
            f(s, 4) = 1.0f;
        }
    }
    if (!(alpha > 0.0f)) return;

    const f32 time = dt + f32(f(s, 0x20));
    f(s, 0x20) = time;
    f32 rest;
    if (const f32 a = f(k, 0x18); time < a) {
        const f32 u = unit(time / a, rest);
        effect_key(0x28, u * alpha);
        effect_key(0x24, rest * f32(f(s, 4)));
    } else {
        const f32 u = unit((time - a) / (f32(f(k, 0x10)) - a), rest);
        effect_key(0x2c, u * alpha);
        effect_key(0x28, rest * f32(f(s, 4)));
    }
    const f32 tm = f(s, 0x20);
    if (const f32 b = f(k, 0x1c); tm < b) {
        const f32 u = unit(tm / b, rest);
        effect_key(0x34, u * f32(f(s, 4)));
        effect_key(0x30, rest * f32(f(s, 4)));
    } else {
        const f32 u = unit((tm - b) / (f32(f(k, 0xc)) - b), rest);
        effect_key(0x38, u * f32(f(s, 4)));
        effect_key(0x34, rest * f32(f(s, 4)));
    }
}

}
