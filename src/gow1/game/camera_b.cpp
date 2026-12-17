#include "gow1/core/trig.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/game/camera_target.h"
#include "gow1/game/hero_camera.h"
#include "gow1/render/view.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern gowc::bep<const char> g_ares_camera[3];   // 0x52bf00

extern "C" {
extern gowc::be<gowc::f32> g_00505098;
extern gowc::be<gowc::f32> g_0050509c;
extern gowc::be<gowc::f32> g_005050a4;
extern gowc::be<gowc::f32> g_005050a8;
extern gowc::be<gowc::f32> g_005050bc;
extern gowc::be<gowc::f32> g_005050c0;
extern gowc::be<gowc::f32> g_005050f8;
extern gowc::be<gowc::f32> g_005050fc;
extern gowc::be<gowc::f32> g_00505100;
extern gowc::be<gowc::f32> g_0050510c;
extern gowc::be<gowc::u32> g_player_obj;  // 0x53ad38
extern gowc::be<gowc::u32> g_hero_cam;    // 0x53a1ac
extern gowc::be<gowc::u32> g_cam_curves_drawn;   // 0x53a1f0
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::be<gowc::f32> g_00505088;
extern gowc::be<gowc::f32> g_0050508c;
extern gowc::be<gowc::f32> g_00505090;
extern gowc::be<gowc::f32> g_00505094;
extern gowc::be<gowc::f32> g_005050ac;
extern gowc::be<gowc::f32> g_005050b0;
extern gowc::be<gowc::f32> g_005050b4;
extern gowc::be<gowc::f32> g_005050b8;
extern gowc::be<gowc::f32> g_005050c4;
extern gowc::be<gowc::f32> g_005050c8;
extern gowc::be<gowc::f32> g_005050cc;
extern gowc::be<gowc::f32> g_005050d0;
extern gowc::be<gowc::f32> g_005050d4;
extern gowc::be<gowc::f32> g_005050d8;
extern gowc::be<gowc::f32> g_005050dc;
extern gowc::be<gowc::f32> g_005050e0;
extern gowc::be<gowc::f32> g_005050e4;
extern gowc::be<gowc::f32> g_005050e8;
extern gowc::be<gowc::f32> g_005050ec;
extern gowc::be<gowc::f32> g_005050f0;
extern gowc::be<gowc::f32> g_005050f4;
extern gowc::be<gowc::f32> g_00505104;
extern gowc::be<gowc::f32> g_00505108;
}

namespace gowc::engine {
void camera_curve_nop();   // 0x16e01c
}

namespace gowc::game {

struct OrbTuning;
extern OrbTuning g_orb_tuning;                 // 0x53a1f8
struct OrbEmitterParams;
extern OrbEmitterParams g_orb_emitter_params;  // 0x53a250

namespace {

u8* ares(u32 off) {
    if (off < 0x58) return reinterpret_cast<u8*>(&g_orb_tuning) + off;
    return reinterpret_cast<u8*>(&g_orb_emitter_params) + (off - 0x58);
}
be<f32>& ares_f(u32 off) { return *reinterpret_cast<be<f32>*>(ares(off)); }
bep<CamTarget>& ares_target(u32 i) { return *reinterpret_cast<bep<CamTarget>*>(ares(0x30 + 4 * i)); }

void tune_target(CamTarget* t, f32 weight, u32 kind) {
    t->_40 = f32(g_005050a8) * 16.0f;
    t->_3c = f32(g_0050510c) * 16.0f;
    t->_44 = weight;
    t->_48 = kind;
}

s32 named_joint(engine::Instance* in, const char* name) {
    if (!name) return -1;
    return engine::model_find_joint(in->model.get(), engine::name_hash(name, 0));
}
}

// @gow1 00056834
be<f32>* ares_cam_rail_point(be<f32>* out, f32 t) {
    const f32 x = std::fma(t, f32(ares_f(0x00)), f32(ares_f(0x10)));
    const f32 y = std::fma(t, f32(ares_f(0x04)), f32(ares_f(0x14)));
    const f32 z = std::fma(t, f32(ares_f(0x08)), f32(ares_f(0x18)));
    const f32 w = std::fma(t, f32(ares_f(0x0c)), f32(ares_f(0x1c)));
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
    const f32 base = ares_f(0x24);
    out[1] = base;
    const f32 dy = base - f32(ares_f(0x24));
    const f32 dx = x - f32(ares_f(0x20));
    const f32 dz = z - f32(ares_f(0x28));
    const f32 radius = f32(g_0050509c) * 16.0f;
    const f32 d = std::sqrt(std::fma(dz, dz, std::fma(dx, dx, dy * dy)));
    if (radius >= d) return out;
    out[1] = std::fma(d - f32(ares_f(0x2c)), f32(g_00505098), base);
    return out;
}

// @gow1 000568e0
void ares_cam_tune() {
    const f32 lift = (f32(g_005050fc) - f32(g_005050f8)) * 16.0f;
    static constexpr u32 kOrder[4] = {2, 3, 0, 1};
    for (u32 i : kOrder) {
        CamTarget* t = ares_target(i);
        const bool body = i == 1 || i == 3;
        tune_target(t, body ? 1.0f : f32(g_005050a4), body ? 1 : 2);
        if (body) {
            t->offset[3] = 0.0f;
            t->offset[0] = 0.0f;
            t->offset[2] = 0.0f;
            t->offset[1] = lift;
        }
    }
    const f32 angle = g_005050bc, limit = g_005050c0;
    ares_f(0xfc) = angle + limit;
    ares_f(0xf8) = angle - limit;
    ares_f(0x20) = f32(ares_f(0x54)) * 16.0f;
    ares_f(0x2c) = f32(g_0050509c) * 16.0f;
    ares_f(0x24) = f32(g_005050fc) * 16.0f;
    ares_f(0x28) = f32(g_00505100) * 16.0f;
}

// @gow1 00056a68
void ares_cam_bind(void* soldier) {
    *reinterpret_cast<bep<void>*>(ares(0x104)) = soldier;
    g_player_cam_target->_01 = 0;
    const u32 listener = *ptr<be<u32>>(u32(g_player_obj) + 4);
    auto* hero = ptr<engine::Instance>(u32(*ptr<be<u32>>(listener + 4)));
    ares_target(2) = cam_target_create(hero, named_joint(hero, g_ares_camera[2].get()));
    ares_target(3) = cam_target_create(hero, -4);
    auto* body = ptr<engine::Instance>(u32(*reinterpret_cast<be<u32>*>(static_cast<u8*>(soldier) + 4)));
    ares_target(0) = cam_target_create(body, named_joint(body, g_ares_camera[1].get()));
    ares_target(1) = cam_target_create(ptr<engine::Instance>(u32(*reinterpret_cast<be<u32>*>(static_cast<u8*>(soldier) + 4))), -4);
    ares_cam_tune();
    *ares(0x108) = 1;
}

// @gow1 000584a0 @gow2 0005a3e4 @gow1 0005b1a4 @gow2 0005d974
f32 angle_lerp_deg(f32 a, f32 b, f32 t) {
    const f32 d = b - a;
    f32 r;
    if (d > 180.0f) r = std::fma(t, (b - 360.0f) - a, a);
    else if (!(d >= -180.0f)) r = std::fma(t, (b + 360.0f) - a, a);
    else r = std::fma(t, d, a);
    if (r > 180.0f) return r - 360.0f;
    if (r >= -180.0f) return r;
    return r + 360.0f;
}

namespace {

constexpr f32 kPi = 3.14159202575683594f;   // 0x40490fd8

be<u32>& ares_u(u32 off) { return *reinterpret_cast<be<u32>*>(ares(off)); }
V4 ares_v4(u32 off) { return {ares_f(off), ares_f(off + 4), ares_f(off + 8), ares_f(off + 12)}; }

V4 mat_row(const engine::Mat4& m, int r) {
    return {m.m[4 * r], m.m[4 * r + 1], m.m[4 * r + 2], m.m[4 * r + 3]};
}

// @gow1 000561f8
f32 hlen(const V4& v) { return std::sqrt(std::fma(v.x, v.x, v.z * v.z)); }

V4 in_view(const V4& d) {
    const auto el = [](int i) { return f32(ares_f(0x88 + 4 * i)); };
    V4 c;
    c.x = std::fma(d.w, el(12), std::fma(d.z, el(8), std::fma(d.x, el(0), d.y * el(4))));
    c.y = std::fma(d.w, el(13), std::fma(d.z, el(9), std::fma(d.x, el(1), d.y * el(5))));
    c.z = std::fma(d.w, el(14), std::fma(d.z, el(10), std::fma(d.x, el(2), d.y * el(6))));
    c.w = std::fma(d.w, el(15), std::fma(d.z, el(11), std::fma(d.x, el(3), d.y * el(7))));
    return c;
}

u32 rail_curve_segment(const engine::CameraCurve* c, f32 t) {
    const s32 n = s32(u32(c->count));
    const be<f32>* knots = c->knots.get();
    u32 i = 0;
    while (s32(i) < n - 1 && !(f32(knots[i]) >= t)) ++i;
    return i;
}

// @gow1 00055ef0
f32 hermite(f32 p0, f32 m0, f32 p1, f32 m1, f32 u) {
    const f32 u2 = u * u;
    const f32 u3 = u * u2;
    const f32 h01 = std::fma(u3, -2.0f, u2 * 3.0f);
    const f32 h10 = u + std::fma(u2, -2.0f, u3);
    const f32 h11 = u3 - u2;
    const f32 h00 = std::fma(std::fma(u2, -3.0f, u3 + u3), p0, p0);
    return std::fma(h11, m1, std::fma(h10, m0, std::fma(h01, p1, h00)));
}

// @gow1 00055f34
f32 soft_clamp(f32 lo, f32 hi, f32 x) {
    const f32 w = (hi - lo) * 0.5f * f32(g_00505088);
    const f32 a0 = lo - w;
    if (a0 > x) return lo;
    const f32 a1 = lo + w;
    if (x < a1) return hermite(a0, 0.0f, a1, 1.0f, (x - a0) / (a1 - a0));
    const f32 b0 = hi - w;
    if (x < b0) return x;
    const f32 b1 = hi + w;
    if (x < b1) return hermite(b0, 1.0f, b1, 0.0f, (x - b0) / (b1 - b0));
    return hi;
}

// @gow1 00056060
void rail_reset(be<f32>* r, f32 t, f32 lo, f32 hi) {
    r[8] = hi;
    r[0] = t;
    r[2] = 0.0f;
    r[7] = lo;
    r[1] = 0.0f;
}

// @gow1 0005607c
f32 rail_follow(be<f32>* r, f32 t, f32 , f32 step) {
    const f32 cur = r[0];
    const f32 cap = step * f32(g_0050508c);
    const f32 d = soft_clamp(-cap, cap, t - cur);
    r[0] = std::fma(d, 1.0f - f32(g_00505090), cur);
    return r[0];
}

// @gow1 000560ec
s32 ray_sphere(const V4& o, const V4& d, const V4& c, be<f32>* t0, be<f32>* t1) {
    const f32 a = std::fma(d.z, d.z, std::fma(d.x, d.x, d.y * d.y));
    const f32 oo = std::fma(o.z, o.z, std::fma(o.x, o.x, o.y * o.y));
    const f32 cc = std::fma(c.z, c.z, std::fma(c.x, c.x, c.y * c.y));
    const f32 oc = std::fma(c.z, o.z, std::fma(c.x, o.x, c.y * o.y));
    const f32 h = std::fma(o.z - c.z, d.z, std::fma(o.x - c.x, d.x, (o.y - c.y) * d.y));
    const f32 b = h + h;
    const f32 k = (std::fma(oc, -2.0f, oo + cc) - c.w * c.w) * (a * -4.0f);
    const f32 disc = std::fma(b, b, k);
    if (disc < 0.0f) return 0;
    if (disc == 0.0f) {
        const f32 t = b / (a * -2.0f);
        *t1 = t;
        *t0 = t;
        return 1;
    }
    const f32 r = std::sqrt(disc);
    *t0 = (r - b) / (a + a);
    *t1 = (-b - r) / (a + a);
    return 2;
}

// @gow1 00056218
void rail_point(f32 s, be<f32>* out) {
    const f32 base = ares_f(0x24);
    const f32 x = std::fma(s, f32(ares_f(0x00)), f32(ares_f(0x10)));
    const f32 dy = base - base;
    const f32 z = std::fma(s, f32(ares_f(0x08)), f32(ares_f(0x18)));
    const f32 w = std::fma(s, f32(ares_f(0x0c)), f32(ares_f(0x1c)));
    const f32 hd = g_00505094, radius = g_0050509c, slope = g_00505098;
    const f32 inner = (radius - hd) * 16.0f;
    out[0] = x;
    out[1] = base;
    out[2] = z;
    out[3] = w;
    const f32 dx = x - f32(ares_f(0x20));
    const f32 dz = z - f32(ares_f(0x28));
    const f32 d = std::sqrt(std::fma(dz, dz, std::fma(dx, dx, dy * dy)));
    f32 rise = 0.0f;
    if (!(d < inner)) {
        const f32 outer = (hd + radius) * 16.0f;
        if (d < outer) {
            rise = hermite(0.0f, 0.0f, hd * slope, slope, (d - inner) / (outer - inner)) * 16.0f;
        } else {
            rise = slope * std::fma(radius, -16.0f, d);
        }
    }
    out[1] = rise + base;
}

// @gow1 0005634c
V4 rail_point_v4(f32 s) {
    be<f32> p[4];
    rail_point(s, p);
    return {p[0], p[1], p[2], p[3]};
}

}

// @gow1 00056bb0
f32 ares_cam_place(f32 s, const V4& pt, CamMode* m) {
    const V4 a = {f32(ares_f(0xc8)) - pt.x, f32(ares_f(0xcc)) - pt.y, f32(ares_f(0xd0)) - pt.z,
                  f32(ares_f(0xd4)) - pt.w};
    const V4 b = {f32(ares_f(0xd8)) - pt.x, f32(ares_f(0xdc)) - pt.y, f32(ares_f(0xe0)) - pt.z,
                  f32(ares_f(0xe4)) - pt.w};
    const f32 da = hlen(a), db = hlen(b);
    const f32 nearest = da > db ? db : da;
    const f32 farthest = da < db ? db : da;
    f32 too_near = std::fma(f32(g_005050e4), 16.0f, -nearest);
    if (too_near < 0.0f) too_near = 0.0f;
    f32 too_far = farthest - f32(g_005050ec) * 16.0f;
    if (too_far < 0.0f) too_far = 0.0f;

    CamLook L{};
    for (int c = 0; c < 4; ++c) L.point[c] = ares_f(0x10c + 4 * c);
    L.yaw = ares_f(0x11c);
    L.pitch = 0.0f;
    L.tyaw = 0.0f;
    L.tpitch = 0.0f;
    L.dist = s;
    L.roll = ares_f(0x130);
    L._28[0] = ares_f(0x134);
    L._28[1] = ares_f(0x138);
    engine::Mat4 cam;
    cam_look_to_mat(&cam, &L);
    cam.m[12] = pt.x;
    cam.m[13] = pt.y;
    cam.m[14] = pt.z;
    cam.m[15] = pt.w;
    engine::Mat4 view;
    render::mat4_inverse_rigid(&view, &cam);
    const auto v = [&view](int i) { return f32(view.m[i]); };

    f32 yaws[2] = {0.0f, 0.0f}, pitches[2] = {0.0f, 0.0f};
    f32 yaw_sum = 0.0f, pitch_sum = 0.0f;
    s32 n = 0;
    for (CamTarget& t : g_cam_targets.slots) {
        if (!cam_target_live(&t) || !(u32(t._48) & 2)) continue;
        be<f32> rest[4];
        cam_target_rest(rest, &t);
        const f32 dx = f32(rest[0]) - pt.x, dy = f32(rest[1]) - pt.y, dz = f32(rest[2]) - pt.z,
                  dw = f32(rest[3]) - pt.w;
        V4 c;
        c.x = std::fma(dw, v(12), std::fma(dz, v(8), std::fma(dx, v(0), dy * v(4))));
        c.z = std::fma(dw, v(14), std::fma(dz, v(10), std::fma(dx, v(2), dy * v(6))));
        c.w = std::fma(dw, v(15), std::fma(dz, v(11), std::fma(dx, v(3), dy * v(7))));
        c.y = std::fma(dw, v(13), std::fma(dz, v(9), std::fma(dx, v(1), dy * v(5))));
        f32 yaw, pitch;
        cam_dir_angles(c, yaw, pitch);
        if (n <= 1) {
            yaws[n] = yaw;
            pitches[n] = pitch;
        }
        yaw_sum = yaw_sum - yaw;
        pitch_sum = pitch_sum - pitch;
        ++n;
    }
    const f32 spread_h = cam_angle_excess(std::fabs(yaws[0] - yaws[1]), ares_f(0x13c), g_005050d4);
    const f32 spread_v = cam_angle_excess(std::fabs(pitches[0] - pitches[1]), ares_f(0x140), g_005050dc);
    if (n != 0) {
        pitch_sum = pitch_sum / f32(n);
        yaw_sum = yaw_sum / f32(n);
    }
    engine::Mat4 turn;
    engine::mat_from_angles(pitch_sum / -180.0f * kPi, yaw_sum / -180.0f * kPi, 0.0f, &turn);
    engine::Mat4 out;
    render::mat4_mul(&out, &turn, &cam);
    m->xform = out;

    f32 score = spread_v * f32(g_005050e0);
    score = std::fma(spread_h, f32(g_005050d8), score);
    score = std::fma(too_near, f32(g_005050e8), score);
    score = std::fma(too_far, f32(g_005050f0), score);
    return std::fma(s * f32(g_005050f4), 0.0625f, score);
}

// @gow1 00057c70
f32 ares_cam_score(f32 t, const V4& p, const V4& pt) {
    const f32 dx = pt.x - p.x, dy = pt.y - p.y, dz = pt.z - p.z;
    f32 ux = dx, uy = dy, uz = dz;
    const f32 dl = std::sqrt(std::fma(dz, dz, std::fma(dx, dx, dy * dy)));
    if (dl != 0.0f) {
        const f32 k = 1.0f / dl;
        uz = dz * k;
        ux = dx * k;
        uy = dy * k;
    }
    const V4 t0 = ares_v4(0xc8), t1 = ares_v4(0xd8);
    const f32 ex = t1.x - t0.x, ey = t1.y - t0.y, ez = t1.z - t0.z;
    f32 vx = ex, vy = ey, vz = ez;
    const f32 el = std::sqrt(std::fma(ez, ez, std::fma(ex, ex, ey * ey)));
    if (el != 0.0f) {
        const f32 k = 1.0f / el;
        vz = ez * k;
        vx = ex * k;
        vy = ey * k;
    }
    f32 angle = math::acos_poly(std::fma(vz, uz, std::fma(vx, ux, vy * uy))) / kPi * 180.0f;
    if (u32(ares_u(0x40))) {
        if (angle > 90.0f) angle = 180.0f - angle;
        angle = std::fabs(angle);
    }
    f32 f_line = f32(g_005050ac) - angle;
    if (f_line <= 0.0f) f_line = 0.0f;

    const CamTarget* c0 = ptr<CamTarget>(u32(ares_u(0xe8)));
    const CamTarget* c1 = ptr<CamTarget>(u32(ares_u(0xec)));
    const V4 v0 = in_view({t0.x - pt.x, t0.y - pt.y, t0.z - pt.z, t0.w - pt.w});
    const f32 yaw0 = math::atan2_xy(-v0.x, -v0.z) / -kPi * 180.0f;
    const f32 h0 = hlen(v0);
    const V4 v1 = in_view({t1.x - pt.x, t1.y - pt.y, t1.z - pt.z, t1.w - pt.w});
    const f32 r0 = f32(c0->_40) * 100.0f / h0;
    const f32 yaw1 = math::atan2_xy(-v1.x, -v1.z) / -kPi * 180.0f;
    f32 h1 = hlen(v1);
    const f32 r1 = f32(c1->_40) * 100.0f / h1;
    f32 overlap, span;
    if (yaw0 > yaw1) {
        overlap = (yaw1 + r1) - (yaw0 - r0);
        span = (yaw0 + r0) - (yaw1 - r1);
    } else {
        overlap = (yaw0 + r0) - (yaw1 - r1);
        span = (yaw1 + r1) - (yaw0 - r0);
    }
    if (!(overlap > 0.0f)) overlap = 0.0f;
    if (!u32(ares_u(0x4c)) && h0 < h1) overlap = 0.0f;
    f32 apart = f32(ares_f(0x48)) - span;
    const f32 past_max = span - f32(g_005050b0);
    if (!(apart > past_max)) apart = past_max;
    if (apart <= 0.0f) apart = 0.0f;

    const engine::CameraCurve* curve = ptr<engine::CameraCurve>(u32(ares_u(0x100)));
    const engine::Mat4& sg = curve->segments.get()[rail_curve_segment(curve, t)];
    const auto s = [&sg](int i) { return f32(sg.m[i]); };
    const f32 t3 = t * (t * 3.0f), t2 = t + t;
    const f32 tx = std::fma(s(12), 0.0f, std::fma(t3, s(0), t2 * s(4)) + s(8));
    const f32 ty = std::fma(s(13), 0.0f, std::fma(t3, s(1), t2 * s(5)) + s(9));
    const f32 tz = std::fma(s(14), 0.0f, std::fma(t3, s(2), t2 * s(6)) + s(10));
    const f32 tw = std::fma(s(15), 0.0f, std::fma(t3, s(3), t2 * s(7)) + s(11));
    f32 ax = tx, ay = ty, az = tz;
    const f32 tl = std::sqrt(std::fma(tz, tz, std::fma(tx, tx, ty * ty)));
    if (tl != 0.0f) {
        const f32 k = 1.0f / tl;
        az = tz * k;
        ax = tx * k;
        ay = ty * k;
    }
    const f32 nx = std::fma(tx, 0.0f, -(tz * 0.0f));
    const f32 ny = tz - ty * 0.0f;
    const f32 nz = ty * 0.0f - tx;
    f32 bx = nx, by = ny, bz = nz;
    const f32 nl = std::sqrt(std::fma(nz, nz, std::fma(ny, ny, nx * nx)));
    if (nl != 0.0f) {
        const f32 k = 1.0f / nl;
        bz = nz * k;
        by = ny * k;
        bx = nx * k;
    }
    const f32 qx = p.x - pt.x, qy = p.y - pt.y, qz = p.z - pt.z, qw = p.w - pt.w;
    const f32 side = -std::fma(qw, 0.0f, std::fma(qz, bz, std::fma(qx, by, qy * bx)));
    const f32 along = -std::fma(qw, tw, std::fma(qz, az, std::fma(qx, ax, qy * ay)));
    const f32 dolly = cam_angle_excess(math::atan2_xy(side, along) / kPi * 180.0f, ares_f(0xf8), ares_f(0xfc));

    if (!(h0 > h1)) h1 = h0;
    f32 too_near = std::fma(f32(g_005050c4), 16.0f, -h1);
    if (too_near < 0.0f) too_near = 0.0f;

    f32 hx = qx, hz = qz;
    const f32 ql = std::sqrt(std::fma(qz, qz, std::fma(qx, qx, qy * qy)));
    if (ql != 0.0f) {
        const f32 k = 1.0f / ql;
        hz = qz * k;
        hx = qx * k;
    }
    be<f32> far_t = 0.0f, near_t = 0.0f;
    f32 rim = 0.0f;
    if (ray_sphere({p.x, 0.0f, p.z, p.w}, {-hx, 0.0f, -hz, -qw}, {ares_f(0x20), 0.0f, ares_f(0x28), ares_f(0x2c)},
                   &far_t, &near_t)) {
        if (f32(far_t) > f32(near_t)) {
            const f32 d = f32(far_t) * 0.0625f;
            if (!(d < 0.0f)) rim = f32(g_005050cc) - d;
        } else {
            const f32 d = f32(near_t) * 0.0625f;
            if (d >= 0.0f) rim = f32(g_005050cc) - d;
        }
        if (!(rim >= 0.0f)) rim = 0.0f;
    }
    if (*ares(0xf4)) *ares(0xf4) = 0;

    f32 score = apart * f32(g_005050b4);
    score = std::fma(f_line, f32(ares_f(0x44)), score);
    score = std::fma(overlap, f32(g_005050b8), score);
    score = std::fma(dolly, f32(ares_f(0x50)), score);
    score = std::fma(too_near, f32(g_005050c8), score);
    return std::fma(rim, f32(g_005050d0), score);
}

// @gow1 0005715c
void ares_cam_frame(CamMode* m) {
    CamLook& L = m->look;
    if (*ares(0x108)) {
        cam_look_from_mat(&cam_node_world(m->volume.get()), &L);
        *ares(0x108) = 0;
    }
    ares_cam_tune();
    *reinterpret_cast<bep<CamMode>*>(ares(0xf0)) = m;
    *reinterpret_cast<bep<engine::CameraCurve>*>(ares(0x100)) = m->curve.get();

    auto* node = ptr<engine::Camera>(u32(g_hero_cam) ? u32(*ptr<be<u32>>(u32(g_hero_cam) + 8)) : 0u);
    const engine::Mat4& world = cam_node_world(node);
    if (u64(node->_f0) < u64(node->stamp)) {
        node->_f0 = u64(node->stamp);
        engine::Mat4 inv;
        render::mat4_inverse_rigid(&inv, &world);
        node->projection = inv;
        node->dirty = 1;
    }
    std::memcpy(ares(0x88), &node->projection, sizeof(engine::Mat4));
    *ares(0xf4) = 1;

    s32 n = 0;
    for (CamTarget& t : g_cam_targets.slots) {
        if (cam_target_live(&t) && (u32(t._48) & 1) && n <= 1) {
            be<f32> rest[4];
            cam_target_rest(rest, &t);
            for (int c = 0; c < 4; ++c) ares_f(0xc8 + 16 * n + 4 * c) = rest[c];
            *reinterpret_cast<bep<CamTarget>*>(ares(0xe8 + 4 * n)) = &t;
            ++n;
        }
    }

    const f32 hd = f32(L.dist) * (math::sin_cos(f32(L.tyaw) / 180.0f * kPi, 1) *
                                  math::sin_cos(f32(L.tpitch) / 180.0f * kPi, 1));
    const V4 r1 = mat_row(m->xform, 1), r2 = mat_row(m->xform, 2), r3 = mat_row(m->xform, 3);
    const V4 P = {r3.x - hd * r2.x, r3.y - hd * r2.y, r3.z - hd * r2.z, r3.w - hd * r2.w};
    be<f32>* rail_t = &ares_f(0x58);
    if (f32(m->curve_t) < 0.0f) {
        const V4 dir = {-r2.x, -r2.y, -r2.z, -r2.w};
        m->curve_t = curve_search_first(m->volume.get(), m->curve.get(), P, r3, dir, 0, ares_cam_score);
        const engine::CameraCurve* c = m->curve.get();
        rail_reset(rail_t, m->curve_t, 0.0f, c->knots.get()[u32(c->count) - 1]);
    } else {
        if (u32(g_cam_curves_drawn)) engine::camera_curve_nop();
        const f32 found = curve_search_near(m->curve_t, m->volume.get(), m->curve.get(), P, ares_cam_score);
        m->curve_t = rail_follow(rail_t, found, 1.0f, g_0052b750);
    }

    const f32 t = m->curve_t;
    const engine::CameraCurve* curve = m->curve.get();
    const f32 t2 = t * t, t3 = t * t2;
    const engine::Mat4& sg = curve->segments.get()[rail_curve_segment(curve, t)];
    const auto s = [&sg](int i) { return f32(sg.m[i]); };
    const f32 cw = std::fma(t, s(11), std::fma(t3, s(3), t2 * s(7))) + s(15);
    const f32 cx = std::fma(t, s(8), std::fma(t3, s(0), t2 * s(4))) + s(12);
    const f32 cy = std::fma(t, s(9), std::fma(t3, s(1), t2 * s(5))) + s(13);
    const f32 cz = std::fma(t, s(10), std::fma(t3, s(2), t2 * s(6))) + s(14);
    const f32 k = 1.0f / cw;
    const V4 D = {P.x - cx * k, P.y - cy * k, P.z - cz * k, P.w - cw * k};
    f32 yaw, pitch;
    cam_dir_angles_up(D, r1, yaw, pitch);
    L.pitch = pitch;
    L.yaw = yaw;
    std::memcpy(ares(0x10c), &L, 0x30);

    f32 nx = D.x, ny = D.y, nz = D.z;
    const f32 dl = std::sqrt(std::fma(D.z, D.z, std::fma(D.x, D.x, D.y * D.y)));
    if (dl != 0.0f) {
        const f32 kk = 1.0f / dl;
        nz = D.z * kk;
        nx = D.x * kk;
        ny = D.y * kk;
    }
    ares_f(0x00) = -nx;
    ares_f(0x04) = -ny;
    ares_f(0x0c) = -D.w;
    ares_f(0x08) = -nz;
    const f32 px = L.point[0], py = L.point[1], pz = L.point[2], pw = L.point[3];
    ares_f(0x18) = pz;
    ares_f(0x14) = py;
    ares_f(0x1c) = pw;
    ares_f(0x10) = px;
    const f32 s_max = hlen(D);
    f32 s0 = hlen({r3.x - px, r3.y - py, r3.z - pz, r3.w - pw});
    if (s0 <= 0.0f) s0 = 0.0f;
    if (!(s0 < s_max)) s0 = s_max;

    V4 best_pt = rail_point_v4(s0);
    f32 best_s = s0;
    f32 best = ares_cam_place(s0, best_pt, m);
    f32 step = -1.0f;
    f32 next = step + best_s;
    if (next <= 0.0f) next = 0.0f;
    for (;;) {
        const f32 sc = next < s_max ? next : s_max;
        const V4 q = rail_point_v4(sc);
        const f32 v = ares_cam_place(sc, q, m);
        const f32 moved = best_s - s0;
        const int sb = moved < 0.0f ? -1 : (moved > 0.0f ? 1 : 0);
        const int sd = step < 0.0f ? -1 : (step > 0.0f ? 1 : 0);
        const bool worse = best < v || (best == v && (sb == sd || sb == 0));
        const f32 ey = best_pt.y - q.y, ex = best_pt.x - q.x, ez = best_pt.z - q.z;
        if (worse) {
            step = step * -0.5f;
        } else {
            best_s = sc;
            best = v;
            best_pt = q;
        }
        if (!(std::fma(ez, ez, std::fma(ex, ex, ey * ey)) > 0.001f)) break;
        next = step + best_s;
        if (!(next > 0.0f)) next = 0.0f;
    }

    const f32 frame = g_0052b750;
    const f32 lo = f32(g_00505104) * 16.0f * frame;
    const f32 hi = frame * (f32(g_00505108) * 16.0f);
    const f32 s1 = s0 + soft_clamp(lo, hi, best_s - s0);
    ares_cam_place(s1, rail_point_v4(s1), m);
    cam_look_from_mat(&m->xform, &L);
    if (static const bool log = std::getenv("GOWC_CAMLOG") != nullptr; log) {
        static u32 fr = 0;
        if (fr++ % 60 == 0) {
            const V4 c3 = mat_row(m->xform, 3);
            std::fprintf(stderr, "s81ares t %.3f cpt %.1f %.1f %.1f P %.1f %.1f %.1f pt %.1f %.1f %.1f s0 %.1f smax %.1f best %.1f s1 %.1f cam %.1f %.1f %.1f fwd %.2f %.2f %.2f pitch %.1f n %d tg0 %.1f %.1f %.1f tg1 %.1f %.1f %.1f segs %u\n",
                         t, cx * k, cy * k, cz * k, P.x, P.y, P.z, px, py, pz, s0, s_max, best_s, s1, c3.x, c3.y, c3.z, f32(m->xform.m[8]), f32(m->xform.m[9]), f32(m->xform.m[10]), f32(L.pitch), n,
                         f32(ares_f(0xc8)), f32(ares_f(0xcc)), f32(ares_f(0xd0)), f32(ares_f(0xd8)), f32(ares_f(0xdc)),
                         f32(ares_f(0xe0)), u32(curve->count));
            const u32 listener = *ptr<be<u32>>(u32(g_player_obj) + 4);
            engine::Instance* ins[2] = {ptr<engine::Instance>(u32(*ptr<be<u32>>(listener + 4))), nullptr};
            if (u32(*ares(0x104)))
                ins[1] = ptr<engine::Instance>(u32(*ptr<be<u32>>(u32(*reinterpret_cast<be<u32>*>(ares(0x104))) + 4)));
            for (int i = 0; i < 2; ++i) {
                if (!ins[i]) continue;
                engine::Model* md = ins[i]->model.get();
                if (u64(md->stamp) != u64(engine::g_xform_stamp)) engine::model_update(md, engine::g_xform_stamp);
                const s32 jn = named_joint(ins[i], g_ares_camera[i == 0 ? 2 : 1].get());
                const engine::Mat4& j0 = md->world_joints.get()[0];
                const engine::Mat4& jc = md->world_joints.get()[jn < 0 ? 0 : jn];
                const f32 s0 = std::sqrt(f32(j0.m[0]) * f32(j0.m[0]) + f32(j0.m[1]) * f32(j0.m[1]) + f32(j0.m[2]) * f32(j0.m[2]));
                const f32 sc = std::sqrt(f32(jc.m[0]) * f32(jc.m[0]) + f32(jc.m[1]) * f32(jc.m[1]) + f32(jc.m[2]) * f32(jc.m[2]));
                std::fprintf(stderr, "s81ares  %s joints %u j0 %.1f %.1f %.1f s %.3f cj %d %.1f %.1f %.1f s %.3f\n",
                             i == 0 ? "hero" : "bar", u32(md->num_joints), f32(j0.m[12]), f32(j0.m[13]), f32(j0.m[14]), s0, jn,
                             f32(jc.m[12]), f32(jc.m[13]), f32(jc.m[14]), sc);
            }
        }
    }
}

// @gow1 00056380
void ares_cam_release() {
    g_player_cam_target->_01 = 1;
    for (u32 i = 0; i < 4; ++i) cam_target_free(ares_target(i));
}

}
