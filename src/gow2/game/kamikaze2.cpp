#include <cmath>

#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
}

namespace gowc::engine {
f32 obj_time_rate2(ObjHdr* o, s32 group);   // 0x24be88
}

namespace gowc::game {
u8* screen_obj2();                    // 0x11f528
void actor_hit_volume_mark2(u8* a);   // 0x636bc

namespace {
be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
f32 f(const void* base, u32 off) { return *reinterpret_cast<const be<f32>*>(static_cast<const u8*>(base) + off); }
void setf(void* base, u32 off, f32 v) { *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off) = v; }
u8* p8(u32 a) { return ptr<u8>(a); }
}

// @gow2 00123054
void scr_kamikaze2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    const u32 h = w(o, 0x64);
    u8* t = p8(w(o, 0x6c));
    if (h & 0xe0000000u) return;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    if (u32(w(e, 0)) != h) return;
    u8* c = p8(w(e, 8));
    if (!c) return;
    u8* s = screen_obj2();
    if (!s) return;
    u8* si = p8(w(s, 4));
    const f32 K = 16.0f;
    const f32 sp = f(s, 0x4e8);
    const f32 sx = f(si, 0x80), sy = f(si, 0x84), sz = f(si, 0x88);
    const f32 cx = f(c, 0x80), cy = f(c, 0x84), cz = f(c, 0x88);
    const f32 ex = sx - cx, ey = sy - cy, ez = sz - cz;
    const f32 rate = std::fmaf(f(t, 0x18), K, sp);
    const f32 fx0 = f(si, 0x70), fy0 = f(si, 0x74), fz0 = f(si, 0x78);
    const f32 dist = std::sqrt(std::fmaf(ez, ez, std::fmaf(ex, ex, ey * ey)));
    const f32 lead = sp * (dist / rate);
    const f32 dy = std::fmaf(lead, -fy0, sy) - cy;
    const f32 dx = std::fmaf(lead, -fx0, sx) - cx;
    const f32 dz = std::fmaf(lead, -fz0, sz) - cz;
    const f32 dot = std::fmaf(dz, fz0, std::fmaf(dx, fx0, dy * fy0));
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    f32 hx, hy, hz, hw;
    if (dot > f(t, 0x14) * K) {
        hy = dy / len;
        hx = dx / len;
        hz = dz / len;
        hw = (std::fmaf(lead, -f(si, 0x7c), f(si, 0x8c)) - f(c, 0x8c)) / len;
    } else {
        hy = -f(c, 0x74);
        hx = -f(c, 0x70);
        hz = -f(c, 0x78);
        hw = -f(c, 0x7c);
    }
    const f32 behind = -std::fmaf(dz, hz, std::fmaf(dx, hx, dy * hy));
    if (f(t, 0x1c) * K < behind) actor_hit_volume_mark2(c);
    const f32 fz = -hz, fx = -hx, fy = -hy;
    const f32 ux = f(c, 0x60), uz = f(c, 0x68), uy = f(c, 0x64);
    const f32 ry0 = fx * uz - fz * ux;
    const f32 rz0 = fy * ux - fx * uy;
    const f32 rx0 = fz * uy - fy * uz;
    const f32 rl = std::sqrt(std::fmaf(rz0, rz0, std::fmaf(rx0, rx0, ry0 * ry0)));
    const f32 one = 1.0f;
    f32 rx = rx0, ry = ry0, rz = rz0;
    if (rl != 0.0f) {
        const f32 inv = one / rl;
        rz = rz0 * inv;
        rx = rx0 * inv;
        ry = ry0 * inv;
    }
    const f32 a = fz * rx - fx * rz;
    const f32 b = fy * rz - fz * ry;
    const f32 g = fx * ry - fy * rx;
    const f32 ul = std::sqrt(std::fmaf(g, g, std::fmaf(b, b, a * a)));
    f32 nx = b, ny = a, nz = g;
    if (ul != 0.0f) {
        const f32 inv = one / ul;
        nz = g * inv;
        nx = b * inv;
        ny = a * inv;
    }
    const f32 speed = f(t, 0x18);
    const f32 step = speed * (engine::obj_time_rate2(reinterpret_cast<engine::ObjHdr*>(p8(w(c, 4))), 0) * K);
    const f32 pz = f(c, 0x88), px = f(c, 0x80), py = f(c, 0x84);
    setf(c, 0x50, rx); setf(c, 0x54, ry); setf(c, 0x58, rz); w(c, 0x5c) = 0u;
    w(c, 0x6c) = 0u;
    setf(c, 0x60, nx); setf(c, 0x64, ny); setf(c, 0x68, nz);
    setf(c, 0x7c, -hw);
    setf(c, 0x70, fx); setf(c, 0x74, fy); setf(c, 0x78, fz);
    setf(c, 0x8c, one);
    setf(c, 0x88, std::fmaf(hz, step, pz));
    setf(c, 0x80, std::fmaf(hx, step, px));
    setf(c, 0x84, std::fmaf(hy, step, py));
    w(c, 0x5ac) = u32(w(c, 0x5ac)) | 8u;
}

}
