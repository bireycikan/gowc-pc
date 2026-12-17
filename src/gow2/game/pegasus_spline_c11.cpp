#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gowc/types.h"
#include "gow1/core/trig.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "sdk/libc.h"
#include "gow1/render/view.h"

namespace gowc::math {
void quat_slerp2(f32 t, f32 spins, be<f32>* out, const be<f32>* a, be<f32>* b);   // 0x2b77e0
}

extern "C" {
extern gowc::u8 g_0058dc30[0xec];
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00575190;
extern gowc::be<gowc::u32> g_0057664c[2];
extern gowc::be<gowc::u32> g_00821fc8[2];
extern gowc::be<gowc::u32> g_00577968;
}

namespace gowc::game {

namespace {
f32 rd(const u8* base, u32 off) { return f32(*reinterpret_cast<const be<f32>*>(base + off)); }
be<f32>& f(u8* base, u32 off) { return *reinterpret_cast<be<f32>*>(base + off); }
f32 tb(u32 off) { return rd(g_0058dc30, off); }
void spline_mix(u8* out, const u8* seg, const f32 b[4]) {
    const f32 s0 = rd(seg, 0x68), s1 = rd(seg, 0x6c);
    for (u32 c = 0; c < 16; c += 4) {
        const f32 v = std::fmaf(b[0], rd(seg, 0x20 + c), b[1] * rd(seg, 0x30 + c));
        f(out, c) = std::fmaf(b[3], s1 * rd(seg, 0x10 + c), std::fmaf(b[2], s0 * rd(seg, c), v));
    }
}
}

// @gow2 00124288
void peg_spline_point_c11(u8* out, const u8* seg, f32 t) {
    const f32 t2 = t * t, t3 = t * t2;
    f32 b[4];
    for (u32 j = 0; j < 4; ++j)
        b[j] = std::fmaf(t, tb(0x28 + j * 4), std::fmaf(t3, tb(8 + j * 4), t2 * tb(0x18 + j * 4))) + tb(0x38 + j * 4);
    spline_mix(out, seg, b);
}

// @gow2 001245a4
void peg_spline_slope_c11(u8* out, const u8* seg, f32 t) {
    const f32 t2 = t * t;
    f32 b[4];
    for (u32 j = 0; j < 4; ++j)
        b[j] = std::fmaf(t, tb(0x68 + j * 4), std::fmaf(tb(0x48 + j * 4), 0.0f, t2 * tb(0x58 + j * 4))) +
               tb(0x78 + j * 4);
    spline_mix(out, seg, b);
}

// @gow2 00124424
void peg_spline_bend_c11(u8* out, const u8* seg, f32 t) {
    f32 b[4];
    for (u32 j = 0; j < 4; ++j)
        b[j] = std::fmaf(t, tb(0xa8 + j * 4), std::fmaf(tb(0x88 + j * 4), 0.0f, tb(0x98 + j * 4) * 0.0f)) +
               tb(0xb8 + j * 4);
    spline_mix(out, seg, b);
}

namespace {
f32 len3(const u8* v) {
    const f32 x = rd(v, 0), y = rd(v, 4), z = rd(v, 8);
    return std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
}
}

// @gow2 00124748
f32 peg_spline_length_c11(const u8* seg, f32 a, f32 b) {
    const f32 d = b - a;
    const f32 h = d / 10.0f;
    f32 sum = 0.0f;
    alignas(16) u8 v[16];
    for (s32 i = 0; i < 10; ++i) {
        peg_spline_slope_c11(v, seg, a + d * f32(i) / 9.0f);
        sum = std::fmaf(h, len3(v), sum);
    }
    return sum;
}

// @gow2 00124824
f32 peg_spline_walk_c11(const u8* seg, f32 t0, u8* dist, u8* dir, u8* pos) {
    auto& left = f(dist, 0);
    f32 t = f32(left) / rd(seg, 0x70) + t0;
    alignas(16) u8 v[16];
    bool rest = false;
    for (s32 i = 0;; ++i) {
        if (t > 1.0f) t = 1.0f;
        if (t < t0) t = t0;
        const f32 e = peg_spline_length_c11(seg, t0, t) - f32(left);
        if (t >= 1.0f && e < -1.0f) {
            left = -e;
            rest = true;
            break;
        }
        if (!(std::fabs(e) >= 1.0f)) break;
        peg_spline_slope_c11(v, seg, t);
        t = t - e / len3(v);
        if (i == 49) {
            if (t > 1.0f) t = 1.0f;
            if (t < t0) t = t0;
            break;
        }
    }
    if (!rest) *reinterpret_cast<be<u32>*>(dist) = 0u;
    peg_spline_slope_c11(v, seg, t);
    f32 x = rd(v, 0), y = rd(v, 4), z = rd(v, 8);
    const f32 vw = rd(v, 0xc);
    const f32 l = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
    if (l != 0.0f) {
        const f32 k = 1.0f / l;
        z = z * k;
        x = x * k;
        y = y * k;
    }
    const f32 s0 = rd(seg, 0x60);
    const f32 sp = std::fmaf(t, rd(seg, 0x64) - s0, s0);
    f(dir, 0) = x * sp;
    f(dir, 0xc) = vw * sp;
    f(dir, 4) = sp * y;
    f(dir, 8) = sp * z;
    peg_spline_point_c11(v, seg, t);
    for (u32 c = 0; c < 16; c += 4) f(pos, c) = rd(v, c);
    return t;
}

// @gow2 00124028
void peg_flight_heading_c11(u8* out, const u8* rec, f32 t) {
    const f32 ax0 = rd(rec, 0x1ac), ay0 = rd(rec, 0x1b0), az0 = rd(rec, 0x1b4);
    const f32 bx0 = rd(rec, 0x1bc), by0 = rd(rec, 0x1c0), bz0 = rd(rec, 0x1c4);
    const f32 la2 = std::fmaf(az0, az0, std::fmaf(ax0, ax0, ay0 * ay0));
    const f32 lb2 = std::fmaf(bz0, bz0, std::fmaf(bx0, bx0, by0 * by0));
    const f32 c1 = math::sin_cos(0.0f, 1);
    const f32 la = std::sqrt(la2), lb = std::sqrt(lb2);
    const f32 s1 = math::sin_cos(0.0f, 0);
    const f32 c2 = math::sin_cos(0.0f, 1);
    const f32 s2 = math::sin_cos(0.0f, 0);
    be<f32> qa[4], qb[4], q[4];
    qa[0] = ax0 / la * s1;
    qa[1] = ay0 / la * s1;
    qa[2] = az0 / la * s1;
    qa[3] = c1;
    qb[0] = bx0 / lb * s2;
    qb[1] = by0 / lb * s2;
    qb[2] = bz0 / lb * s2;
    qb[3] = c2;
    const f32 l = std::fmaf(lb - la, t, la);
    math::quat_slerp2(t, 0.0f, q, qa, qb);
    f32 x = q[0], y = q[1], z = q[2], qw = q[3];
    const f32 n = std::sqrt(std::fmaf(qw, qw, std::fmaf(z, z, std::fmaf(x, x, y * y))));
    if (n != 0.0f) {
        y = y / n;
        z = z / n;
        qw = qw / n;
        x = x / n;
    }
    const f32 x2 = x + x, y2 = y + y, z2 = z + z;
    f(out, 0xc) = l * -0.0f;
    const f32 a = std::fmaf(y, y2, x * x2);
    const f32 oy = -std::fmaf(y, z2, -(qw * x2));
    const f32 ox = -std::fmaf(x, z2, qw * y2);
    f(out, 4) = l * oy;
    f(out, 0) = l * ox;
    f(out, 8) = l * -(1.0f - a);
}

// @gow2 00121d40
void peg_spline_shift_c11(u8* r) {
    auto cp = [r](u32 to, u32 from, u32 n) { std::memcpy(r + to, r + from, n); };
    cp(0x74, 0, 0x60);
    cp(0xd4, 0x60, 0x14);
    cp(0, 0x10, 0x10);
    cp(0x20, 0x30, 0x10);
    cp(0x68, 0x6c, 4);
    cp(0x60, 0x64, 4);
    cp(0xe8, 0xf8, 0x10);
    cp(0x108, 0x118, 0x10);
    cp(0x150, 0x154, 4);
    cp(0x148, 0x14c, 4);
    cp(0x1e0, 0x1e4, 4);
    cp(0x1ac, 0x1bc, 0x10);
    cp(0x1e8, 0x1ec, 4);
}

// @gow2 00124a58
f32 peg_spline_full_length_c11(const u8* seg) { return peg_spline_length_c11(seg, 0.0f, 1.0f); }

// @gow2 00124a64
void peg_spline_measure_c11(u8* seg) { f(seg, 0x70) = peg_spline_full_length_c11(seg); }

namespace {
be<u32>& wd(u8* base, u32 off) { return *reinterpret_cast<be<u32>*>(base + off); }
u8* path_row(u8* r) {
    u8* path = ptr<u8>(u32(wd(r, 0x1f0)));
    return ptr<u8>(u32(wd(path, 0x30)) + u32(wd(ptr<u8>(u32(wd(path, 0x20))), 0x4c)) * u32(wd(r, 0x1fc)));
}
f32 col(u8* r, u8* row, u32 c) { return rd(row, u32(wd(r, c))); }
}

// @gow2 00124a94
void peg_flight_set_point_c11(u8* r, u32 i) {
    wd(r, 0x1fc) = i;
    u8* path = ptr<u8>(u32(wd(r, 0x1f0)));
    u8* pt = ptr<u8>(u32(wd(path, 0x24)) + i * 24);
    u8* row = path_row(r);
    const f32 gs = rd(ptr<u8>(u32(g_00576790)), 0x1d4);
    const f32 dy = col(r, row, 0x220), dx = col(r, row, 0x21c), dz = col(r, row, 0x224);
    const f32 speed = col(r, row, 0x234) * 16.0f * gs;
    const f32 pz = rd(pt, 8), px = rd(pt, 0), py = rd(pt, 4);
    f32 ux = dx, uy = dy, uz = dz;
    const f32 l = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (l != 0.0f) {
        const f32 k = 1.0f / l;
        uz = dz * k;
        ux = dx * k;
        uy = dy * k;
    }
    f32 te = col(r, row, 0x238) * 16.0f;
    f(r, 0x10) = ux;
    f(r, 0x1c) = 0.0f;
    f(r, 0x14) = uy;
    f(r, 0x18) = uz;
    f(r, 0x30) = px;
    f(r, 0x64) = speed;
    f(r, 0x6c) = te;
    f(r, 0x3c) = 1.0f;
    f(r, 0x34) = py;
    f(r, 0x38) = pz;
    row = path_row(r);
    {
        const f32 ey = col(r, row, 0x214), ex = col(r, row, 0x210), ez = col(r, row, 0x218);
        f32 nx = ex, ny = ey, nz = ez;
        const f32 l2 = std::sqrt(std::fmaf(ez, ez, std::fmaf(ex, ex, ey * ey)));
        if (l2 != 0.0f) {
            const f32 k = 1.0f / l2;
            nz = ez * k;
            nx = ex * k;
            ny = ey * k;
        }
        const f32 qx = px + nx, qz = pz + nz, qy = py + ny;
        te = col(r, row, 0x238) * 16.0f;
        f(r, 0xf8) = ux;
        f(r, 0xfc) = uy;
        f(r, 0x100) = uz;
        wd(r, 0x104) = 0u;
        f(r, 0x14c) = speed;
        f(r, 0x154) = te;
        f(r, 0x118) = qx;
        f(r, 0x124) = 1.0f;
        f(r, 0x11c) = qy;
        f(r, 0x120) = qz;
    }
    row = path_row(r);
    f(r, 0x1bc) = col(r, row, 0x204) * 16.0f;
    wd(r, 0x1c8) = 0u;
    f(r, 0x1c0) = col(r, row, 0x208) * 16.0f;
    f(r, 0x1c4) = col(r, row, 0x20c) * 16.0f;
    row = path_row(r);
    f(r, 0x1e4) = col(r, row, 0x200) * 16.0f;
    row = path_row(r);
    f(r, 0x1ec) = col(r, row, 0x230) * 16.0f;
    peg_spline_measure_c11(r + 0xe8);
    peg_spline_measure_c11(r);
}

void script_call_request2(u32 enter);   // 0x17be8
s32 peg_flight_next_path_c11(u8* r, u8* arg);   // 0x126c48
void peg_flight_start_path_c11(u8* r, u8* arg, u32 path);   // 0x1264cc
void peg_flight_first_setup_c11(u8* r, u8* arg);            // 0x125ea8

// @gow2 00127340
s32 peg_flight_next_point_c11(u8* r, u8* arg) {
    u8* path = ptr<u8>(u32(wd(r, 0x1f0)));
    const u32 i = wd(r, 0x1fc);
    u8* row = path_row(r);
    if (u32(wd(row, u32(wd(r, 0x228))))) {
        g_00575190 = 1u;
        script_call_request2(0);
        wd(r, 0x200) = 0u;
        wd(r, 0x1fc) = 1u;
        wd(r, 0x1f0) = 0u;
        for (u32 o = 0x238; o >= 0x204; o -= 4) wd(r, o) = 0u;
        for (u32 o = 0x1ec; o >= 0x1cc; o -= 4) wd(r, o) = 0u;
        peg_flight_next_path_c11(r, arg);
        return 1;
    }
    u8* pt = ptr<u8>(u32(wd(path, 0x24)) + i * 24);
    const u32 links = wd(path, 0x2c);
    const s32 n = s16(u16(*reinterpret_cast<be<u16>*>(pt + 0xc)));
    const s16 first = s16(u16(*reinterpret_cast<be<u16>*>(pt + 0x12)));
    if (n > 0) {
        peg_spline_shift_c11(r);
        const s16 next = s16(u16(*ptr<be<u16>>(links + u32(s32(first)) * 4)));
        peg_flight_set_point_c11(r, u32(s32(next)));
        return 0;
    }
    if (s32(u32(wd(r, 0x1f4))) == -1) {
        const u32 alt = wd(r, 0x1f8);
        wd(r, 0x1f4) = alt;
        if (s32(alt) == -1) {
            peg_flight_start_path_c11(r, arg, 0);
            return 0;
        }
    }
    return peg_flight_next_path_c11(r, arg);
}

u8* screen_obj2();   // 0x11f528

namespace {
void row_dir(u8* r, u8* row, u32 a, u32 b, u32 c, f32& x, f32& y, f32& z) {
    const f32 vy = col(r, row, b), vx = col(r, row, a), vz = col(r, row, c);
    x = vx;
    y = vy;
    z = vz;
    const f32 l = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy)));
    if (l != 0.0f) {
        const f32 k = 1.0f / l;
        z = vz * k;
        x = vx * k;
        y = vy * k;
    }
}
const engine::Mat4* world_matrix(u8* in) {
    if (s16(u16(*reinterpret_cast<be<u16>*>(in + 0x60))) == -1) return reinterpret_cast<const engine::Mat4*>(in + 0x20);
    if (u64(*reinterpret_cast<be<u64>*>(in + 0x68)) != u64(engine::g_xform_stamp))
        engine::node_update_world(reinterpret_cast<engine::WorldNode*>(in), engine::g_xform_stamp);
    return reinterpret_cast<const engine::Mat4*>(in + 0x70);
}
void put4(u8* at, f32 x, f32 y, f32 z, f32 v) {
    f(at, 0) = x;
    f(at, 4) = y;
    f(at, 8) = z;
    f(at, 0xc) = v;
}
}

// @gow2 00126c48
s32 peg_flight_next_path_c11(u8* r, u8* arg) {
    const s32 wp = s32(u32(wd(r, 0x1f4)));
    if (wp == -1) return 0;
    const bool own = addr_of(arg) == u32(wd(screen_obj2(), 4));
    char name[0x60];
    std::snprintf(name, sizeof name, "CLI_WYP_%s%d", reinterpret_cast<const char*>(r + 0x23c), int(wp));   // @lib gow2 00373638 sprintf
    const auto in_slot = [&](u32 k) -> u32 {
        if (!u32(wd(ptr<u8>(u32(g_0057664c[k])), 0x14))) return 0;
        if (!own) {
            u8* lv = engine::vcall<u8*>(ptr<u8>(u32(g_00821fc8[1])), 20, u32(wd(arg, 4)));
            if (u32(wd(lv, 0x88)) != u32(wd(ptr<u8>(u32(g_0057664c[k])), 0x14))) return 0;
        }
        return engine::level_find(ptr<u8>(u32(wd(ptr<u8>(u32(g_0057664c[k])), 0x14))), name);
    };
    u32 found = in_slot(0);
    if (!found) found = in_slot(1);
    if (std::getenv("GOWC_PEGLOG"))   // PC: the waypoint looked for
        std::fprintf(stderr, "peg: next path %s found %08x\n", name, found);
    if (!found) return 0;
    bool go = true;
    if (wd(r, 0x1f0)) go = u32(wd(path_row(r), u32(wd(r, 0x22c)))) != 0;
    peg_flight_start_path_c11(r, arg, found);
    u8* path = ptr<u8>(u32(wd(r, 0x1f0)));
    wd(r, 0x1f8) = u32(wd(r, 0x1f4));
    wd(r, 0x1f4) = 0xffffffffu;
    if (!path || !go) return 0;
    u8* row = ptr<u8>(u32(wd(path, 0x30)));
    f32 ax, ay, az, bx, by, bz;
    row_dir(r, row, 0x21c, 0x220, 0x224, ax, ay, az);
    row_dir(r, row, 0x210, 0x214, 0x218, bx, by, bz);
    s32 ret = 0;
    if (own) {
        const f32 nx = -ax, ny = -ay, nz = -az;
        const f32 cz = std::fmaf(ny, bx, -(nx * by));
        const f32 cx = std::fmaf(nz, by, -(ny * bz));
        const f32 cy = std::fmaf(nx, bz, -(nz * bx));
        u8* so = screen_obj2();
        const f32 k0 = f(so, 0x640), k1 = f(so, 0x644);
        engine::Vec4 wpt;
        engine::waypoint_point(&wpt, ptr<u8>(found), 0);
        const f32 wx = wpt.x, wy = wpt.y, wz = wpt.z, ww = wpt.w;
        const f32 ez = std::fmaf(k1, bz, std::fmaf(k0, cz, wz));
        const f32 ex = std::fmaf(k1, bx, std::fmaf(k0, cx, wx));
        const f32 ey = std::fmaf(k1, by, std::fmaf(k0, cy, wy));
        u8* node = ptr<u8>(u32(wd(arg, 4)));
        put4(node + 0x20, cx, cy, cz, 0.0f);
        put4(node + 0x30, bx, by, bz, 0.0f);
        put4(node + 0x40, nx, ny, nz, -0.0f);
        put4(node + 0x50, ex, ey, ez, 1.0f);
        engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
        const bool loose = s16(u16(*reinterpret_cast<be<u16>*>(node + 0x60))) == -1;
        *reinterpret_cast<be<u64>*>(node + 0x68) = loose ? u64(engine::g_xform_stamp) : u64(0);
        engine::vcall<void>(arg, 5, world_matrix(ptr<u8>(u32(wd(arg, 4)))));
        u8* hero = ptr<u8>(u32(wd(ptr<u8>(u32(g_00577968)), 4)));
        engine::vcall<void>(hero, 5, world_matrix(ptr<u8>(u32(wd(arg, 4)))));
        ret = 1;
        put4(r + 0x15c, bx, by, bz, 0.0f);
        put4(r + 0x16c, ax, ay, az, 0.0f);
        put4(r + 0x17c, wx, wy, wz, ww);
        put4(r + 0x18c, wx - ax * 20.0f, wy - ay * 20.0f, wz - az * 20.0f, ww);
        put4(r + 0x19c, 0.0f, 0.0f, 0.0f, 0.0f);
        peg_spline_shift_c11(r);
        peg_flight_set_point_c11(r, 1);
        u8* s2 = screen_obj2();
        put4(s2 + 0x600, cx, cy, cz, 0.0f);
        put4(s2 + 0x610, bx, by, bz, 0.0f);
        put4(s2 + 0x620, nx, ny, nz, -0.0f);
        put4(s2 + 0x630, wx, wy, wz, ww);
    }
    peg_spline_measure_c11(r + 0xe8);
    peg_spline_measure_c11(r);
    return ret;
}

namespace {
u32 path_column(u8* path, const char* name) {
    const u32 n = wd(ptr<u8>(u32(wd(path, 0x20))), 0x40);
    u8* c = ptr<u8>(u32(wd(path, 0x34)));
    for (u32 i = 0; i < n; ++i, c += 0x4c)
        if (sdk::stricmp(name, reinterpret_cast<const char*>(c)) == 0) return wd(c, 0x3c);   // @lib gow2 00373190 stricmp
    return 0xffffffffu;
}
}

// @gow2 001264cc
void peg_flight_start_path_c11(u8* r, u8* arg, u32 path) {
    const u32 old = wd(r, 0x1f0);
    wd(r, 0x1f0) = path;
    if (!path) return;
    u8* p = ptr<u8>(path);
    static const struct {
        const char* name;
        u32 off;
    } k[] = {{"Radius", 0x200},     {"CamOffsetX", 0x204},  {"CamOffsetY", 0x208},  {"CamOffsetZ", 0x20c},
             {"UpVecX", 0x210},     {"UpVecY", 0x214},      {"UpVecZ", 0x218},      {"ForwardVecX", 0x21c},
             {"ForwardVecY", 0x220}, {"ForwardVecZ", 0x224}, {"Speed", 0x234},       {"Curvature", 0x238},
             {"Warp", 0x228},       {"PopToNext", 0x22c},   {"CamRadius", 0x230}};
    for (const auto& e : k) wd(r, e.off) = path_column(p, e.name);
    wd(r, 0x1d0) = 0u;
    wd(r, 0x1cc) = 0u;
    if (old)
        peg_spline_shift_c11(r);
    else
        peg_flight_first_setup_c11(r, arg);
    peg_flight_set_point_c11(r, 0);
    std::memcpy(r + 0x74, r, 0x60);
    std::memcpy(r + 0xd4, r + 0x60, 0x14);
}

// @gow2 00125ea8
void peg_flight_first_setup_c11(u8* r, u8* arg) {
    u8* path = ptr<u8>(u32(wd(r, 0x1f0)));
    engine::Mat4 b;
    bool moved = false;
    if (u32(wd(ptr<u8>(u32(wd(path, 0x20))), 8))) {
        if (u8* o = ptr<u8>(u32(wd(path, 0x18)))) {
            if (const u32 mm = wd(o, 0xfc)) {
                auto* m = ptr<engine::Model>(mm);
                const engine::Mat4* root = &m->root;
                if (s32(*reinterpret_cast<const be<s32>*>(m->skel.get() + 0x18)) < 0)
                    root = &m->local_joints.get()[u16(m->root_joint)];
                render::mat4_mul(&b, root, world_matrix(o));
                moved = true;
            }
        }
    }
    if (!moved) {
        for (u32 i = 0; i < 16; ++i) b.m[i] = 0.0f;
        b.m[0] = b.m[5] = b.m[10] = b.m[15] = 1.0f;
    }
    engine::Mat4 inv;
    render::mat4_inverse_affine(&inv, &b);
    const auto I = [&inv](u32 i, u32 j) { return f32(inv.m[i * 4 + j]); };
    const auto through = [&I](f32 x, f32 y, f32 z, f32 v, u32 c) {
        return std::fmaf(v, I(3, c), std::fmaf(z, I(2, c), std::fmaf(x, I(0, c), y * I(1, c))));
    };
    u8* node = ptr<u8>(u32(wd(arg, 4)));
    const engine::Mat4* wm = world_matrix(node);
    const f32 px0 = wm->m[12], py0 = wm->m[13], pz0 = wm->m[14], pw0 = wm->m[15];
    const f32 pw = through(px0, py0, pz0, pw0, 3), px = through(px0, py0, pz0, pw0, 0);
    const f32 py = through(px0, py0, pz0, pw0, 1), pz = through(px0, py0, pz0, pw0, 2);
    wm = world_matrix(ptr<u8>(u32(wd(arg, 4))));
    const f32 ux0 = wm->m[4], uw0 = wm->m[7], uz0 = wm->m[6], uy0 = wm->m[5];
    wm = world_matrix(ptr<u8>(u32(wd(arg, 4))));
    const f32 vy = rd(arg, 0xe4), vx = rd(arg, 0xe0), vz = rd(arg, 0xe8);
    const f32 ny = -f32(wm->m[9]), nx = -f32(wm->m[8]), nz = -f32(wm->m[10]), nw = -f32(wm->m[11]);
    f32 sp = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy)));
    const f32 dw = through(nx, ny, nz, nw, 3), dx = through(nx, ny, nz, nw, 0);
    const f32 dy = through(nx, ny, nz, nw, 1), dz = through(nx, ny, nz, nw, 2);
    if (sp < 1.0f) sp = col(r, ptr<u8>(u32(wd(path, 0x30))), 0x234) * 16.0f * rd(ptr<u8>(u32(g_00576790)), 0x1d4);
    put4(r, dx, dy, dz, dw);
    put4(r + 0x20, px, py, pz, pw);
    f(r, 0x60) = sp;
    f(r, 0x68) = 80.0f;
    put4(r + 0xe8, dx, dy, dz, dw);
    f(r, 0x150) = 80.0f;
    f(r, 0x148) = sp;
    const f32 qx = through(ux0, uy0, uz0, uw0, 0), qw = through(ux0, uy0, uz0, uw0, 3);
    const f32 qy = through(ux0, uy0, uz0, uw0, 1), qz = through(ux0, uy0, uz0, uw0, 2);
    put4(r + 0x108, px + qx, py + qy, pz + qz, pw + qw);
    u8* row = ptr<u8>(u32(wd(ptr<u8>(u32(wd(r, 0x1f0))), 0x30)));
    f(r, 0x1ac) = col(r, row, 0x204) * 16.0f;
    wd(r, 0x1b8) = 0u;
    f(r, 0x1b0) = col(r, row, 0x208) * 16.0f;
    f(r, 0x1b4) = col(r, row, 0x20c) * 16.0f;
    f(r, 0x1e0) = col(r, row, 0x200) * 16.0f;
    f(r, 0x1e8) = col(r, row, 0x230) * 16.0f;
}

}
