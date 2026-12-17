#include "gowc/types.h"
#include "gow1/core/trig.h"
#include "gow1/engine/object.h"
#include "gow1/engine/util_rng.h"

namespace gowc::game {
u8* screen_obj2();               // 0x11f528
void held_target_set2(u32 t);    // 0x11fb3c

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }

void speeds_from(u8* a, u8* r) {
    u8* s = a + 0x568;
    f(s, 0x48) = f32(f(r, 0xc));
    w(s, 0x50) = 0u;
    f(s, 0x4c) = f32(f(r, 8));
    const f32 v = f32(f(r, 0)) * 16.0f;
    f(s, 0x44) = v;
    f(s, 0x40) = v;
    f(s, 0x3c) = f32(f(r, 4)) * 16.0f;
}
}

// @gow2 000816ac
void ai_speeds_plain_b178(u8* a) {
    at<be<u16>>(a, 0x5ee) = 0;
    speeds_from(a, p8(u32(w(a, 0x590))));
}

// @gow2 000820b8
void ai_circle_start_b178(u8* a) {
    u8* d = p8(u32(w(a, 0x5e0)) + 0x14);
    const u32 rel = w(d, 0);
    const u32 rec = rel != 0 ? rel + addr_of(d) : 0u;
    at<be<u16>>(a, 0x5ee) = 4;
    const f32 r = engine::rng_next(&engine::g_rng);
    f(a, 0x308) = (r + r) * 3.14159274f;
    const f32 c = math::sin_cos(f(a, 0x308), 1);
    const f32 s1 = math::sin_cos(f(a, 0x308), 0);
    const f32 s2 = math::sin_cos(f(a, 0x308), 0);
    f(a, 0x2f8) = c;
    w(a, 0x304) = 0u;
    f(a, 0x2fc) = s1;
    f(a, 0x300) = s2;
    u8* so = screen_obj2();
    f(a, 0x2e8) = f32(f(so, 0xb8));
    f(a, 0x2f4) = f32(f(so, 0xc4));
    f(a, 0x2ec) = f32(f(so, 0xbc));
    f(a, 0x2f0) = f32(f(so, 0xc0));
    speeds_from(a, p8(rec));
}

// @gow2 00081b40
void ai_hold_start_b178(u8* a) {
    u8* d = p8(u32(w(a, 0x58c)));
    at<be<u16>>(a, 0x5ee) = 2;
    (void)screen_obj2();
    held_target_set2(addr_of(a));
    speeds_from(a, d + 0x1c);
}

}
