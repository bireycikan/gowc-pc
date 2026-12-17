#include "gow1/foe/group_link.h"
#include "gow1/core/quat.h"
#include "gow1/engine/object.h"
#include "gow1/game/actor.h"

#include <cmath>

extern "C" {
extern gowc::be<gowc::f32> g_0052b750;
}

namespace gowc::foe {

using engine::Vec4;

namespace {

template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

Vec4& row(void* base, u32 off) { return at<Vec4>(base, off); }

constexpr f32 kStep60 = 1.0f / 60.0f;   // 0x3c888889

}

// @gow1 000d7fb8
void walker_turn_flat(f32 dt, u8* walker, u8* c, Vec4 dir) {
    const f32 t = (dt / kStep60) * f32(at<be<f32>>(walker, 0x44));
    const Vec4 pos = row(c, 0x78);
    Vec4 f;
    engine::turn_flat(t, &f, row(c, 0x68), Vec4{-f32(dir.x), -f32(dir.y), -f32(dir.z), 0.0f}, nullptr);
    f32 fx = f.x, fy = f.y, fz = f.z;
    const f32 fw = f.w;
    const f32 len = std::sqrt(std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        fz *= inv;
        fx *= inv;
        fy *= inv;
    }
    f32 rx = fz - fy * 0.0f;
    f32 ry = std::fmaf(fx, 0.0f, -(fz * 0.0f));
    f32 rz = fy * 0.0f - fx;
    const f32 rl = std::sqrt(std::fmaf(rz, rz, std::fmaf(rx, rx, ry * ry)));
    if (rl != 0.0f) {
        const f32 inv = 1.0f / rl;
        rz *= inv;
        rx *= inv;
        ry *= inv;
    }
    row(c, 0x48) = Vec4{rx, ry, rz, 0.0f};
    row(c, 0x58) = Vec4{0.0f, 1.0f, 0.0f, 0.0f};
    row(c, 0x68) = Vec4{fx, fy, fz, fw};
    row(c, 0x78) = pos;
}

// @gow1 000d81a0
Vec4* walker_step(Vec4* out, u8* walker, u8* c, Vec4 a, Vec4 lean) {
    const f32 dt = g_0052b750;
    walker_turn_flat(dt, walker, c, a);
    f32 aw = a.w;
    if (aw > 1.0f) aw = 1.0f;
    const f32 speed = engine::ease_speed(std::fabs(aw) * 15.0f * 16.0f, lean.z,
                                       dt * (f32(at<be<f32>>(walker, 0x4c)) * 16.0f),
                                       dt * (f32(at<be<f32>>(walker, 0x50)) * 16.0f), 0.0f);
    const u32 cmd = at<be<u32>>(engine::vcall<u8*>(c, 10), 0x30);
    f32 bx = 0.0f, by = 0.0f, bz = 0.0f, bw = 0.0f;
    if (cmd & 4) {
        const f32 d60 = dt * 60.0f;
        const f32 z = d60 * 0.0f * 10.0f * 16.0f;
        by = d60 * 10.0f * 16.0f;
        bx = bz = bw = z;
    } else if (cmd & 2) {
        const f32 d60 = dt * 60.0f;
        const f32 z = d60 * -0.0f * 10.0f * 16.0f;
        by = -d60 * 10.0f * 16.0f;
        bx = bz = bw = z;
    }
    const Vec4 fwd = row(c, 0x68);
    row(c, 0xd8) = Vec4{std::fmaf(speed, -f32(fwd.x), bx), std::fmaf(speed, -f32(fwd.y), by),
                        std::fmaf(speed, -f32(fwd.z), bz), std::fmaf(speed, -f32(fwd.w), bw)};
    *out = Vec4{lean.x, lean.y, speed, lean.w};
    return out;
}

// @gow1 000d8518
void walker_turn_free(f32 dt, u8* walker, u8*, Vec4 dir) {
    const f32 rate = at<be<f32>>(walker, 0x48);
    f32 nx = -f32(dir.x), ny = -f32(dir.y), nz = -f32(dir.z);
    const f32 nl = std::sqrt(std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny)));
    if (nl != 0.0f) {
        const f32 inv = 1.0f / nl;
        nz *= inv;
        nx *= inv;
        ny *= inv;
    }
    const f32 x0 = nx * 0.0f, z0 = nz * 0.0f, y0 = ny * 0.0f;
    f32 ax = nz - y0, ay = x0 - z0, az = y0 - nx;
    f32 len2 = std::fmaf(az, az, std::fmaf(ax, ax, ay * ay));
    if (std::sqrt(len2) != 0.0f) {
        const f32 inv = 1.0f / std::sqrt(len2);
        ax *= inv;
        ay *= inv;
        az *= inv;
        len2 = std::fmaf(az, az, std::fmaf(ay, ay, ax * ax));
    }
    f32 r0x = ax, r0y = ay, r0z = az;
    if (len2 < 0.5f) {
        f32 bx = z0 - y0, by = x0 - nz, bz = ny - x0;
        const f32 bl = std::sqrt(std::fmaf(bz, bz, std::fmaf(bx, bx, by * by)));
        if (bl != 0.0f) {
            const f32 inv = 1.0f / bl;
            bz *= inv;
            bx *= inv;
            by *= inv;
        }
        r0x = bx;
        r0y = by;
        r0z = bz;
    }
    f32 ux = std::fmaf(ny, r0z, -(nz * r0y));
    f32 uy = std::fmaf(nz, r0x, -(nx * r0z));
    f32 uz = std::fmaf(nx, r0y, -(ny * r0x));
    const f32 ul = std::sqrt(std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy)));
    if (ul != 0.0f) {
        const f32 inv = 1.0f / ul;
        uz *= inv;
        ux *= inv;
        uy *= inv;
    }
    be<f32> want_rows[12] = {r0x, r0y, r0z, 0.0f, ux, uy, uz, 0.0f, nx, ny, nz, -0.0f};
    be<f32> want[4], cur[4], q[4];
    math::mat3_to_quat(want, want_rows);
    be<f32> cur_rows[12];
    for (u32 i = 0; i < 12; ++i) cur_rows[i] = at<be<f32>>(walker, 4 + i * 4);
    math::mat3_to_quat(cur, cur_rows);
    math::quat_slerp(rate * (dt / kStep60), 0.0f, q, cur, want);

    f32 x = q[0], y = q[1], z = q[2], w = q[3];
    const f32 ql = std::sqrt(std::fmaf(w, w, std::fmaf(z, z, std::fmaf(x, x, y * y))));
    if (ql != 0.0f) {
        y /= ql;
        z /= ql;
        w /= ql;
        x /= ql;
    }
    const f32 z2 = z + z, y2 = y + y, x2 = x + x;
    const f32 zz = z * z2, yy = y * y2, xx = x * x2, wz = w * z2, xy = x * y2, wx = w * x2, xz = x * z2,
              wy = w * y2, yz = y * z2;
    row(walker, 0x04) = Vec4{1.0f - (zz + yy), wz + xy, xz - wy, 0.0f};
    row(walker, 0x14) = Vec4{xy - wz, 1.0f - (zz + xx), yz + wx, 0.0f};
    row(walker, 0x24) = Vec4{xz + wy, yz - wx, 1.0f - (yy + xx), 0.0f};
}

// @gow1 000d8934
Vec4* walker_step_wall(Vec4* out, u8* walker, u8* c, Vec4 dir, Vec4 face, Vec4 lean) {
    const f32 dt = g_0052b750;
    walker_turn_flat(dt, walker, c, face);
    walker_turn_free(dt, walker, c, dir);
    f32 dw = dir.w;
    if (dw > 1.0f) dw = 1.0f;
    const f32 speed = engine::ease_speed(std::fabs(dw) * f32(at<be<f32>>(walker, 0x54)) * 16.0f, lean.z,
                                       dt * (f32(at<be<f32>>(walker, 0x4c)) * 16.0f),
                                       dt * (f32(at<be<f32>>(walker, 0x50)) * 16.0f), 0.0f);
    f32 vx = -f32(at<be<f32>>(walker, 0x24)), vy = -f32(at<be<f32>>(walker, 0x28));
    f32 vz = -f32(at<be<f32>>(walker, 0x2c));
    const f32 vw = speed * -f32(at<be<f32>>(walker, 0x30));
    const f32 vl = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy)));
    if (vl != 0.0f) {
        const f32 inv = 1.0f / vl;
        vz *= inv;
        vx *= inv;
        vy *= inv;
    }
    row(c, 0xd8) = Vec4{speed * vx, speed * vy, speed * vz, vw};
    *out = Vec4{lean.x, lean.y, speed, lean.w};
    return out;
}

}
